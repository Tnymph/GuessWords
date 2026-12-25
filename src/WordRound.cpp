#include "WordRound.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <unordered_set>
#include <utility>

namespace {

bool isBlank(char c)
{
	return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\f' || c == '\v';
}

bool isLetter(char c)
{
	return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

char toLower(char c)
{
	if (c >= 'A' && c <= 'Z')
		return static_cast<char>(c + ('a' - 'A'));
	return c;
}

} // namespace

// 去掉首尾空白并转成小写，只接受英文字母。
bool WordRound::normalizeWord(const char* text, std::string& output)
{
	output.clear();
	if (text == nullptr)
		return false;

	std::size_t first = 0;
	std::size_t last = 0;
	while (text[last] != '\0')
		++last;
	while (first < last && isBlank(text[first]))
		++first;
	while (last > first && isBlank(text[last - 1]))
		--last;
	if (first == last)
		return false;

	output.reserve(last - first);
	for (std::size_t i = first; i < last; ++i) {
		if (!isLetter(text[i])) {
			output.clear();
			return false;
		}
		output.push_back(toLower(text[i]));
	}
	return true;
}

WordRound::WordRound(const char words[][Word::maxWordLen], unsigned count)
	: rng_(std::random_device{}())
{
	std::unordered_set<std::string> seen;
	if (words != nullptr) {
		for (unsigned i = 0; i < count; ++i) {
			std::string word;
			if (!normalizeWord(words[i], word))
				continue;
			if (seen.insert(word).second)
				bank_.push_back(std::move(word));
		}
	}
}

WordRound::StartResult WordRound::start(const Settings& settings)
{
	if (settings.minLength == 0 ||
		settings.maxLength < settings.minLength ||
		settings.maxLength >= Word::maxWordLen) {
		return StartResult::InvalidLengthRange;
	}
	// 写成 !(x > 0 && x <= 1) 可以同时挡住 NaN。
	if (!(settings.hiddenRatio > 0.0 && settings.hiddenRatio <= 1.0))
		return StartResult::InvalidHiddenRatio;
	if (settings.maxGuesses == 0)
		return StartResult::InvalidMaxGuesses;

	std::vector<std::string> candidates;
	for (const std::string& word : bank_) {
		if (word.size() >= settings.minLength && word.size() <= settings.maxLength)
			candidates.push_back(word);
	}
	if (candidates.empty())
		return StartResult::NoEligibleWord;

	settings_ = settings;
	order_.swap(candidates);
	std::shuffle(order_.begin(), order_.end(), rng_);

	phase_ = Phase::Playing;
	cursor_ = 0;
	current_.clear();
	display_.clear();
	guessesUsed_ = 0;
	active_ = false;
	wordsAsked_ = 0;
	wordsWon_ = 0;
	totalGuesses_ = 0;
	return StartResult::Ok;
}

bool WordRound::nextWord()
{
	if (phase_ != Phase::Playing || active_)
		return false;
	if (cursor_ >= order_.size()) {
		phase_ = Phase::Finished;
		return false;
	}

	current_ = order_[cursor_++];
	makeMask();
	guessesUsed_ = 0;
	active_ = true;
	++wordsAsked_;
	return true;
}

void WordRound::makeMask()
{
	const unsigned length = static_cast<unsigned>(current_.size());
	unsigned hidden = static_cast<unsigned>(std::lround(length * settings_.hiddenRatio));
	hidden = std::max(1u, std::min(hidden, length));

	std::vector<unsigned> positions(length);
	std::iota(positions.begin(), positions.end(), 0u);
	std::shuffle(positions.begin(), positions.end(), rng_);

	display_ = current_;
	for (unsigned i = 0; i < hidden; ++i)
		display_[positions[i]] = '*';
}

bool WordRound::revealOneLetter(std::size_t& position)
{
	std::vector<std::size_t> hiddenPositions;
	for (std::size_t i = 0; i < display_.size(); ++i) {
		if (display_[i] == '*')
			hiddenPositions.push_back(i);
	}
	if (hiddenPositions.empty())
		return false;

	std::uniform_int_distribution<std::size_t> pick(0, hiddenPositions.size() - 1);
	position = hiddenPositions[pick(rng_)];
	display_[position] = current_[position];
	return true;
}

void WordRound::finishWord()
{
	active_ = false;
	if (cursor_ >= order_.size())
		phase_ = Phase::Finished;
}

WordRound::GuessResult WordRound::submitGuess(const char* guessInput)
{
	GuessResult result;
	result.display = display_;
	result.guessesUsed = guessesUsed_;
	result.guessesLeft = active_ ? settings_.maxGuesses - guessesUsed_ : 0;
	result.roundFinished = (phase_ == Phase::Finished);

	if (phase_ != Phase::Playing || !active_)
		return result;

	std::string guess;
	if (!normalizeWord(guessInput, guess))
		return result;

	++guessesUsed_;
	++totalGuesses_;
	result.guessesUsed = guessesUsed_;
	result.guessesLeft = settings_.maxGuesses - guessesUsed_;

	if (guess == current_) {
		result.outcome = GuessOutcome::Correct;
		result.wordFinished = true;
		result.won = true;
		++wordsWon_;

		display_ = current_;
		finishWord();

		result.display = display_;
		result.answer = current_;
		result.roundFinished = (phase_ == Phase::Finished);
		return result;
	}

	if (guessesUsed_ >= settings_.maxGuesses) {
		result.outcome = GuessOutcome::Exhausted;
		result.wordFinished = true;

		display_ = current_;
		finishWord();

		result.display = display_;
		result.answer = current_;
		result.roundFinished = (phase_ == Phase::Finished);
		return result;
	}

	result.outcome = GuessOutcome::Wrong;
	std::size_t position = std::string::npos;
	if (revealOneLetter(position)) {
		result.revealedPosition = position;
		result.revealedLetter = display_[position];
	}
	result.display = display_;
	return result;
}

void WordRound::endRound()
{
	if (phase_ != Phase::Playing)
		return;
	phase_ = Phase::Finished;
	active_ = false;
	current_.clear();
	display_.clear();
}

const std::string& WordRound::display() const noexcept
{
	return display_;
}

const WordRound::Settings& WordRound::settings() const noexcept
{
	return settings_;
}

std::size_t WordRound::remainingWords() const noexcept
{
	return order_.size() - cursor_;
}

bool WordRound::hasActiveWord() const noexcept
{
	return active_;
}

bool WordRound::isRoundFinished() const noexcept
{
	return phase_ == Phase::Finished;
}

bool WordRound::hasStarted() const noexcept
{
	return phase_ != Phase::Idle;
}

unsigned WordRound::guessesUsed() const noexcept
{
	return guessesUsed_;
}

unsigned WordRound::guessesLeft() const noexcept
{
	return active_ ? settings_.maxGuesses - guessesUsed_ : 0;
}

std::size_t WordRound::wordsAsked() const noexcept
{
	return wordsAsked_;
}

std::size_t WordRound::wordsWon() const noexcept
{
	return wordsWon_;
}

std::size_t WordRound::totalGuesses() const noexcept
{
	return totalGuesses_;
}

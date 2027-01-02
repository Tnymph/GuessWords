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

// 用多个随机设备结果初始化梅森旋转引擎，避免只取一个 32 位种子。
std::mt19937 makeRandomEngine()
{
	std::random_device device;
	std::seed_seq seed{
		device(), device(), device(), device(),
		device(), device(), device(), device()
	};
	return std::mt19937(seed);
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

WordRound::WordRound(const char words[][Word::maxWordLen + 1], unsigned count)
	: rng_(makeRandomEngine())
{
	loadBank(words, count);
}

WordRound::WordRound(const char words[][Word::maxWordLen + 1], unsigned count, unsigned seed)
	: rng_(seed)
{
	loadBank(words, count);
}

void WordRound::loadBank(const char words[][Word::maxWordLen + 1], unsigned count)
{
	std::unordered_set<std::string> seen;
	if (words == nullptr)
		return;
	for (unsigned i = 0; i < count; ++i) {
		std::string word;
		if (!normalizeWord(words[i], word))
			continue;
		if (seen.insert(word).second)
			bank_.push_back(std::move(word));
	}
}

WordRound::StartResult WordRound::start(const Settings& settings)
{
	if (settings.minLength == 0 ||
		settings.maxLength < settings.minLength ||
		settings.maxLength > Word::maxWordLen) {
		return StartResult::InvalidLengthRange;
	}
	// 写成 !(x > 0 && x <= 1) 可以同时挡住 NaN。
	if (!(settings.hiddenRatio > 0.0 && settings.hiddenRatio <= 1.0))
		return StartResult::InvalidHiddenRatio;
	if (settings.maxGuesses == 0)
		return StartResult::InvalidMaxGuesses;

	std::vector<std::size_t> candidates;
	candidates.reserve(bank_.size());
	for (std::size_t i = 0; i < bank_.size(); ++i) {
		const std::size_t length = bank_[i].size();
		if (length >= settings.minLength && length <= settings.maxLength)
			candidates.push_back(i);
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

	current_ = bank_[order_[cursor_++]];
	makeMask();
	guessesUsed_ = 0;
	active_ = true;
	++wordsAsked_;
	return true;
}

bool WordRound::skipWord()
{
	if (phase_ != Phase::Playing || active_)
		return false;
	if (cursor_ >= order_.size()) {
		phase_ = Phase::Finished;
		return false;
	}

	++cursor_;
	if (cursor_ >= order_.size())
		phase_ = Phase::Finished;
	return true;
}

std::string WordRound::forfeitWord()
{
	if (phase_ != Phase::Playing || !active_)
		return std::string();

	std::string answer = current_;
	display_ = current_;
	finishWord();
	return answer;
}

void WordRound::makeMask()
{
	const unsigned length = static_cast<unsigned>(current_.size());
	unsigned hidden = static_cast<unsigned>(std::lround(length * settings_.hiddenRatio));
	hidden = std::max(1u, std::min(hidden, length));

	display_ = current_;

	// 部分 Fisher-Yates 洗牌：只抽取 hidden 个位置，不必打乱整个下标数组，
	// 每个位置被选中的概率相同，也避免固定从词头或词尾开始遮挡。
	std::vector<unsigned> positions(length);
	std::iota(positions.begin(), positions.end(), 0u);
	for (unsigned i = 0; i < hidden; ++i) {
		std::uniform_int_distribution<unsigned> pick(i, length - 1);
		std::swap(positions[i], positions[pick(rng_)]);
		display_[positions[i]] = '*';
	}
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

WordRound::LetterHintResult WordRound::submitGuessWithLetterHints(const char* guessInput)
{
	LetterHintResult hintResult;
	GuessResult& result = hintResult.guess;
	result.display = display_;
	result.guessesUsed = guessesUsed_;
	result.guessesLeft = active_ ? settings_.maxGuesses - guessesUsed_ : 0;
	result.roundFinished = (phase_ == Phase::Finished);

	if (phase_ != Phase::Playing || !active_)
		return hintResult;

	std::string guess;
	if (!normalizeWord(guessInput, guess))
		return hintResult;

	// 按列记录每一位是否与目标词相同（忽略大小写）
	hintResult.matchedPositions.resize(guess.size(), false);
	const std::size_t commonLen = std::min(guess.size(), current_.size());
	for (std::size_t i = 0; i < commonLen; ++i) {
		if (guess[i] == current_[i])
			hintResult.matchedPositions[i] = true;
	}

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
		return hintResult;
	}

	if (guessesUsed_ >= settings_.maxGuesses) {
		result.outcome = GuessOutcome::Exhausted;
		result.wordFinished = true;

		display_ = current_;
		finishWord();

		result.display = display_;
		result.answer = current_;
		result.roundFinished = (phase_ == Phase::Finished);
		return hintResult;
	}

	result.outcome = GuessOutcome::Wrong;
	for (std::size_t i = 0; i < commonLen; ++i) {
		if (display_[i] == '*' && guess[i] == current_[i]) {
			display_[i] = current_[i];
			++hintResult.newlyRevealedCount;
		}
	}

	// 仅在遮蔽位一个新字母都没撞出时，才随机揭露 1 个兜底
	if (hintResult.newlyRevealedCount == 0) {
		std::size_t position = std::string::npos;
		if (revealOneLetter(position)) {
			result.revealedPosition = position;
			result.revealedLetter = display_[position];
		}
	}
	result.display = display_;
	return hintResult;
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

#include "WordRound.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <utility>

namespace {

bool isBlank(char c)
{
	return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\f' || c == '\v';
}

char toLower(char c)
{
	if (c >= 'A' && c <= 'Z')
		return static_cast<char>(c + ('a' - 'A'));
	return c;
}

} // namespace

std::string WordRound::normalize(const char* text)
{
	if (text == nullptr)
		return std::string();

	unsigned first = 0;
	unsigned last = 0;
	while (text[last] != '\0')
		++last;
	while (first < last && isBlank(text[first]))
		++first;
	while (last > first && isBlank(text[last - 1]))
		--last;

	std::string result;
	result.reserve(last - first);
	for (unsigned i = first; i < last; ++i)
		result.push_back(toLower(text[i]));
	return result;
}

WordRound::WordRound(const char words[][Word::maxWordLen], unsigned count)
	: rng_(std::random_device{}())
{
	if (words != nullptr) {
		for (unsigned i = 0; i < count; ++i) {
			std::string word = normalize(words[i]);
			if (!word.empty())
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
	cursor_ = 0;
	current_.clear();
	display_.clear();
	hasCurrent_ = false;
	return StartResult::Ok;
}

bool WordRound::nextWord()
{
	if (cursor_ >= order_.size())
		return false;

	current_ = order_[cursor_++];
	makeMask();
	hasCurrent_ = true;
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

const std::string& WordRound::display() const noexcept
{
	return display_;
}

std::size_t WordRound::remainingWords() const noexcept
{
	return order_.size() - cursor_;
}

bool WordRound::checkGuess(const char* guess) const
{
	if (!hasCurrent_ || guess == nullptr)
		return false;
	return normalize(guess) == current_;
}

#include "WordRoundTest.h"
#include "WordRound.h"

#include <cstdio>
#include <cstring>
#include <limits>
#include <string>

namespace {

	int g_pass = 0;
	int g_fail = 0;

	void check(const char* name, bool ok, const char* detail = nullptr)
	{
		if (ok) {
			++g_pass;
			std::printf("[PASS] %s\n", name);
		}
		else {
			++g_fail;
			std::printf("[FAIL] %s\n", name);
			if (detail != nullptr)
				std::printf("       %s\n", detail);
		}
	}

	unsigned countStars(const std::string& text)
	{
		unsigned count = 0;
		for (char ch : text) {
			if (ch == '*')
				++count;
		}
		return count;
	}

	// 遮罩只能由 '*' 或原单词中的小写字母组成，长度与单词一致。
	bool maskMatchesWord(const std::string& display, const char* word)
	{
		if (display.size() != std::strlen(word))
			return false;
		for (std::size_t i = 0; i < display.size(); ++i) {
			if (display[i] != '*' && display[i] != word[i])
				return false;
		}
		return true;
	}

	// 从候选词中找出当前题答案；找到多个或一个都没找到都视为失败。
	const char* findCurrent(const WordRound& round, char words[][Word::maxWordLen], unsigned count)
	{
		const char* found = nullptr;
		for (unsigned i = 0; i < count; ++i) {
			if (round.checkGuess(words[i])) {
				if (found != nullptr)
					return nullptr;
				found = words[i];
			}
		}
		return found;
	}

	void caseSettings()
	{
		static char words[2][Word::maxWordLen] = { "cat", "dog" };
		WordRound round(words, 2);

		WordRound::Settings good = { 3, 3, 0.5 };
		check("case 01 valid settings start a round",
			round.start(good) == WordRound::StartResult::Ok && round.remainingWords() == 2);

		WordRound::Settings bad = good;
		bad.minLength = 0;
		check("case 02 minLength=0 is rejected",
			round.start(bad) == WordRound::StartResult::InvalidLengthRange,
			"minLength=0 should return InvalidLengthRange");
		check("case 02b invalid setting keeps previous round state", round.remainingWords() == 2);

		bad = good;
		bad.maxLength = 2;
		check("case 02c maxLength < minLength is rejected",
			round.start(bad) == WordRound::StartResult::InvalidLengthRange);

		bad = good;
		bad.maxLength = Word::maxWordLen;
		check("case 03 maxLength >= maxWordLen is rejected",
			round.start(bad) == WordRound::StartResult::InvalidLengthRange,
			"maxLength must stay below Word::maxWordLen");

		bad = good;
		bad.hiddenRatio = 0.0;
		check("case 04 hiddenRatio=0 is rejected",
			round.start(bad) == WordRound::StartResult::InvalidHiddenRatio);

		bad = good;
		bad.hiddenRatio = 1.01;
		check("case 05 hiddenRatio>1 is rejected",
			round.start(bad) == WordRound::StartResult::InvalidHiddenRatio);

		bad = good;
		bad.hiddenRatio = std::numeric_limits<double>::quiet_NaN();
		check("case 06 hiddenRatio=NaN is rejected",
			round.start(bad) == WordRound::StartResult::InvalidHiddenRatio);

		WordRound::Settings none = { 4, 4, 0.5 };
		check("case 07 no word in length range is reported",
			round.start(none) == WordRound::StartResult::NoEligibleWord);
		check("case 07b no eligible word keeps previous round state", round.remainingWords() == 2);

		WordRound empty(nullptr, 0);
		check("case 08 empty word bank has no eligible word",
			empty.start(good) == WordRound::StartResult::NoEligibleWord);
	}

	void caseMaskAndCompare()
	{
		static char words[1][Word::maxWordLen] = { "banana" };
		WordRound round(words, 1);
		WordRound::Settings settings = { 6, 6, 0.5 };
		check("case 09 start single-word round", round.start(settings) == WordRound::StartResult::Ok);

		// 还没有调用 nextWord() 时没有当前题。
		check("case 10 no guess before nextWord", !round.checkGuess("banana") && round.display().empty());

		check("case 11 nextWord succeeds", round.nextWord());
		check("case 12 mask has six characters and three stars",
			round.display().size() == 6 && countStars(round.display()) == 3,
			"length 6 at ratio 0.5 should hide 3 letters");
		check("case 13 mask characters agree with the word",
			maskMatchesWord(round.display(), "banana"));

		check("case 14 exact answer is accepted", round.checkGuess("banana"));
		check("case 15 case-insensitive answer is accepted", round.checkGuess("BANANA"));
		check("case 16 surrounding whitespace is ignored", round.checkGuess("  bAnAnA\t"));
		check("case 17 prefix is not accepted", !round.checkGuess("banan"));
		check("case 18 longer word is not accepted", !round.checkGuess("bananana"));
		check("case 19 another word is not accepted", !round.checkGuess("apple"));
		check("case 20 empty and null guesses are rejected",
			!round.checkGuess("") && !round.checkGuess(nullptr));

		static char tinyWords[1][Word::maxWordLen] = { "cat" };
		WordRound tinyRound(tinyWords, 1);
		WordRound::Settings tiny = { 3, 3, 0.0001 };
		check("case 21 tiny ratio still hides at least one letter",
			tinyRound.start(tiny) == WordRound::StartResult::Ok &&
			tinyRound.nextWord() && countStars(tinyRound.display()) == 1,
			"at least one letter must be hidden");

		WordRound::Settings full = { 3, 3, 1.0 };
		check("case 22 ratio=1 hides all letters",
			tinyRound.start(full) == WordRound::StartResult::Ok &&
			tinyRound.nextWord() && tinyRound.display() == "***");
	}

	void caseNoRepeat()
	{
		static char words[4][Word::maxWordLen] = { "ant", "bee", "cat", "dog" };
		static const char* seen[4] = { nullptr, nullptr, nullptr, nullptr };
		WordRound round(words, 4);
		WordRound::Settings settings = { 3, 3, 0.5 };
		check("case 23 start no-repeat round", round.start(settings) == WordRound::StartResult::Ok);

		unsigned asked = 0;
		bool unique = true;
		bool masksOk = true;
		while (round.nextWord()) {
			const char* current = findCurrent(round, words, 4);
			if (current == nullptr || !maskMatchesWord(round.display(), current) ||
				countStars(round.display()) == 0) {
				masksOk = false;
			}
			for (unsigned i = 0; i < asked; ++i) {
				if (seen[i] == current)
					unique = false;
			}
			if (asked < 4)
				seen[asked] = current;
			++asked;
		}

		check("case 24 all four eligible words are drawn", asked == 4);
		check("case 25 no word repeats inside one round", unique);
		check("case 26 each displayed mask matches its word", masksOk);
		check("case 27 round reports exhaustion", !round.nextWord() && round.remainingWords() == 0);
	}

	void caseLengthFilterAndRestart()
	{
		static char words[4][Word::maxWordLen] = { "apple", "banana", "cat", "dog" };
		WordRound round(words, 4);

		WordRound::Settings length5to6 = { 5, 6, 0.5 };
		check("case 28 start 5..6 round",
			round.start(length5to6) == WordRound::StartResult::Ok && round.remainingWords() == 2);
		unsigned count = 0;
		bool onlyLongWords = true;
		while (round.nextWord()) {
			const char* current = findCurrent(round, words, 4);
			if (current != words[0] && current != words[1])
				onlyLongWords = false;
			++count;
		}
		check("case 29 length range filters eligible words",
			count == 2 && onlyLongWords,
			"only apple and banana have length 5..6");

		WordRound::Settings length3 = { 3, 3, 0.5 };
		check("case 30 restart resets the round",
			round.start(length3) == WordRound::StartResult::Ok && round.remainingWords() == 2);
		count = 0;
		bool onlyShortWords = true;
		while (round.nextWord()) {
			const char* current = findCurrent(round, words, 4);
			if (current != words[2] && current != words[3])
				onlyShortWords = false;
			++count;
		}
		check("case 31 new round uses the new length range",
			count == 2 && onlyShortWords,
			"only cat and dog have length 3");

		WordRound::Settings all = { 1, Word::maxWordLen - 1, 0.5 };
		check("case 32 a wider restart restores all candidates",
			round.start(all) == WordRound::StartResult::Ok && round.remainingWords() == 4);
	}

} // namespace

namespace WordRoundTest {

	int runTests()
	{
		g_pass = 0;
		g_fail = 0;

		std::printf("============================================================\n");
		std::printf(" WordRound module self-test (initial version)\n");
		std::printf("============================================================\n");

		caseSettings();
		caseMaskAndCompare();
		caseNoRepeat();
		caseLengthFilterAndRestart();

		std::printf("------------------------------------------------------------\n");
		std::printf(" result: %d passed, %d failed\n", g_pass, g_fail);
		if (g_fail == 0)
			std::printf(" conclusion: ALL PASSED\n");
		else
			std::printf(" conclusion: %d case(s) FAILED\n", g_fail);
		std::printf("============================================================\n");
		return g_fail;
	}

	bool test_word_round()
	{
		return runTests() == 0;
	}

} // namespace WordRoundTest

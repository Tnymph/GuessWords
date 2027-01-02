#include "WordRoundTest.h"
#include "WordRound.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <limits>
#include <string>
#include <vector>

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

	bool contains(const std::vector<std::string>& values, const std::string& value)
	{
		return std::find(values.begin(), values.end(), value) != values.end();
	}

	// 按候选列表逐个尝试，直到本题结束。调用方需保证 maxGuesses >= 候选数。
	bool solveCurrent(WordRound& round, const std::vector<std::string>& candidates,
		WordRound::GuessResult& finalResult)
	{
		for (const std::string& candidate : candidates) {
			finalResult = round.submitGuess(candidate.c_str());
			if (finalResult.wordFinished)
				return true;
		}
		return false;
	}

	void caseSettings()
	{
		static char words[2][Word::maxWordLen + 1] = { "cat", "dog" };
		WordRound round(words, 2);

		check("case 01 initial state",
			!round.hasStarted() && !round.isRoundFinished() && !round.hasActiveWord());

		WordRound::Settings good = { 3, 3, 0.5, 3 };
		check("case 02 valid settings start a round",
			round.start(good) == WordRound::StartResult::Ok &&
			round.hasStarted() && !round.isRoundFinished() &&
			round.remainingWords() == 2);

		WordRound::Settings bad = good;
		bad.minLength = 0;
		check("case 03 minLength=0 is rejected",
			round.start(bad) == WordRound::StartResult::InvalidLengthRange);

		bad = good;
		bad.maxLength = 2;
		check("case 04 maxLength < minLength is rejected",
			round.start(bad) == WordRound::StartResult::InvalidLengthRange);

		bad = good;
		bad.maxLength = Word::maxWordLen + 1;
		check("case 05 maxLength > maxWordLen is rejected",
			round.start(bad) == WordRound::StartResult::InvalidLengthRange);

		bad = good;
		bad.hiddenRatio = 0.0;
		check("case 06 hiddenRatio=0 is rejected",
			round.start(bad) == WordRound::StartResult::InvalidHiddenRatio);

		bad = good;
		bad.hiddenRatio = 1.01;
		check("case 07 hiddenRatio>1 is rejected",
			round.start(bad) == WordRound::StartResult::InvalidHiddenRatio);

		bad = good;
		bad.hiddenRatio = std::numeric_limits<double>::quiet_NaN();
		check("case 08 hiddenRatio=NaN is rejected",
			round.start(bad) == WordRound::StartResult::InvalidHiddenRatio);

		bad = good;
		bad.maxGuesses = 0;
		check("case 09 maxGuesses=0 is rejected",
			round.start(bad) == WordRound::StartResult::InvalidMaxGuesses);

		check("case 10 failed starts keep the previous round state",
			round.remainingWords() == 2 && !round.hasActiveWord() &&
			!round.isRoundFinished() && round.wordsAsked() == 0);

		WordRound::Settings none = { 4, 4, 0.5, 3 };
		check("case 11 no word in length range is reported",
			round.start(none) == WordRound::StartResult::NoEligibleWord &&
			round.remainingWords() == 2);

		WordRound empty(nullptr, 0);
		check("case 12 empty word bank has no eligible word",
			empty.start(good) == WordRound::StartResult::NoEligibleWord &&
			!empty.hasStarted());
	}

	void caseMaskInvalidAndCorrect()
	{
		static char words[1][Word::maxWordLen + 1] = { "banana" };
		WordRound round(words, 1);
		WordRound::Settings settings = { 6, 6, 0.5, 3 };
		check("case 13 start single-word round",
			round.start(settings) == WordRound::StartResult::Ok &&
			round.display().empty());

		WordRound::GuessResult result = round.submitGuess("banana");
		check("case 14 no guess before nextWord",
			result.outcome == WordRound::GuessOutcome::InvalidInput &&
			!result.wordFinished && round.guessesUsed() == 0);

		check("case 15 nextWord succeeds",
			round.nextWord() && round.hasActiveWord() &&
			round.remainingWords() == 0 && round.wordsAsked() == 1);
		check("case 16 mask has six characters and three stars",
			round.display().size() == 6 && countStars(round.display()) == 3,
			"length 6 at ratio 0.5 should hide 3 letters");
		check("case 17 mask characters agree with the word",
			maskMatchesWord(round.display(), "banana"));
		check("case 18 initial counters",
			round.guessesUsed() == 0 && round.guessesLeft() == 3);

		const char* invalidInputs[] = { "", "   ", "banana1", "banana!", "b a n a n a" };
		bool invalidOk = true;
		for (const char* input : invalidInputs) {
			result = round.submitGuess(input);
			if (result.outcome != WordRound::GuessOutcome::InvalidInput ||
				result.wordFinished || result.guessesUsed != 0)
				invalidOk = false;
		}
		check("case 19 invalid guesses do not consume attempts",
			invalidOk && round.guessesUsed() == 0 &&
			round.totalGuesses() == 0 && round.hasActiveWord(),
			"empty / spaced / non-letter input must not count as a guess");

		result = round.submitGuess("  BANANA\t");
		check("case 20 case-insensitive and trimmed answer is accepted",
			result.outcome == WordRound::GuessOutcome::Correct &&
			result.won && result.wordFinished,
			"answer should be accepted ignoring case and surrounding whitespace");
		check("case 21 correct guess finishes the only word and the round",
			result.roundFinished && result.guessesUsed == 1 && result.guessesLeft == 2 &&
			result.answer == "banana" && result.display == "banana" &&
			result.revealedPosition == std::string::npos);
		check("case 22 counters after correct guess",
			!round.hasActiveWord() && round.isRoundFinished() &&
			round.wordsAsked() == 1 && round.wordsWon() == 1 &&
			round.totalGuesses() == 1 && !round.nextWord());
		static char compareWords[1][Word::maxWordLen + 1] = { "banana" };
		WordRound compareRound(compareWords, 1);
		WordRound::Settings compareSettings = { 6, 6, 0.5, 3 };
		check("case 23 start a comparison round",
			compareRound.start(compareSettings) == WordRound::StartResult::Ok &&
			compareRound.nextWord());
		WordRound::GuessResult prefix = compareRound.submitGuess("banan");
		WordRound::GuessResult longer = compareRound.submitGuess("bananana");
		check("case 23b prefix and longer words are wrong",
			prefix.outcome == WordRound::GuessOutcome::Wrong &&
			longer.outcome == WordRound::GuessOutcome::Wrong &&
			!prefix.wordFinished && !longer.wordFinished &&
			compareRound.guessesUsed() == 2 && compareRound.hasActiveWord());

		WordRound::GuessResult afterEnd = round.submitGuess("banana");
		check("case 24 guess after round end is invalid and leaves stats alone",
			afterEnd.outcome == WordRound::GuessOutcome::InvalidInput &&
			afterEnd.roundFinished && afterEnd.wordFinished == false &&
			round.totalGuesses() == 1);

		static char catWords[1][Word::maxWordLen + 1] = { "cat" };
		WordRound tinyRound(catWords, 1);
		WordRound::Settings tiny = { 3, 3, 0.0001, 2 };
		check("case 25 tiny ratio still hides at least one letter",
			tinyRound.start(tiny) == WordRound::StartResult::Ok &&
			tinyRound.nextWord() && countStars(tinyRound.display()) == 1,
			"at least one letter must be hidden");

		WordRound::Settings full = { 3, 3, 1.0, 2 };
		check("case 26 ratio=1 hides all letters",
			tinyRound.start(full) == WordRound::StartResult::Ok &&
			tinyRound.nextWord() && tinyRound.display() == "***");

		WordRound::GuessResult catGuess = tinyRound.submitGuess("CAT");
		check("case 27 short word on last word still ends the round",
			catGuess.outcome == WordRound::GuessOutcome::Correct &&
			catGuess.won && catGuess.roundFinished && catGuess.answer == "cat");
	}

	void caseHintsAndExhaustion()
	{
		static char planet[1][Word::maxWordLen + 1] = { "planet" };
		WordRound round(planet, 1);
		WordRound::Settings settings = { 6, 6, 0.5, 3 };
		check("case 28 start hint/exhaustion round",
			round.start(settings) == WordRound::StartResult::Ok && round.nextWord());
		check("case 29 initial mask has three stars",
			countStars(round.display()) == 3);

		WordRound::GuessResult first = round.submitGuess("aaaa");
		check("case 30 wrong guess reports Wrong and consumes one attempt",
			first.outcome == WordRound::GuessOutcome::Wrong &&
			!first.wordFinished && !first.won &&
			first.guessesUsed == 1 && first.guessesLeft == 2 &&
			first.answer.empty() && round.hasActiveWord());
		check("case 31 first wrong guess reveals exactly one letter",
			countStars(first.display) == 2 &&
			first.revealedPosition != std::string::npos &&
			first.revealedLetter == first.display[first.revealedPosition] &&
			first.revealedLetter != '*' && round.display() == first.display);
		check("case 32 active-word guard rejects nextWord",
			!round.nextWord() && round.hasActiveWord());

		WordRound::GuessResult second = round.submitGuess("bbbbbb");
		check("case 33 second wrong guess reveals one more letter",
			second.outcome == WordRound::GuessOutcome::Wrong &&
			second.guessesUsed == 2 && second.guessesLeft == 1 &&
			second.answer.empty() && countStars(second.display) == 1 &&
			second.revealedPosition != std::string::npos);

		WordRound::GuessResult third = round.submitGuess("cccc");
		check("case 34 exhausted attempts end the word and the round",
			third.outcome == WordRound::GuessOutcome::Exhausted &&
			third.wordFinished && !third.won && third.roundFinished &&
			third.guessesUsed == 3 && third.guessesLeft == 0 &&
			third.answer == "planet" && third.display == "planet" &&
			third.revealedPosition == std::string::npos);
		check("case 35 exhaustion statistics",
			!round.hasActiveWord() && round.isRoundFinished() &&
			!round.nextWord() && round.wordsAsked() == 1 &&
			round.wordsWon() == 0 && round.totalGuesses() == 3);

		static char cat[1][Word::maxWordLen + 1] = { "cat" };
		WordRound allShown(cat, 1);
		WordRound::Settings small = { 3, 3, 0.0001, 4 };
		check("case 36 start small-ratio round",
			allShown.start(small) == WordRound::StartResult::Ok && allShown.nextWord());
		check("case 37 small ratio hides one letter", countStars(allShown.display()) == 1);

		WordRound::GuessResult reveal = allShown.submitGuess("dog");
		check("case 38 revealing the last hidden letter",
			reveal.outcome == WordRound::GuessOutcome::Wrong &&
			reveal.display == "cat" && countStars(reveal.display) == 0 &&
			reveal.revealedPosition != std::string::npos &&
			reveal.revealedLetter == reveal.display[reveal.revealedPosition]);

		WordRound::GuessResult noMore = allShown.submitGuess("pig");
		check("case 39 no new hint once every letter is visible",
			noMore.outcome == WordRound::GuessOutcome::Wrong &&
			noMore.revealedPosition == std::string::npos &&
			noMore.revealedLetter == '\0' && noMore.display == "cat" &&
			noMore.answer.empty() && allShown.guessesUsed() == 2 &&
			allShown.guessesLeft() == 2);

		WordRound::GuessResult wins = allShown.submitGuess("CAT");
		check("case 40 correct guess after hints wins",
			wins.outcome == WordRound::GuessOutcome::Correct &&
			wins.won && wins.roundFinished && wins.answer == "cat" &&
			allShown.totalGuesses() == 3);
	}

	void caseMultiWordFlow()
	{
		static char words[2][Word::maxWordLen + 1] = { "cat", "dog" };
		WordRound round(words, 2);
		WordRound::Settings settings = { 3, 3, 0.5, 3 };
		check("case 41 start two-word round",
			round.start(settings) == WordRound::StartResult::Ok && round.remainingWords() == 2);

		std::vector<std::string> answers;
		bool guardOk = true;
		bool solvedAll = true;
		bool unique = true;
		bool endFlagsOk = true;

		while (round.nextWord()) {
			if (!round.hasActiveWord()) {
				guardOk = false;
				break;
			}
			if (round.nextWord()) {
				guardOk = false;
				break;
			}

			WordRound::GuessResult result;
			if (!solveCurrent(round, { "cat", "dog" }, result) || !result.won) {
				solvedAll = false;
				break;
			}

			unsigned solvedBefore = static_cast<unsigned>(answers.size());
			if (contains(answers, result.answer))
				unique = false;
			if (solvedBefore < 1) {
				if (result.roundFinished)
					endFlagsOk = false;
			}
			else if (!result.roundFinished) {
				endFlagsOk = false;
			}
			answers.push_back(result.answer);
		}

		check("case 42 active guard during both questions", guardOk, "nextWord allowed while a word was active");
		check("case 43 every candidate is drawn and solved", solvedAll && answers.size() == 2);
		check("case 44 no word repeats in one round", unique);
		check("case 45 roundFinished only after the last word", endFlagsOk);
		check("case 46 round stats after two wins",
			round.isRoundFinished() && !round.hasActiveWord() &&
			round.wordsAsked() == 2 && round.wordsWon() == 2 &&
			round.totalGuesses() >= 2 && round.totalGuesses() <= 4 &&
			round.remainingWords() == 0 && !round.nextWord());

		WordRound::GuessResult afterEnd = round.submitGuess("cat");
		check("case 47 finished round rejects further guesses",
			afterEnd.outcome == WordRound::GuessOutcome::InvalidInput &&
			afterEnd.roundFinished && round.totalGuesses() <= 4);
	}

	void caseConstructorCleaning()
	{
		static char words[6][Word::maxWordLen + 1] = {
			" Apple ", "apple", "BANANA", "a1", "x y", "cat"
		};
		WordRound round(words, 6);
		WordRound::Settings settings = { 1, Word::maxWordLen, 0.5, 1 };

		check("case 48 constructor trims, lowercases, dedupes and filters",
			round.start(settings) == WordRound::StartResult::Ok &&
			round.remainingWords() == 3,
			"only apple, banana and cat should survive");

		std::vector<std::string> answers;
		bool outcomeOk = true;
		bool wordsOk = true;
		bool unique = true;
		bool endFlagsOk = true;

		while (round.nextWord()) {
			WordRound::GuessResult result = round.submitGuess("zzzz");
			if (result.outcome != WordRound::GuessOutcome::Exhausted ||
				result.won || !result.wordFinished || result.answer.empty())
				outcomeOk = false;
			if (result.answer != "apple" && result.answer != "banana" && result.answer != "cat")
				wordsOk = false;
			if (contains(answers, result.answer))
				unique = false;
			if (answers.size() < 2) {
				if (result.roundFinished)
					endFlagsOk = false;
			}
			else if (!result.roundFinished) {
				endFlagsOk = false;
			}
			answers.push_back(result.answer);
		}

		check("case 49 cleaned candidates are the only answers",
			outcomeOk && answers.size() == 3 && wordsOk);
		check("case 50 cleaned candidate order has no repeats", unique);
		check("case 51 exhaustion on the cleaned list ends the round",
			endFlagsOk && round.isRoundFinished() &&
			round.wordsAsked() == 3 && round.totalGuesses() == 3 &&
			round.wordsWon() == 0);
	}

	void caseLengthFilterAndRestart()
	{
		static char words[4][Word::maxWordLen + 1] = { "apple", "banana", "cat", "dog" };
		WordRound round(words, 4);
		WordRound::Settings longSettings = { 5, 6, 0.5, 2 };
		check("case 52 start 5..6 round",
			round.start(longSettings) == WordRound::StartResult::Ok &&
			round.remainingWords() == 2);

		std::vector<std::string> answers;
		bool allWon = true;
		bool endFlagsOk = true;
		while (round.nextWord()) {
			WordRound::GuessResult result;
			if (!solveCurrent(round, { "apple", "banana" }, result) || !result.won)
				allWon = false;
			if (result.answer != "apple" && result.answer != "banana")
				allWon = false;
			if (answers.size() < 1) {
				if (result.roundFinished)
					endFlagsOk = false;
			}
			else if (!result.roundFinished) {
				endFlagsOk = false;
			}
			answers.push_back(result.answer);
		}
		check("case 53 length range filters eligible words",
			allWon && answers.size() == 2 && endFlagsOk &&
			round.isRoundFinished() && round.wordsWon() == 2);

		WordRound::Settings shortSettings = { 3, 3, 0.5, 2 };
		check("case 54 restart resets statistics and candidate list",
			round.start(shortSettings) == WordRound::StartResult::Ok &&
			round.wordsAsked() == 0 && round.wordsWon() == 0 &&
			round.totalGuesses() == 0 && round.remainingWords() == 2 &&
			!round.isRoundFinished());

		answers.clear();
		allWon = true;
		endFlagsOk = true;
		while (round.nextWord()) {
			WordRound::GuessResult result;
			if (!solveCurrent(round, { "cat", "dog" }, result) || !result.won)
				allWon = false;
			if (result.answer != "cat" && result.answer != "dog")
				allWon = false;
			if (answers.size() < 1) {
				if (result.roundFinished)
					endFlagsOk = false;
			}
			else if (!result.roundFinished) {
				endFlagsOk = false;
			}
			answers.push_back(result.answer);
		}
		check("case 55 new round uses the new length range",
			allWon && answers.size() == 2 && endFlagsOk &&
			round.isRoundFinished());

		WordRound::Settings all = { 1, Word::maxWordLen, 0.5, 1 };
		check("case 56 a wider restart restores all candidates",
			round.start(all) == WordRound::StartResult::Ok &&
			round.wordsAsked() == 0 && round.remainingWords() == 4);
	}

	void caseEarlyEnd()
	{
		static char words[3][Word::maxWordLen + 1] = { "cat", "dog", "bird" };
		WordRound round(words, 3);
		WordRound::Settings settings = { 3, 4, 0.5, 3 };
		check("case 57 start round for early end",
			round.start(settings) == WordRound::StartResult::Ok && round.nextWord());

		WordRound::GuessResult wrong = round.submitGuess("zzz");
		check("case 58 wrong guess before early end",
			wrong.outcome == WordRound::GuessOutcome::Wrong &&
			round.hasActiveWord() && round.totalGuesses() == 1);

		WordRound::Settings bad = settings;
		bad.minLength = 0;
		check("case 59 failed restart keeps the active question",
			round.start(bad) == WordRound::StartResult::InvalidLengthRange &&
			round.hasActiveWord() && round.totalGuesses() == 1);

		round.endRound();
		check("case 60 early end marks the round finished",
			round.isRoundFinished() && !round.hasActiveWord() &&
			round.display().empty() && !round.nextWord());
		check("case 61 early end keeps statistics",
			round.wordsAsked() == 1 && round.wordsWon() == 0 &&
			round.totalGuesses() == 1 &&
			round.submitGuess("cat").outcome == WordRound::GuessOutcome::InvalidInput);

		check("case 62 start after early end resets state",
			round.start(settings) == WordRound::StartResult::Ok &&
			!round.isRoundFinished() && !round.hasActiveWord() &&
			round.wordsAsked() == 0 && round.wordsWon() == 0 &&
			round.totalGuesses() == 0 && round.remainingWords() == 3);
	}

	void caseMaxWordLength()
	{
		static char word[1][Word::maxWordLen + 1] = {};
		for (unsigned i = 0; i < Word::maxWordLen; ++i)
			word[0][i] = 'a';
		word[0][Word::maxWordLen] = '\0';

		WordRound round(word, 1);
		WordRound::Settings settings = { Word::maxWordLen, Word::maxWordLen, 0.5, 2 };
		check("case 63 maxWordLen-length word is eligible and masked",
			round.start(settings) == WordRound::StartResult::Ok &&
			round.nextWord() &&
			round.display().size() == Word::maxWordLen &&
			countStars(round.display()) == Word::maxWordLen / 2);
	}

	void caseSeedReproducibility()
	{
		static char words[5][Word::maxWordLen + 1] = {
			"alpha", "bravo", "charlie", "delta", "echo"
		};
		WordRound first(words, 5, 2027u);
		WordRound second(words, 5, 2027u);
		WordRound::Settings settings = { 1, Word::maxWordLen, 0.5, 2 };
		bool drawOk = first.start(settings) == WordRound::StartResult::Ok &&
			second.start(settings) == WordRound::StartResult::Ok;
		bool maskOk = true;
		bool hintOk = true;
		bool finishOk = true;
		unsigned drawn = 0;

		while (drawOk) {
			bool firstHasNext = first.nextWord();
			bool secondHasNext = second.nextWord();
			if (firstHasNext != secondHasNext) {
				drawOk = false;
				break;
			}
			if (!firstHasNext)
				break;

			if (first.display() != second.display())
				maskOk = false;

			// 两次错误猜测：第一次给出逐字母提示，第二次用尽次数并结束本题。
			WordRound::GuessResult firstWrong = first.submitGuess("zzzz");
			WordRound::GuessResult secondWrong = second.submitGuess("zzzz");
			if (firstWrong.outcome != WordRound::GuessOutcome::Wrong ||
				secondWrong.outcome != WordRound::GuessOutcome::Wrong ||
				firstWrong.display != secondWrong.display ||
				firstWrong.revealedPosition != secondWrong.revealedPosition ||
				firstWrong.revealedLetter != secondWrong.revealedLetter)
				hintOk = false;

			firstWrong = first.submitGuess("zzzz");
			secondWrong = second.submitGuess("zzzz");
			if (firstWrong.outcome != WordRound::GuessOutcome::Exhausted ||
				secondWrong.outcome != WordRound::GuessOutcome::Exhausted ||
				firstWrong.answer != secondWrong.answer ||
				firstWrong.display != secondWrong.display ||
				firstWrong.roundFinished != secondWrong.roundFinished)
				finishOk = false;
			++drawn;
		}

		check("case 64 same seed replays draw order, masks and hints",
			drawOk && maskOk && hintOk && finishOk && drawn == 5 &&
			first.isRoundFinished() && second.isRoundFinished(),
			"two rounds with the same seed should behave identically");
	}

} // namespace

namespace WordRoundTest {

	int runTests()
	{
		g_pass = 0;
		g_fail = 0;

		std::printf("============================================================\n");
		std::printf(" WordRound module self-test\n");
		std::printf("============================================================\n");

		caseSettings();
		caseMaskInvalidAndCorrect();
		caseHintsAndExhaustion();
		caseMultiWordFlow();
		caseConstructorCleaning();
		caseLengthFilterAndRestart();
		caseEarlyEnd();
		caseMaxWordLength();
		caseSeedReproducibility();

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

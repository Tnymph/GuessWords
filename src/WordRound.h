#pragma once

#include <cstddef>
#include <random>
#include <string>
#include <vector>

#include "wordlib.h"

// 随机出题与比对模块
//
// 当前实现：
//   - 按单词长度范围筛选，随机出题，一轮内不重复；
//   - 按比例随机隐藏字母，至少隐藏一个；
//   - 每题最多猜测次数，猜错后逐字母提示；
//   - 对完整单词做忽略大小写、忽略首尾空白的比对；
//   - 答题状态、提前结束和一轮统计；
//   - 可传入随机种子，使出题顺序与遮罩可复现。
//
// 词库文件读取由 wordlib 负责，界面交互由 Game 负责。
class WordRound {
public:
	struct Settings {
		unsigned minLength = 1;
		unsigned maxLength = Word::maxWordLen;
		double hiddenRatio = 0.5;
		unsigned maxGuesses = 6;
	};

	enum class StartResult {
		Ok,
		InvalidLengthRange,
		InvalidHiddenRatio,
		InvalidMaxGuesses,
		NoEligibleWord
	};

	enum class GuessOutcome {
		InvalidInput,	// 空串、含非英文字母、当前没有进行中的题目
		Correct,		// 猜对，本题结束
		Wrong,			// 猜错，但本题还有剩余次数
		Exhausted		// 猜错且次数用尽，本题结束
	};

	struct GuessResult {
		GuessOutcome outcome = GuessOutcome::InvalidInput;
		bool wordFinished = false;
		bool won = false;
		bool roundFinished = false;
		unsigned guessesUsed = 0;
		unsigned guessesLeft = 0;
		std::string display;
		std::string answer;			// 仅本题结束时给出答案
		std::size_t revealedPosition = std::string::npos;
		char revealedLetter = '\0';
	};

	struct LetterHintResult {
		GuessResult guess;
		std::vector<bool> matchedPositions;	// 与合法输入等长，按位与目标词一致（忽略大小写）为 true
		unsigned newlyRevealedCount = 0;	// 本次在原本为 '*' 的遮蔽位中直接猜中并揭露的字母数
	};

	// words 来自 Word::loadWord()。构造时会裁剪空白、转小写、过滤非法项并去重。
	// 不传 seed 时使用随机设备产生种子；传入 seed 时可用相同种子复现出题顺序与遮罩。
	WordRound(const char words[][Word::maxWordLen + 1], unsigned count);
	WordRound(const char words[][Word::maxWordLen + 1], unsigned count, unsigned seed);

	// 开始新一轮。设置不合法或没有符合条件的单词时返回对应结果，并保持原有状态不变。
	StartResult start(const Settings& settings);

	// 开始下一题；当前题尚未结束或没有剩余单词时返回 false。
	bool nextWord();

	// 跳过下一题（不计入本轮统计），用于读档续玩时对齐随机序列；当前题尚未结束或无剩余单词时返回 false。
	bool skipWord();

	// 主动放弃/跳过当前题（不计猜对），显示并返回正确答案；无进行中的题目时返回空串。
	std::string forfeitWord();

	// 玩家提前结束本轮。当前题计入出题数但不计猜对，已有统计保留。
	void endRound();

	// 提交完整单词；比较时忽略首尾空白和大小写。
	GuessResult submitGuess(const char* guess);

	// 提交完整单词并按列返回逐字母命中情况；遮蔽位命中时直接揭露，若无新命中则随机揭露 1 个兜底。
	LetterHintResult submitGuessWithLetterHints(const char* guessInput);

	const std::string& display() const noexcept;
	const Settings& settings() const noexcept;
	std::size_t remainingWords() const noexcept;
	bool hasActiveWord() const noexcept;
	bool isRoundFinished() const noexcept;
	bool hasStarted() const noexcept;

	unsigned guessesUsed() const noexcept;
	unsigned guessesLeft() const noexcept;

	// 本轮统计。
	std::size_t wordsAsked() const noexcept;
	std::size_t wordsWon() const noexcept;
	std::size_t totalGuesses() const noexcept;

private:
	enum class Phase {
		Idle,
		Playing,
		Finished
	};

	static bool normalizeWord(const char* text, std::string& output);
	void loadBank(const char words[][Word::maxWordLen + 1], unsigned count);
	void makeMask();
	bool revealOneLetter(std::size_t& position);
	void finishWord();

	std::vector<std::string> bank_;
	std::mt19937 rng_;
	Settings settings_;
	Phase phase_ = Phase::Idle;
	// 候选词在 bank_ 中的下标排列；洗牌后逐个取出，保证一轮内不重复。
	std::vector<std::size_t> order_;
	std::size_t cursor_ = 0;
	std::string current_;
	std::string display_;
	unsigned guessesUsed_ = 0;
	bool active_ = false;

	std::size_t wordsAsked_ = 0;
	std::size_t wordsWon_ = 0;
	std::size_t totalGuesses_ = 0;
};

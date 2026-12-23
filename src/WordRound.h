#pragma once

#include <cstddef>
#include <random>
#include <string>
#include <vector>

#include "wordlib.h"

// 随机出题与比对模块（初版）
//
// 初版只覆盖最小可用链路：
//   1. 按单词长度范围筛选词库，随机出题，一轮内不重复；
//   2. 按比例随机隐藏字母，保证至少隐藏一个字母；
//   3. 对玩家输入的完整单词做忽略大小写、忽略首尾空白的比对。
//
// 猜测次数、逐字母提示、提前结束、统计和 Game 界面接入留待后续实现。
class WordRound {
public:
	struct Settings {
		unsigned minLength = 1;
		unsigned maxLength = Word::maxWordLen - 1;
		double hiddenRatio = 0.5;
	};

	enum class StartResult {
		Ok,
		InvalidLengthRange,
		InvalidHiddenRatio,
		NoEligibleWord
	};

	// words 来自 Word::localWords()。构造时会对每个词再做一次裁剪、转小写和忽略空项。
	WordRound(const char words[][Word::maxWordLen], unsigned count);

	// 开始新一轮。设置不合法或没有符合条件的单词时返回对应结果，并保持原有状态不变。
	StartResult start(const Settings& settings);

	// 开始下一题并生成遮罩；本轮没有剩余候选词时返回 false。
	bool nextWord();

	// 当前题目显示的遮罩，例如 "**t"。
	const std::string& display() const noexcept;

	// 一轮中尚未抽出的单词数量（不包含当前题）。
	std::size_t remainingWords() const noexcept;

	// 提交完整单词；比较时忽略首尾空白和大小写。
	bool checkGuess(const char* guess) const;

private:
	static std::string normalize(const char* text);
	void makeMask();

	std::vector<std::string> bank_;
	std::mt19937 rng_;
	Settings settings_;
	std::vector<std::string> order_;
	std::size_t cursor_ = 0;
	std::string current_;
	std::string display_;
	bool hasCurrent_ = false;
};

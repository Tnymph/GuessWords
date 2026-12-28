#pragma once


// 修改字段时，请同步更新 SaveLoad.cpp 中的 fieldMap[] 映射表
struct GameData {
	// 随机数种子
	unsigned seed = 0;
	// 单个词语最大尝试次数
	unsigned maxChance = 1;
	// 遮蔽比例(0-100)，最少零个字符，实际遮蔽字符数向上取到下一阈值(如"word"中，1向上取到25，遮蔽一个字符)
	unsigned hideProportion = 25;
	// 鼓励等级（单个词语猜对后/当局结束后）
	unsigned encourageLevel = 0;



	// 历史单场最多猜对词数
	unsigned maxCorrectCount = 0;
	// 历史最大连续猜对数（按尝试）
	unsigned maxCombo = 0;
	// 历史单场最大猜对比例（按尝试）,0-100
	unsigned maxCorrectProportion = 0;

	// 历史猜对单词总数（按单词）
	unsigned totalCorrectWordCount = 0;
	// 历史总猜测词数（按单词）
	unsigned totalGuessWordCount = 0;
	// 历史平均猜对比例（按单词）
	unsigned averageCorrectWordProportion = 0;

	// 历史猜对单词总数（按尝试）
	unsigned totalCorrectAttempCount = 0;
	// 历史总猜测词数（按尝试）
	unsigned totalGuessAttempCount = 0;
	// 历史平均猜对比例（按尝试）
	unsigned averageCorrectAttemptProportion = 0;



	// 当前已猜测词语总数（已经结束的词语数，包括正确与错误）
	unsigned currentWordCount = 0;
	// 当前已猜对词语总数
	unsigned currentCorrectWordCount = 0;

	// 当前词语已猜次数
	unsigned currentWordGuessCount = 0;
	// 当局猜测尝试总数（一词猜多次时，所有猜测都计入）
	unsigned currentTotalGuessCount = 0;
	// 当局总词数
	unsigned totalWordCount = 0;
	// 当局猜对总数
	unsigned currentCorrectCount = 0;
};
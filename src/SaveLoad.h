#pragma once


// 修改字段时，请同步更新 SaveLoad.cpp 中的 fieldMap[] 映射表
// 各类平均/当前正确率（Proportion）需要在其他关联的数据更新时同步计算更新
// 当然，这个模块也是支持日志的
class Log;

struct GameData {
	Log* logPtr = nullptr;
	// 随机数种子
	unsigned seed = 0;
	// 单个词语最大尝试次数
	unsigned maxChance = 1;
	// 遮蔽比例(0-100)，最少零个字符，实际遮蔽字符数向上取到下一阈值(如"word"中，1向上取到25，遮蔽一个字符)
	unsigned hideProportion = 25;
	// 鼓励等级（单个词语猜对后/当局结束后）
	unsigned encourageLevel = 0;
	// 绑定的日志指针


	// 历史 所有 猜测 全对的场次(AP)
	unsigned allPerfect = 0;
	// 历史 所有 单词 全对的场次(FC)
	unsigned fullCombo = 0;

	// 历史 单场最多猜对词数
	unsigned maxCorrectWordCount = 0;
	// 历史 单场最大猜对比例（按尝试）,0-100(%)
	unsigned maxCorrectProportion = 0;

	// 历史 最大连续猜对数（按单词）
	unsigned maxWordCombo = 0;
	// 历史 最大连续猜对数（按尝试）
	unsigned maxAttemptCombo = 0;



	// 历史 猜对总数（每次猜一整词，按单词与按尝试的猜对数相同）
	unsigned totalCorrectCount = 0;
	// 历史 总猜测词数（按单词）
	unsigned totalGuessWordCount = 0;
	// 历史 总猜测次数（按尝试）
	unsigned totalGuessAttemptCount = 0;



	// 上一场 猜对总数
	unsigned lastCorrectCount = 0;
	// 上一场 总猜测词数（按单词）
	unsigned lastGuessWordCount = 0;
	// 上一场 总猜测次数（按尝试）
	unsigned lastGuessAttemptCount = 0;



	// 当前对局 总词数
	unsigned currentTotalWordCount = 0;
	// 当前对局 已猜测数（按单词）
	unsigned currentWordCount = 0;
	// 当前对局 已猜测数（按尝试）
	unsigned currentGuessCount = 0;
	// 当前对局 猜对总数
	unsigned currentCorrectCount = 0;
	// 当前词语 已猜次数
	unsigned currentWordAttemptCount = 0;

	// 当前对局 连续猜对数（按单词）
	unsigned currentWordCombo = 0;
	// 当前对局 连续猜对数（按尝试）
	unsigned currentAttemptCombo = 0;


	

};

namespace SaveLoad {
	// 默认存档地址
	inline const char* defaultSavePath = "./assets/save1";


}
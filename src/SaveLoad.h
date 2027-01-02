#pragma once


// 修改字段时，请同步更新下方的 SaveLoad::fieldMap[] 映射表
// 各类平均/当前正确率（Proportion）需要在其他关联的数据更新时同步计算更新
// 存档文件内，
// ;代表这一行为注释
// []内为提示，本行同样不影响游戏读取
// 其他行均为键值对，例如 abc=17 不允许使用空格，单行只允许 一个等号 出现
// 当然，这个模块也是支持日志的

class Log;

namespace SaveLoad {
	// 默认存档地址
	inline const char* defaultSavePath = "./assets/saves/save1.txt";
	// 新游戏的模板
	inline const char* DefaultGamePattern = "./assets/DefaultGamePattern.txt";
	// 字符串转化无符号整形（必须全部是数字）
	bool stou(const char* str, unsigned& num);
}

struct GameData {
	// 日志指针
	Log* logPtr = nullptr;
	// 存档地址,默认为默认地址
	const char* savePath = SaveLoad::defaultSavePath;


	// 随机数种子
	unsigned seed = 12345;
	// 单个词语最大尝试次数
	unsigned maxChance = 1;
	// 遮蔽比例(0-100)，最少零个字符，实际遮蔽字符数向上取到下一阈值(如"word"中，1向上取到25，遮蔽一个字符)
	unsigned hideProportion = 25;
	// 鼓励等级（单个词语猜对后/当局结束后）0-2
	unsigned encourageLevel = 0;
	// 最小单词长度（1-100）
	unsigned minWordLength = 1;
	// 最大单词长度（1-100）
	unsigned maxWordLength = 100;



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



	// 存档，未初始化地址则保存至默认地址
	bool save() const;
	// 读档，不提供地址则返回false，不新建存档
	bool load();
};

namespace SaveLoad {
	// 游戏数据在存档文件里，对应键的描述(名称)
	// 用于表示，存档内的键 和 程序内同名变量 的对应关系
	struct FieldDesc
	{
		const char* const key = "";
		unsigned GameData::* const value = nullptr;
	};

	// 映射表（增删字段时请与上方 GameData 保持同步）
	inline constexpr FieldDesc fieldMap[] = {
		{ "[settings]"              ,nullptr },
		{ "seed"                    ,&GameData::seed },
		{ "maxChance"               ,&GameData::maxChance },
		{ "hideProportion(%)"       ,&GameData::hideProportion },
		{ "encourageLevel"          ,&GameData::encourageLevel },
		{ "minWordLength"           ,&GameData::minWordLength },
		{ "maxWordLength"           ,&GameData::maxWordLength },

		{ "[history]"               ,nullptr },
		{ "allPerfect"              ,&GameData::allPerfect },
		{ "fullCombo"               ,&GameData::fullCombo },
		{ "maxCorrectWordCount"     ,&GameData::maxCorrectWordCount },
		{ "maxCorrectProportion"    ,&GameData::maxCorrectProportion },
		{ "maxWordCombo"            ,&GameData::maxWordCombo },
		{ "maxAttemptCombo"         ,&GameData::maxAttemptCombo },
		{ "totalCorrectCount"       ,&GameData::totalCorrectCount },
		{ "totalGuessWordCount"     ,&GameData::totalGuessWordCount },
		{ "totalGuessAttemptCount"  ,&GameData::totalGuessAttemptCount },

		{ "[last]"                  ,nullptr },
		{ "lastCorrectCount"        ,&GameData::lastCorrectCount },
		{ "lastGuessWordCount"      ,&GameData::lastGuessWordCount },
		{ "lastGuessAttemptCount"   ,&GameData::lastGuessAttemptCount },

		{ "[current]"               ,nullptr },
		{ "currentTotalWordCount"   ,&GameData::currentTotalWordCount },
		{ "currentWordCount"        ,&GameData::currentWordCount },
		{ "currentGuessCount"       ,&GameData::currentGuessCount },
		{ "currentCorrectCount"     ,&GameData::currentCorrectCount },
		{ "currentWordAttemptCount" ,&GameData::currentWordAttemptCount },
		{ "currentWordCombo"        ,&GameData::currentWordCombo },
		{ "currentAttemptCombo"     ,&GameData::currentAttemptCombo },
	};
}
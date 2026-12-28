#include "SaveLoad.h"


namespace {
	// 游戏数据在存档文件里，对应键的描述(名称)
	// 例如 player=Wu Yanzu 里面的 "player"
	struct FieldDesc
	{
		const char* const key = "";
		unsigned GameData::* const value = nullptr;
	};

	// 映射表（增删字段时请与 SaveLoad.h 中的 GameData 保持同步）
	constexpr FieldDesc fieldMap[] = {
		{ "seed"                            ,&GameData::seed },
		{ "maxChance"                       ,&GameData::maxChance },
		{ "hideProportion"                  ,&GameData::hideProportion },
		{ "encourageLevel"                  ,&GameData::encourageLevel },

		{ "maxCorrectCount"                 ,&GameData::maxCorrectCount },
		{ "maxCombo"                        ,&GameData::maxCombo },
		{ "maxCorrectProportion"            ,&GameData::maxCorrectProportion },
		{ "averageCorrectAttemptProportion" ,&GameData::averageCorrectAttemptProportion },
		{ "averageCorrectWordProportion"    ,&GameData::averageCorrectWordProportion },

		{ "currentWordCount"                ,&GameData::currentWordCount },
		{ "currentCorrectWordCount"         ,&GameData::currentCorrectWordCount },

		{ "currentWordGuessCount"           ,&GameData::currentWordGuessCount },
		{ "currentTotalGuessCount"          ,&GameData::currentTotalGuessCount },
		{ "totalWordCount"                  ,&GameData::totalWordCount },
		{ "currentCorrectCount"             ,&GameData::currentCorrectCount },
	};
}
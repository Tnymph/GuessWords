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
		{ "seed"                    ,&GameData::seed },
		{ "maxChance"               ,&GameData::maxChance },
		{ "hideProportion"          ,&GameData::hideProportion },
		{ "encourageLevel"          ,&GameData::encourageLevel },

		{ "allPerfect"              ,&GameData::allPerfect },
		{ "fullCombo"               ,&GameData::fullCombo },
		{ "maxCorrectWordCount"     ,&GameData::maxCorrectWordCount },
		{ "maxCorrectProportion"    ,&GameData::maxCorrectProportion },
		{ "maxWordCombo"            ,&GameData::maxWordCombo },
		{ "maxAttemptCombo"         ,&GameData::maxAttemptCombo },

		{ "totalCorrectCount"       ,&GameData::totalCorrectCount },
		{ "totalGuessWordCount"     ,&GameData::totalGuessWordCount },
		{ "totalGuessAttemptCount"  ,&GameData::totalGuessAttemptCount },

		{ "lastCorrectCount"        ,&GameData::lastCorrectCount },
		{ "lastGuessWordCount"      ,&GameData::lastGuessWordCount },
		{ "lastGuessAttemptCount"   ,&GameData::lastGuessAttemptCount },

		{ "currentTotalWordCount"   ,&GameData::currentTotalWordCount },
		{ "currentWordCount"        ,&GameData::currentWordCount },
		{ "currentGuessCount"       ,&GameData::currentGuessCount },
		{ "currentCorrectCount"     ,&GameData::currentCorrectCount },
		{ "currentWordAttemptCount" ,&GameData::currentWordAttemptCount },
		{ "currentWordCombo"        ,&GameData::currentWordCombo },
		{ "currentAttemptCombo"     ,&GameData::currentAttemptCombo },
	};
}
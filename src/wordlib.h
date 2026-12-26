#pragma once

// ============================================================
//  词库模块（wordlib）
//  职责：从词库文件读取单词，填充到调用方提供的二维字符数组，
//        并提供单词判重查询。不依赖 Log / Console，不自行打印。
// ============================================================
namespace Word {
	// 词库最多容纳的单词数（二维数组的行数上限）
	inline const unsigned maxWords = 100;

	// 单个单词缓冲区的长度（含结尾 '\0'，即最长 99 个有效字符）
	inline const unsigned maxWordLen = 100;

	// 从 filename 指定的词库文件读取单词，写入调用方提供的二维数组
	// words    : 调用方持有的二维数组 words[maxWords][maxWordLen]，由本函数填充
	// capacity : 最多允许写入的行数，通常传 maxWords，防止越界
	// filename : 词库文件路径
	// 处理规则 : 去首尾空白、跳过空行、统一转小写、忽略重复词，保持首次出现顺序
	// 返回值   : 实际读入的有效单词数；0 表示文件打不开、无可用词或出现超长行
	// 错误约定 : 本函数只以返回值 0 汇报失败，提示信息由调用方打印
	unsigned loadWord(char words[][maxWordLen], unsigned capacity, const char* filename);

	// 判断 word 是否已存在于 words[0..count-1] 中（逐字符精确比较，区分大小写）
	// words : 已读入的单词二维数组
	// count : 有效单词个数，只检查前 count 行，不访问未初始化的行
	// word  : 待查找的 C 风格字符串
	// 返回值 : 存在返回 true，不存在返回 false
	bool containsWord(char words[][maxWordLen], unsigned count, const char* word);
}

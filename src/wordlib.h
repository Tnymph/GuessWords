#pragma once

// ============================================================
//  词库模块（wordlib）
//  职责：从词库文件读取单词，填充到调用方提供的二维字符数组，
//        并提供单词判重查询。不依赖 Log / Console，不自行打印。
// ============================================================
namespace Word {
	// 词库最多容纳的单词数（二维数组的行数上限）
	inline const unsigned maxWords = 100;

	// 单个单词的最大字符数（不含结尾 '\0'）
	// 单词数组每行的长度应为 maxWordLen + 1 字节
	inline const unsigned maxWordLen = 100;

	// 从 filename 指定的词库文件读取单词，写入调用方提供的二维数组
	// words    : 调用方持有的二维数组 words[maxWords][maxWordLen + 1]，由本函数填充
	// capacity : 最多允许写入的行数，通常传 maxWords，防止越界
	// filename : 词库文件路径
	// 处理规则 : 去首尾空白、跳过空行、统一转小写、忽略重复词，保持首次出现顺序；
	//            恰好 maxWordLen 个字符的单词合格，超过则视为超长行并跳过
	// 返回值   : >= 0 表示成功，值为读入的有效单词数；
	//            < 0 表示出错（空指针、文件打不开或出现超长行），
	//            实际读入词数 = -返回值 - 1（如 -2 表示读入 1 个词且出错）
	// 错误约定 : 本函数只通过返回值汇报结果，提示信息由调用方打印
	int loadWord(char words[][maxWordLen + 1], unsigned capacity, const char* filename);

	// 原地去掉 C 风格字符串首尾空白，返回有效长度（传入 nullptr 返回 0）
	unsigned trim(char* str);

	// 判断 word 是否已存在于 words[0..count-1] 中（逐字符精确比较，区分大小写）
	// words : 已读入的单词二维数组，每行长度为 maxWordLen + 1
	// count : 有效单词个数，只检查前 count 行，不访问未初始化的行
	// word  : 待查找的 C 风格字符串
	// 返回值 : 存在返回 true，不存在或传入空指针返回 false
	bool containsWord(char words[][maxWordLen + 1], unsigned count, const char* word);
}

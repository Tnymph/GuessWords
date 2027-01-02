#include <fstream>
#include "wordlib.h"

namespace {

	// 判断是否为空白字符：空格、制表、回车、换行、换页、垂直制表
	// 手写判断而不使用 <cctype>，避免 char 为负值时 isspace 的未定义行为
	bool isBlank(char c) {
		return c == ' ' || c == '\t' || c == '\r'
			|| c == '\n' || c == '\f' || c == '\v';
	}

	// 单个字符大写转小写，其余字符原样返回（只处理 ASCII 字母）
	char toLower(char c) {
		if (c >= 'A' && c <= 'Z') return c + ('a' - 'A');
		return c;
	}

} // namespace

namespace Word {

	// 原地去掉字符串首尾空白：把有效内容搬到开头并补 '\0'，返回有效长度
	// 有效段起点 first >= 0，从前向后搬运不会覆盖尚未读取的字符
	unsigned trim(char* str) {
		if (str == nullptr) return 0;
		unsigned n = 0, first = 0;
		while (str[n] != '\0') ++n;
		while (first < n && isBlank(str[first])) ++first;
		unsigned last = n;
		while (last > first && isBlank(str[last - 1])) --last;

		unsigned len = last - first;
		for (unsigned i = 0; i < len; i++) {
			str[i] = str[first + i];
		}
		str[len] = '\0';
		return len;
	}

	// 读取词库并填充 words[0..count-1]。
	// 成功返回读入的单词数（>= 0）；出错返回负数，实际词数 = -返回值 - 1。
	// 出错包括：传入空指针、文件打不开、出现过超长行（超长行跳过，其余词照常读入）。
	int loadWord(char words[][maxWordLen + 1], unsigned capacity, const char* filename) {
		if (words == nullptr || filename == nullptr) {
			return -1;   // 参数无效：出错且 0 个词
		}

		std::ifstream ifile(filename);
		if (!ifile) {
			return -1;   // 文件打不开：出错且 0 个词（不输出提示，由调用方打印）
		}

		bool hasOverlong = false;   // 是否遇到过超长行
		unsigned count = 0;
		// 一行缓冲：maxWordLen 个有效字符 + 预留 32 字节给首尾空白与 "\r\n" + 结尾 '\0'
		char line[maxWordLen + 32];

		while (count < capacity) {
			ifile.getline(line, maxWordLen + 32);
			// getline 最多取 maxWordLen + 31 个字符；若读满并置了 failbit，
			// 说明缓冲封顶仍未遇到换行：丢弃该行剩余字符并跳过它

			if (ifile.fail() && ifile.gcount() == maxWordLen + 31) {
				ifile.clear();
				while (ifile.ignore(1024, '\n') && ifile.gcount() == 1024) {
					ifile.clear();
				}
				hasOverlong = true;
				continue;
			}

			// 正常读到文件末尾，且这一轮没有取出任何字符
			if (ifile.eof() && ifile.gcount() == 0) break;

			unsigned len = trim(line);          // 去掉首尾空白（含 Windows 的 \r）
			if (len == 0) continue;             // 空行跳过

			// 有效内容超过 maxWordLen 个字符：跳过该行并标记错误
			if (len > maxWordLen) {
				hasOverlong = true;
				continue;
			}

			for (unsigned j = 0; j < len; j++) {
				line[j] = toLower(line[j]);     // 统一转小写
			}
			if (containsWord(words, count, line)) continue;   // 去重

			// 存入 words[count]（每行 maxWordLen + 1 字节，可容纳 len + '\0'）
			for (unsigned j = 0; j <= len; j++) {
				words[count][j] = line[j];
			}
			count++;
		}

		// 出错统一用负数编码，并保留已读入的词数：实际词数 = -返回值 - 1
		if (hasOverlong) return -(static_cast<int>(count) + 1);
		return static_cast<int>(count);
	}

} // namespace Word

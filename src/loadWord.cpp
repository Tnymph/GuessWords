#include <fstream>
#include "wordlib.h"

namespace {

	// 判断是否为空白字符：空格、制表、回车、换行、换页、垂直制表
	// 手写判断而不使用 <cctype>，避免 char 为负值时 isspace 的未定义行为
	bool isBlank(char c) {
		return c == ' ' || c == '\t' || c == '\r'
			|| c == '\n' || c == '\f' || c == '\v';
	}

	// 原地去掉字符串首尾空白：把有效内容搬到开头并补 '\0'，返回有效长度
	// 有效段起点 first >= 0，从前向后搬运不会覆盖尚未读取的字符
	unsigned trim(char* a) {
		unsigned n = 0, first = 0;
		while (a[n] != '\0') ++n;
		while (first < n && isBlank(a[first])) ++first;
		unsigned last = n;
		while (last > first && isBlank(a[last - 1])) --last;

		unsigned len = last - first;
		for (unsigned i = 0; i < len; i++) {
			a[i] = a[first + i];
		}
		a[len] = '\0';
		return len;
	}

	// 单个字符大写转小写，其余字符原样返回（只处理 ASCII 字母）
	char toLower(char c) {
		if (c >= 'A' && c <= 'Z') return c + ('a' - 'A');
		return c;
	}

} // namespace

namespace Word {

	// 读取词库并填充 words[0..count-1]，返回有效单词数；失败或超长行返回 0
	unsigned loadWord(char words[][maxWordLen], unsigned capacity, const char* filename) {
		std::ifstream ifile(filename);
		if (!ifile) {
			return 0;   // 这里只汇报失败，并不输出提示，打印交给调用方
		}

		bool hasOverlong = false;   // 是否遇到过超过缓冲区的行
		unsigned count = 0;
		char line[maxWordLen];

		while (count < capacity) {
			ifile.getline(line, maxWordLen);

			// getline 最多取 maxWordLen-1 个字符；若读满并置了 failbit，
			// 说明这一行超长：丢弃该行剩余字符，跳过它，最后按错误返回 0
			if (ifile.fail() && ifile.gcount() == maxWordLen - 1) {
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
			for (unsigned j = 0; j < len; j++) {
				line[j] = toLower(line[j]);     // 统一转小写
			}
			if (containsWord(words, count, line)) continue;   // 去重

			// 存入 words[count]，并补上字符串结束符
			unsigned j = 0;
			while (line[j] != '\0') {
				words[count][j] = line[j];
				j++;
			}
			words[count][j] = '\0';
			count++;
		}

		// 出现超长行时按错误处理，返回 0（与打开文件失败一致）
		if (hasOverlong) return 0;
		return count;
	}

} // namespace Word

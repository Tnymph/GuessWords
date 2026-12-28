#include "wordlib.h"

namespace Word {

	// 判断 word 是否已存在于 words[0..count-1] 中
	// 只查前 count 行；两个字符串必须同时走到 '\0' 才算完全相同
	bool containsWord(char words[][maxWordLen + 1], unsigned count, const char* word) {
		if (words == nullptr || word == nullptr) return false;
		for (unsigned i = 0; i < count; i++) {
			unsigned j = 0;
			while (words[i][j] != '\0' && word[j] != '\0' && words[i][j] == word[j]) {
				j++;
			}
			if (words[i][j] == '\0' && word[j] == '\0') return true;
		}
		return false;
	}

} // namespace Word

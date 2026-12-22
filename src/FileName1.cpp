#include<iostream>
#include"wordlib.h"
using namespace std;

namespace Word {
	bool containsWord(char words[][maxWordLen], unsigned count, const char* word) {
		for (unsigned i = 0;i < count;i++) {
			unsigned j = 0;
			while (words[i][j] != '\0' && word[j] != '\0' && words[i][j] == word[j]) {
				j++;
			}
			if (words[i][j] == '\0' && word[j] == '\0')return true;
		}
		return false;
	}
}
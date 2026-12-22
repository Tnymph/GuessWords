#include<fstream>
#include"wordlib.h"
using namespace std;

namespace {
	bool isBlank(char c) {
		if (c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\f' || c == '\v')return true;
		else return false;
	}

	unsigned trim(char* a) {
		unsigned n = 0, first = 0;
		while (a[n] != '\0')++n;
		while (first < n && isBlank(a[first]))first++;
		unsigned last = n;
		while (last > first && isBlank(a[last - 1]))--last;

		unsigned len = last - first;
		for (unsigned i = 0;i < len;i++) {
			a[i] = a[first + i];
		}
		a[len] = '\0';
		return len;
	}

	char toLower(char c) {
		if (c >= 'A' && c <= 'Z')return c + ('a' - 'A');
		return c;
	}
}

namespace Word {
	unsigned localWords(char words[][maxWordLen], unsigned capacity, const char* filename) {
		ifstream ifile(filename);
		if (!ifile) {
			return 0;
		}//这里只汇报失败，并不输出提示，打印交给调用方
		unsigned count = 0;
		char line[maxWordLen];
		while (count < capacity && ifile.getline(line, maxWordLen)) {
			unsigned len = trim(line);//去掉首尾空白
			if (len == 0) continue;//空行跳过
			for (unsigned j = 0;j < len;j++) {
				line[j] = toLower(line[j]);
			}//转小写
			//去重
			if (containsWord(words, count, line))continue;
			//存入
			unsigned j = 0;
			while (line[j] != '\0') {
				words[count][j] = line[j];
				j++;
			}
			words[count][j] = '\0';
			count++;
		}
		return count;
	}
}

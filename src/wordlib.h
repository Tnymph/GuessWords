#pragma once
namespace Word {
	inline const unsigned maxWords = 100;
	inline const unsigned maxWordLen = 100;
	unsigned localWords(char words[][maxWordLen], unsigned capacity, const char* filename);
	bool containsWord(char words[][maxWordLen], unsigned count, const char* word);
}
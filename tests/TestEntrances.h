#pragma once
#include "Log.h"

void test_log(Log* log = nullptr);

void test_console(Log* log = nullptr);

void test_saveload(Log* log = nullptr, const char* savePath = nullptr, const char* loadPath = nullptr);

namespace Word {

	// 词库模块自检入口（tests/WordTest.cpp 实现）
	// 全部用例通过返回 true；有失败返回 false
	bool test_word();

} // namespace Word

namespace WordRoundTest {

	// 随机出题与比对模块自检入口（tests/WordRoundTest.cpp 实现）
	// 全部用例通过返回 true；有失败返回 false
	bool test_word_round();

} // namespace WordRoundTest
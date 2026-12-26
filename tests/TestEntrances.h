#pragma once
#include "Log.h"

void test_log(Log* log);

void test_console(Log* log);

namespace Word {

	// 词库模块自检入口（tests/WordTest.cpp 实现）
	// 全部用例通过返回 true；有失败返回 false
	bool test_word();

} // namespace Word
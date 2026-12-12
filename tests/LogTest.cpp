#include "AllTestEntrances.h"
#include "Log.h"

static void test_log_add(bool abortTest)
{
	// 普通的压入
	Log::add(Log::the_log_stack_is_full);

	// 自定义压入
	Log::add({ Log::Normal,"abc?ccb!" });
	Log::add({ Log::Success,"abc?ccb!" });
	Log::add({ Log::Attention,"abc?ccb!" });
	Log::add({ Log::Warning,"abc?ccb!" });

	// 栈满测试
	if (abortTest)
		while (Log::logPos <= Log::size)
			Log::add({ Log::Normal,"abccba" });
}

static void test_log_clear()
{
	Log::clear();
}

void test_log(bool abortTest)
{
	test_log_add(abortTest);
	test_log_clear();
}
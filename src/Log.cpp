#include "Log.h"

void Log::add(Log::Entry entry)
{
	// 仅在调试模式生效
	if (!Log::debugging || Log::abort)
		return;

	// 插入日志
	Log::content[Log::logPos] = entry;

	// 执行前，若只剩两个空位，则插入该错误后结束程序
	if (Log::logPos == Log::size - 2) {
		Log::logPos++;
		add(Log::the_log_stack_is_full);
		Log::abort = true;
		return;
	}

	// 插入位置后移，以遍下一次插入
	Log::logPos++;
}

void Log::clear()
{
	// 仅在调试模式生效
	if (!Log::debugging)
		return;

	for (int pos = 0;pos < Log::size;pos++) {
		Log::content[pos] = {};
	}
}
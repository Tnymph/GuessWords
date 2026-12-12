#pragma once

// 该命名空间掌管程序的运行日志，而不是猜词时正确与否的提示 
namespace Log
{
	// 调试模式
	inline const bool debugging = true;

	// 日志的状态类型
	enum State {
		Normal = 0,
		Success = 1,
		Attention = 2,
		Warning = 3
	};

	// 日志格式
	// 日志信息应当包含：运行的函数，是否错误，错误类型是什么
	struct Entry {
		State state = Normal;
		const char* content = "";
	};

	// 每次压入新一条日志，都需要改动下一条的起始位置
	inline const unsigned size = 2048;
	inline Entry content[size] = {};
	inline int logPos = 0;
	inline bool abort = false;

	// 压入一条日志
	// 容量不足时直接报错，中止运行
	// 存满时的start实际等于size + 1
	void add(Log::Entry entry);

	// 清除积压的所有日志信息
	void clear();
}

// 所有类型的日志也都存储在这个命名空间
namespace Log
{
	inline const Entry the_log_stack_is_full = {
		Warning,
		"The log stack is full"
	};
}
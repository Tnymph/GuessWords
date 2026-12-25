#pragma once
#include <iostream>
#include <Windows.h>
#include "Log.h"

// 控制台模块依赖日志模块
// 初始化时必须传入日志指针，否则在调用时会报错
namespace Console 
{
	// 内容的类型（决定他们的颜色等）
	enum Type{
		Success = 0,
		Normal = 1,
		Attention = 2,
		Warning = 3
	};

	// 默认单挑输出最大长度
	inline const unsigned defaultOutputMsgLength = 20;
	// 默认单条输入缓冲区大小
	inline const unsigned defaultInputSize = 256;
	// 消息列表最多消息数
	inline const unsigned msgListMaxCount = 512;

	// 消息，包含内容、状态
	struct Msg
	{
		Type m_type = Normal;
		char* m_content = nullptr;
	};

	// 控制台初始化，必须传入有效的日志指针，编码默认为UTF8
	void setup(Log* log, unsigned codePageIdentifier = CP_UTF8);

	// 控制台清理，重置终端颜色并解绑日志指针
	void clearup();

	// 检查消息是否为空
	bool msgIsEmpty(const Msg& msg);

	// 重置之后的消息为指定颜色
	void changeColor(Type type);

	// 最基本的打印，单色（可直接传字符串指针，或传 Msg 结构体）
	void print(const char* content, Type type = Normal);
	void print(const Msg& msg);
	// 可实现多种颜色的打印，传入消息数组；触及空哨兵停止
	// 提供了指定长度的重载
	void print(const Msg msgList[]);
	void print(const Msg msgList[], unsigned msgCount);
	void print(const char* msgList[], unsigned msgCount);

	// 单纯的获取输入，要求传入单个字符指针作为参数（maxLen 为缓冲区容量）
	void get(char* answer, unsigned maxLen = defaultInputSize);
	// 单纯获取多个输入，要求传入一个消息的数组，以及它的长度
	// 每个输入之间用换行分隔；允许使用特定字符表示所有输入的结束(必须出现在行首)
	void get(char* answers[], unsigned len, char stopSign = '\0', unsigned maxLen = defaultInputSize);
	
	// 用于询问，直接传引用，便于获得返回值
	void ask(Msg msg, char* answer, unsigned maxLen = defaultInputSize);
	// 一问多答，要求传入一个消息的数组，以及它的长度，允许使用特定停止词
	void ask(Msg msg, char* msgList[], unsigned len, char stopSign = '\0', unsigned maxLen = defaultInputSize);

	// 控制台导出错误报告
	void exportErr();
}

namespace Console::ROLogEntry
{
	inline const Log::ROEntry changeColor_undefined_message_type = {
		Log::Warning,
		"changeColor : Undefined message type"
	};
	inline const Log::ROEntry single_print_the_message_is_empty = {
		Log::Attention,
		"print(single): The message is empty"
	};
	inline const Log::ROEntry multiple_print_the_message_list_is_empty = {
		Log::Attention,
		"print(multiple): The message list is empty"
	};
	inline const Log::ROEntry multiple_get_get_no_message = {
		Log::Attention,
		"get(multiple): Get no message"
	};
	inline const Log::ROEntry multiple_get_too_much_input = {
		Log::Warning,
		"get(multiple): Too much input"
	};
	inline const Log::ROEntry get_buffer_is_null = {
		Log::Warning,
		"get: Target buffer is null"
	};
	inline const Log::ROEntry get_input_too_long = {
		Log::Attention,
		"get: Input too long, truncated"
	};
	inline const Log::ROEntry single_ask_begin = {
		Log::Execution,
		"ask(single): Begin"
	};
	inline const Log::ROEntry single_ask_end = {
		Log::Execution,
		"ask(single): End"
	};
	inline const Log::ROEntry multi_ask_begin = {
		Log::Execution,
		"ask(multi): Begin"
	};
	inline const Log::ROEntry multi_ask_end = {
		Log::Execution,
		"ask(multi): End"
	};
}

namespace Console::ansi {
	// 前景色
	inline const char RESET[] = "\x1b[0m";		// 重置
	inline const char RED[] = "\x1b[31m";		// 红
	inline const char GREEN[] = "\x1b[32m";		// 绿
	inline const char YELLOW[] = "\x1b[33m";	// 黄
	inline const char CYAN[] = "\x1b[36m";		// 青
	inline const char WHITE[] = "\x1b[37m";		// 白

	// 清屏
	inline const char CLEAR[] = "\x1b[2J\x1b[H";				// 清可见区 + 光标归位
	inline const char CLEAR_ALL[] = "\x1b[3J\x1b[2J\x1b[H";		// 连回滚缓冲一起清
}
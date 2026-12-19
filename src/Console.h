#pragma once
#include <iostream>
#include <Windows.h>
#include "Log.h"

namespace Console 
{
	inline Log log;
	// 内容的类型（决定他们的颜色等）
	enum Type{
		Success = 0,
		Normal = 1,
		Attention = 2,
		Warning = 3
	};

	// 消息长度最大值
	inline const unsigned msgSize = 256;
	// 消息列表最多消息数
	inline const unsigned msgListMaxCount = 512;

	// 消息，包含内容、状态
	struct Msg
	{
		Type m_type = Normal;
		char* m_content = nullptr;
	};

	// 控制台初始化，默认为UTF8
	void setup(unsigned codePageIdentifier = CP_UTF8);

	// 检查消息是否为空
	bool msgIsEmpty(const Msg& msg);

	// 重置之后的消息为指定颜色
	void changeColor(Type type);

	// 最基本的打印，单色
	void print(const Msg& msg);
	// 可实现多种颜色的打印，要求传入一个消息的数组
	void Print(Msg msgList[]);

	// 单纯的获取输入，要求传入单个引用作为参数
	void get(Msg& answer);
	// 单纯获取多个输入，要求传入一个消息的数组，以及它的长度
	void get(Msg msgList[], int len);

	// 用于询问，直接传引用，便于获得返回值
	void ask(Msg msg, Msg& answer);
	// 一问多答，要求传入一个消息的数组，以及它的长度
	void ask(Msg msg, Msg msgList[], int len);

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
	inline const Log::ROEntry single_print_the_message_is_too_large = {
		Log::Warning,
		"print(single): The message is too large"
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
		"get(multiple): Get no message"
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
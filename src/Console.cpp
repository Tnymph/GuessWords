#include "Console.h"
#include <cstdlib>
#include <limits>
#include <iostream>
#include <Windows.h>
#include "Log.h"

// 控制台仅绑定单个日志
static Log* logPtr = nullptr;

// 预设的日志内容
namespace
{
	// 换色
	const Log::ROEntry changeColor_invalid_type = {
		Log::Warning,
		"changeColor : Undefined message type"
	};
	// 打印
	const Log::ROEntry print_success = {
		Log::Success,
		"print: Success"
	};
	const Log::ROEntry print_empty = {
		Log::Attention,
		"print: Empty message"
	};
	const Log::ROEntry multi_print_begin = {
		Log::Execution,
		"print(multi): Begin"
	};
	const Log::ROEntry multi_print_end = {
		Log::Execution,
		"print(multi): End"
	};
	// 读取
	const Log::ROEntry get_success = {
		Log::Success,
		"get: Success"
	};
	const Log::ROEntry get_only_zero = {
		Log::Success,
		"get: only \\0"
	};
	const Log::ROEntry get_too_long = {
		Log::Attention,
		"get: Input too long, truncated"
	};
	const Log::ROEntry get_null_buffer = {
		Log::Warning,
		"get: Target buffer is null"
	};
	// 询问
	const Log::ROEntry ask_begin = {
		Log::Execution,
		"ask: Begin"
	};
	const Log::ROEntry ask_end = {
		Log::Execution,
		"ask: End"
	};
}
// 切换颜色用到的ansi代码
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

// 检查是否已注册有效日志指针，未初始化或传入空指针则直接终止程序
static inline void checkInit()
{
	if (logPtr == nullptr) {
		std::cerr << "Fatal: Console has no valid Log registered!\n";
		std::abort();
	}
}

void Console::init(Log* log, unsigned codePageIdentifier)
{
	logPtr = log;
	checkInit();
	SetConsoleOutputCP(codePageIdentifier);
	SetConsoleCP(codePageIdentifier);

	// 将控制台调整为彩色
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	if (hOut != INVALID_HANDLE_VALUE && hOut != nullptr) {
		DWORD mode = 0;
		if (GetConsoleMode(hOut, &mode)) {
			SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
		}
	}
}

void Console::cleanup()
{
	std::cout << Console::ansi::RESET;
	logPtr = nullptr;
}

void Console::changeColor(Console::Type type)
{
	checkInit();
	std::cout << Console::ansi::RESET;
	switch (type)
	{
	case Console::Normal:
		std::cout << Console::ansi::WHITE;
		break;

	case Console::Success:
		std::cout << Console::ansi::GREEN;
		break;

	case Console::Attention:
		std::cout << Console::ansi::YELLOW;
		break;

	case Console::Warning:
		std::cout << Console::ansi::RED;
		break;

	default:
		std::cout << Console::ansi::WHITE;
		logPtr->add(changeColor_invalid_type);
	}
}

bool Console::msgIsEmpty(const Console::Msg& msg)
{
	checkInit();
	// 这里必须先判断是否为空指针，避免对nullptr解引用造成段错误
	// 唉，血的教训
	if (msg.m_content == nullptr)
		return true;
	if (msg.m_content[0] == '\0')
		return true;
	return false;
}

void Console::print(const char* content, Console::Type type)
{
	checkInit();
	// 这里和上面的msgIsEmpty()一样，利用短路求值
	// 必须先判断是不是空指针，唉
	if (content == nullptr || content[0] == '\0') {
		logPtr->add(print_empty);
		return;
	}
	// 换颜色，然后打印
	Console::changeColor(type);
	std::cout << content;
	Console::changeColor(Console::Normal);
	logPtr->add(print_success);
}

void Console::print(const Console::Msg& msg)
{
	// 判断 msg 是否为空
	if (msgIsEmpty(msg)) {
		logPtr->add(print_empty);
		return;
	}
	Console::print(msg.m_content, msg.m_type);
}

void Console::print(const Console::Msg msgList[])
{
	checkInit();
	logPtr->add(multi_print_begin);
	if (msgList == nullptr || msgIsEmpty(msgList[0])) {
		logPtr->add(print_empty);
		goto END;
	}
	// 不断执行，直到遇见空指针、{}，或是'\0'
	for (unsigned pos = 0; !Console::msgIsEmpty(msgList[pos]); pos++) {
		Console::print(msgList[pos]);
	}

END:
	// 这里是统一的出口
	// 也就能解释为什么multi_print_end的等级是“Execution”
	// 因为判空、单条成功等信息已经记录，很难使用一个等级来概括所有打印的成功与否
	logPtr->add(multi_print_end);
}

void Console::print(const char* const msgList[], Console::Type type)
{
	checkInit();
	logPtr->add(multi_print_begin);
	if (msgList == nullptr || msgList[0] == nullptr || msgList[0][0] == '\0') {
		logPtr->add(print_empty);
		goto END;
	}

	for (unsigned pos = 0; msgList[pos] != nullptr && msgList[pos][0] != '\0'; pos++) {
		Console::print(msgList[pos], type);
	}

END:
	logPtr->add(multi_print_end);
}

void Console::get(char* getMsg, unsigned maxLen)
{
	checkInit();
	if (getMsg == nullptr || maxLen == 0) {
		logPtr->add(get_null_buffer);
		return;
	}

	if (maxLen == 1) {
		getMsg[0] = '\0';
		logPtr->add(get_only_zero);
		return;
	}

	std::cin.getline(getMsg, maxLen);
	if (!std::cin.fail() || std::cin.eof()) {
		logPtr->add(get_success);
		return;
	}

	std::cin.clear();
	std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
	logPtr->add(get_too_long);
}

void Console::ask(const Console::Msg& question, char* answer, unsigned maxLen)
{
	checkInit();
	logPtr->add(ask_begin);
	Console::print(question);
	Console::get(answer, maxLen);
	logPtr->add(ask_end);
}

void Console::exportLog()
{
	checkInit();
	auto logType2MsgType = [](const Log::Entry& logEntry) -> Console::Msg {
		Type type;
		switch (logEntry.m_type) {
		case Log::Success:
			type = Success;
			break;
		case Log::Attention:
			type = Attention;
			break;
		case Log::Warning:
			type = Warning;
			break;
		case Log::Execution:
		default:
			type = Normal;
			break;
		}
		return {
			type,
			logEntry.m_content
		};
		};

	while (true) {
		Log::Entry tempEntry = logPtr->release();
		if (tempEntry.m_content == nullptr)
			break;
		if (tempEntry.m_content[0] == '\0')
			continue;

		std::cout << '\n';
		changeColor(logType2MsgType(tempEntry).m_type);
		std::cout << tempEntry.m_content;
	}
	std::cout << std::endl << Console::ansi::RESET;
}
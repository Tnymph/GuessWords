#include "Console.h"
#include <cstdlib>
#include <limits>

// 控制台仅绑定单个日志
static Log* logPtr = nullptr;

// 检查是否已注册有效日志指针，未初始化或传入空指针则直接终止程序
static inline void checkSetup()
{
	if (logPtr == nullptr) {
		std::cerr << "Fatal: Console has no valid Log registered!\n";
		std::abort();
	}
}

void Console::setup(Log* log, unsigned codePageIdentifier)
{
	logPtr = log;
	checkSetup();
	SetConsoleOutputCP(codePageIdentifier);
	SetConsoleCP(codePageIdentifier);

	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	if (hOut != INVALID_HANDLE_VALUE && hOut != nullptr) {
		DWORD mode = 0;
		if (GetConsoleMode(hOut, &mode)) {
			SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
		}
	}
}

void Console::clearup()
{
	std::cout << Console::ansi::RESET;
	logPtr = nullptr;
}

void Console::changeColor(Console::Type type)
{
	checkSetup();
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
		logPtr->add(Console::ROLogEntry::changeColor_undefined_message_type);
	}
}

bool Console::msgIsEmpty(const Console::Msg& msg)
{
	checkSetup();
	if (msg.m_content == nullptr)
		return true;
	if (msg.m_content[0] == '\0')
		return true;
	return false;
}

void Console::print(const char* content, Console::Type type)
{
	checkSetup();
	if (content == nullptr || content[0] == '\0') {
		logPtr->add(Console::ROLogEntry::single_print_the_message_is_empty);
		return;
	}

	Console::changeColor(type);
	std::cout << content;
}

void Console::print(const Console::Msg& msg)
{
	Console::print(msg.m_content, msg.m_type);
}

void Console::print(const Console::Msg msgList[], int len)
{
	checkSetup();
	if (msgList == nullptr || len <= 0 || Console::msgIsEmpty(msgList[0])) {
		logPtr->add(Console::ROLogEntry::multiple_print_the_message_list_is_empty);
		return;
	}

	for (int pos = 0; pos < len && !Console::msgIsEmpty(msgList[pos]); pos++) {
		Console::print(msgList[pos]);
	}
}

void Console::get(Msg& getMsg, unsigned maxLen)
{
	checkSetup();
	if (getMsg.m_content == nullptr || maxLen == 0) {
		logPtr->add(Console::ROLogEntry::get_buffer_is_null);
		return;
	}

	if (maxLen == 1) {
		getMsg.m_content[0] = '\0';
		return;
	}

	std::cin.getline(getMsg.m_content, maxLen);
	if (std::cin.fail() && !std::cin.eof()) {
		std::cin.clear();
		std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
		logPtr->add(Console::ROLogEntry::get_input_too_long);
	}
}

void Console::get(Msg msgList[], int len, unsigned maxLen)
{
	checkSetup();
	if (msgList == nullptr || len <= 0) {
		logPtr->add(Console::ROLogEntry::multiple_get_get_no_message);
		return;
	}

	if (static_cast<unsigned>(len) > Console::msgListMaxCount) {
		logPtr->add(Console::ROLogEntry::multiple_get_too_much_input);
		return;
	}

	for (int pos = 0; pos < len; pos++) {
		Console::get(msgList[pos], maxLen);
	}
}

void Console::ask(Console::Msg msg, Console::Msg& answer, unsigned maxLen)
{
	checkSetup();
	logPtr->add(Console::ROLogEntry::single_ask_begin);
	Console::print(msg);
	Console::get(answer, maxLen);
	logPtr->add(Console::ROLogEntry::single_ask_end);
}

void Console::ask(Console::Msg msg, Console::Msg msgList[], int len, unsigned maxLen)
{
	checkSetup();
	logPtr->add(Console::ROLogEntry::multi_ask_begin);
	Console::print(msg);
	Console::get(msgList, len, maxLen);
	logPtr->add(Console::ROLogEntry::multi_ask_end);
}

void Console::exportErr()
{
	checkSetup();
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

		Console::print(logType2MsgType(tempEntry));
		std::cout << '\n';
	}
	std::cout << Console::ansi::RESET;
}
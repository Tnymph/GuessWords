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

	// 将控制台调整为彩色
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

void Console::print(const Console::Msg msgList[])
{
	checkSetup();
	if (msgList == nullptr || Console::msgIsEmpty(msgList[0])) {
		logPtr->add(Console::ROLogEntry::multiple_print_the_message_list_is_empty);
		return;
	}

	for (int pos = 0; !Console::msgIsEmpty(msgList[pos]); pos++) {
		Console::print(msgList[pos]);
	}
}

void Console::print(const Console::Msg msgList[], unsigned len)
{
	checkSetup();
	if (msgList == nullptr || len == 0 || Console::msgIsEmpty(msgList[0])) {
		logPtr->add(Console::ROLogEntry::multiple_print_the_message_list_is_empty);
		return;
	}

	for (int pos = 0; pos < len; pos++) {
		Console::print(msgList[pos]);
	}
}

void print(const char* msgList[], unsigned len)
{
	checkSetup();
	if (msgList == nullptr || msgList[0] == nullptr || len == 0 || msgList[0][0] == '0') {
		logPtr->add(Console::ROLogEntry::multiple_print_the_message_list_is_empty);
		return;
	}

	for (int pos = 0; pos < len; pos++) {
		Console::print(msgList[pos]);
	}
}

void Console::get(char* getMsg, unsigned maxLen)
{
	checkSetup();
	if (getMsg == nullptr || maxLen == 0) {
		logPtr->add(Console::ROLogEntry::get_buffer_is_null);
		return;
	}

	if (maxLen == 1) {
		getMsg[0] = '\0';
		return;
	}

	std::cin.getline(getMsg, maxLen);
	if (std::cin.fail() && !std::cin.eof()) {
		std::cin.clear();
		std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
		logPtr->add(Console::ROLogEntry::get_input_too_long);
	}
}

void Console::get(char* answers[], unsigned len, char stopSign, unsigned maxLen)
{
	// 缓冲区，每次输入时刷新
	static char buf[defaultInputSize];

	checkSetup();
	if (answers == nullptr || len == 0) {
		logPtr->add(Console::ROLogEntry::multiple_get_get_no_message);
		return;
	}

	if (len > Console::msgListMaxCount) {
		logPtr->add(Console::ROLogEntry::multiple_get_too_much_input);
		return;
	}

	for (int pos = 0; pos < len; pos++) {
		Console::get(buf, maxLen);
		if (buf[0] == stopSign)
			break;

		std::strcpy(answers[pos], buf);
		for (int i = 0;i < maxLen;i++)
			buf[i] = '\0';
	}
}

void Console::ask(Console::Msg question, char* answer, unsigned maxLen)
{
	checkSetup();
	logPtr->add(Console::ROLogEntry::single_ask_begin);
	Console::print(question);
	Console::get(answer, maxLen);
	logPtr->add(Console::ROLogEntry::single_ask_end);
}

void Console::ask(Console::Msg question, char* answers[], unsigned len, char stopSign, unsigned maxLen)
{
	checkSetup();
	logPtr->add(Console::ROLogEntry::multi_ask_begin);
	Console::print(question);
	Console::get(answers, len, stopSign, maxLen);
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

		std::cout << '\n';
		Console::print(logType2MsgType(tempEntry));
	}
	std::cout << std::endl << Console::ansi::RESET;
}
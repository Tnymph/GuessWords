#include "Console.h"

void Console::setup(unsigned codePageIdentifier)
{
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
}

void Console::changeColor(Console::Type type)
{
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
		Log::add(Log::changeColor_undefined_message_type);
	}
}

bool Console::msgIsEmpty(const Console::Msg& msg)
{
	if (msg.content[0] == '\0')
		return true;
	return false;
}

void Console::print(const Console::Msg& msg)
{
	if (msgIsEmpty(msg))
		goto MSG_IS_EMPTY;

	if (msg.content[Console::msgSize - 1] != '\0')
		goto MSG_IS_TOO_LARGE;

	Console::changeColor(msg.type);
	for (int pos = 0;pos < Console::msgSize;pos++) {
		char current = msg.content[pos];
		if (current == '\0')
			break;

		std::cout << current;
	}
	return;

MSG_IS_EMPTY:
	Log::add(Log::single_print_the_message_is_empty);
	return;

MSG_IS_TOO_LARGE:
	Log::add(Log::single_print_the_message_is_too_large);
	return;
}

void Console::Print(Console::Msg msgList[]) {
	Console::Msg msg = msgList[0];
	if (Console::msgIsEmpty(msg))
		goto MSG_LIST_IS_EMPTY;

	while (!Console::msgIsEmpty(msg)) {
		print(msg);
	}
	return;
		
MSG_LIST_IS_EMPTY:
	Log::add(Log::multiple_print_the_message_list_is_empty);
	return;
}

void Console::get(Msg& getMsg)
{
	std::cin.getline(getMsg.content, sizeof(getMsg.content));
}

void Console::get(Msg msgList[], int len)
{
	if (len <= 0)
		goto GET_NO_MESSAGE;

	if (len >= Console::msgListMaxCount)
		goto INPUT_COUNT_OUT_OF_RANGE;

	for (int pos = 0;pos <= len;pos++) {
		std::cin.getline(msgList[pos].content, sizeof(msgList[pos].content));
	}

GET_NO_MESSAGE:
	Log::add(Log::multiple_get_get_no_message);
	return;

INPUT_COUNT_OUT_OF_RANGE:
	Log::add(Log::multiple_get_too_much_input);
	return;
}

void Console::ask(Console::Msg msg, Console::Msg& answer)
{
	Log::add(Log::single_ask_begin);
	Console::print(msg);
	Console::get(answer);
	Log::add(Log::single_ask_end);
}

void Console::ask(Console::Msg msg, Console::Msg msgList[], int len)
{
	Log::add(Log::multi_ask_begin);
	Console::print(msg);
	Console::get(msgList, len);
	Log::add(Log::multi_ask_end);
}

void Console::exportErr()
{
	for (int i = 0;i <= Log::logPos;i++) {
		Console::print(Log::content[i].content)
	}
}
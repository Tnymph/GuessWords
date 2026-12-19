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
		Console::log.add(Console::ROLogEntry::changeColor_undefined_message_type);
	}
}

bool Console::msgIsEmpty(const Console::Msg& msg)
{
	if (msg.m_content == nullptr)
		return true;
	if (msg.m_content[0] == '\0')
		return true;
	return false;
}

void Console::print(const Console::Msg& msg)
{
	if (msgIsEmpty(msg))
		goto MSG_IS_EMPTY;

	if (msg.m_content[Console::msgSize - 1] != '\0')
		goto MSG_IS_TOO_LARGE;

	Console::changeColor(msg.m_type);
	for (int pos = 0;pos < Console::msgSize;pos++) {
		char current = msg.m_content[pos];
		if (current == '\0')
			break;

		std::cout << current;
	}
	return;

MSG_IS_EMPTY:
	Console::log.add(Console::ROLogEntry::single_print_the_message_is_empty);
	return;

MSG_IS_TOO_LARGE:
	Console::log.add(Console::ROLogEntry::single_print_the_message_is_too_large);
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
	Console::log.add(Console::ROLogEntry::multiple_print_the_message_list_is_empty);
	return;
}

void Console::get(Msg& getMsg)
{
	std::cin.getline(getMsg.m_content, sizeof(getMsg.m_content));
}

void Console::get(Msg msgList[], int len)
{
	if (len <= 0)
		goto GET_NO_MESSAGE;

	if (len >= Console::msgListMaxCount)
		goto INPUT_COUNT_OUT_OF_RANGE;

	for (int pos = 0;pos <= len;pos++) {
		std::cin.getline(msgList[pos].m_content, sizeof(msgList[pos].m_content));
	}

GET_NO_MESSAGE:
	Console::log.add(Console::ROLogEntry::multiple_get_get_no_message);
	return;

INPUT_COUNT_OUT_OF_RANGE:
	Console::log.add(Console::ROLogEntry::multiple_get_too_much_input);
	return;
}

void Console::ask(Console::Msg msg, Console::Msg& answer)
{
	Console::log.add(Console::ROLogEntry::single_ask_begin);
	Console::print(msg);
	Console::get(answer);
	Console::log.add(Console::ROLogEntry::single_ask_end);
}

void Console::ask(Console::Msg msg, Console::Msg msgList[], int len)
{
	Console::log.add(Console::ROLogEntry::multi_ask_begin);
	Console::print(msg);
	Console::get(msgList, len);
	Console::log.add(Console::ROLogEntry::multi_ask_end);
}

void Console::exportErr()
{
	auto logType2MsgType = [](const Log::Entry logEntry) -> Console::Msg {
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
			type = Normal;
			break;
		default:
			type = Normal;
		}
		return {
			type,
			logEntry.m_content
		};
		};
	for (int i = 0;i < log.getEntryCapacity();i++) {
		Log::Entry tempEntry = Console::log.release();
		Console::print(logType2MsgType(Console::log.release()));
	}
}
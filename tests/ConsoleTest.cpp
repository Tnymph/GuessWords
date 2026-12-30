#include "TestEntrances.h"
#include "Console.h"

static void test_console_print()
{
	char content[] = "abc";
	char cr[] = "a\n";
	Console::Msg msg = {
		Console::Attention,
		content
	};
	char* contents[] = { content,content,nullptr };
	Console::Msg msgList[] = { msg,msg,{ Console::Type::Success,cr } ,{} };
	Console::print(msg);
	Console::exportLog();

	Console::print("回车->\n",Console::Warning);
	Console::exportLog();

	Console::print("\0", Console::Warning);
	Console::exportLog();

	Console::print(msgList);
	Console::exportLog();

	Console::print(contents, Console::Normal);
	Console::exportLog();
}

static void test_console_ask()
{
	char content[] = { "please input something\n" };
	Console::Msg question = {
		Console::Success,
		content
	};
	char answer[Console::defaultInputSize]{};
	Console::ask(question, answer);
	Console::exportLog();

	Console::print(answer);
	Console::exportLog();

	Console::ask(question, answer, 2);
	Console::exportLog();

	Console::print(answer);
	Console::exportLog();
}

void test_console(Log* log)
{
	Console::init(log);
	test_console_print();
	test_console_ask();
}
#include "AllTestEntrances.h"
#include "Console.h"

static void test_console_print()
{
	char content[] = "abc";
	char cr[] = "a\n";
	Console::Msg msg = {
		Console::Attention,
		content
	};
	Console::Msg msgList[] = { msg,msg,{ Console::Type::Success,cr } ,{} };
	Console::print(msg);
	Console::print(msgList);
	Console::print("normal output\n", Console::Normal);
}

static void test_console_ask()
{
	char content[] = { "please input something" };
	Console::Msg question = {
		Console::Success,
		content
	};
	char answer[Console::defaultInputSize];
	char answers[Console::defaultInputSize][2]{};
	Console::ask(question, answer);
	Console::print(answer);
	Console::ask(question, answer, 2);
	Console::print(answer);
	Console::ask(question, answers, 2);
	Console::print(answers, 2);
}

void test_console(Log* log)
{
	Console::setup(log);
	test_console_print();
	test_console_ask();
}
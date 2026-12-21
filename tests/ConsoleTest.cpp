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
		Console::Normal,
		content
	};
	Console::Msg answer;
	Console::Msg answers[2]{};
	Console::ask(question, answer);
	print(answer);
	Console::ask(question, answer, 2);
	print(answer);
	Console::ask(question, answers, 2);
	print(answers);
}

void test_console(Log* log)
{
	Console::setup(log);
	test_console_print();
	test_console_ask();
}
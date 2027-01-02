#include "Log.h"
#include "Console.h"
#ifdef _DEBUG
#include "TestEntrances.h"
#endif
#include "game/Game.h"


#ifdef _DEBUG
// 测试模式
static bool test_mod = false;
#endif

// 主日志指针
static Log* mainLog = nullptr;

static void cleanup();

// 程序初始化：创建 mainLog 并将指针注册到 Console
static void init(
	bool enableLog = false,
	unsigned logCapacity = 200,
	unsigned entryCapacity = 50,
	unsigned codePageIdentifier = Console::defaultCodePage
)
{
	if (mainLog != nullptr)
		cleanup();

	mainLog = new Log(logCapacity, entryCapacity);
	if (enableLog)
		mainLog->on();

	Console::init(mainLog, codePageIdentifier);
}

// 程序结束清理：清理控制台状态并释放 mainLog
static void cleanup()
{
	Console::cleanup();
	delete mainLog;
	mainLog = nullptr;
}

#ifdef _DEBUG
// 用于判断字符串是否匹配
// 用于主函数里命令行参数的匹配
static bool match(const char* a, const char* b)
{
	if (a == nullptr || b == nullptr)
		return false;

	// 当遇到\0或二者不相同时停下
	while (*a != '\0' && (*a == *b)) {
		a++;
		b++;
	}
	return *a == *b;
}

int main(int argc, char* argv[]) {
	init(true, 200, 200);

	// 不传参默认正常启动
	if (argc == 1) {
		Game game;
		game.init(mainLog);
		game.run();
	}
	else {
		// 传参则逐个参数匹配、执行
		for (int i = 1;i < argc;i++) {
			if (match(argv[i],"--test"))
				test_mod = true;
			if (test_mod && match(argv[i], "log")) 
				test_log(mainLog);
			if (test_mod && match(argv[i], "console")) 
				test_console(mainLog);
			if (test_mod && match(argv[i], "wordlib"))
				Word::test_word();
			if (test_mod && match(argv[i], "wordround"))
				WordRoundTest::test_word_round();
			if (test_mod && match(argv[i], "saveload"))
				test_saveload(mainLog);
		}
	}

	// 控制台导出所有错误
	if (test_mod)
		Console::exportLog();
	cleanup();
	return 0;
}
#else
int main() {
	init(true, 200, 200);
	Game game;
	game.init(mainLog);
	game.run();
	cleanup();
	return 0;
}
#endif
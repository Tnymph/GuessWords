#include "Log.h"
#include "Console.h"
#include "AllTestEntrances.h"
#include "Game.h"


// 测试模式
static bool test_mod = false;

// 主日志指针
static Log* mainLog = nullptr;

static void clearup();

// 程序初始化：创建 mainLog 并将指针注册到 Console
static void setup(
	bool enableLog = false,
	unsigned logCapacity = 200,
	unsigned entryCapacity = 50,
	unsigned codePageIdentifier = CP_UTF8
)
{
	if (mainLog != nullptr)
		clearup();

	mainLog = new Log(logCapacity, entryCapacity);
	if (enableLog)
		mainLog->on();

	Console::setup(mainLog, codePageIdentifier);
}

// 程序结束清理：清理控制台状态并释放 mainLog
static void clearup()
{
	Console::clearup();
	delete mainLog;
	mainLog = nullptr;
}

// 用于判断字符串是否匹配
// 用于主函数里命令行参数的匹配
static bool match(const char* a, const char* b)
{
	if (a == nullptr || b == nullptr)
		return false;

	// 当遇到\0或二者不相同时停下
	while (*a != '\0' && (*a == *b)) {
		++a;
		++b;
	}
	return *a == *b;
}

int main(int argc, char* argv[]) {
	setup(true);

	// 不传参默认正常启动
	if (argc == 1) {
		game();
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
		}
	}

	// 控制台导出所有错误
	if (test_mod)
		Console::exportErr();
	clearup();
	return 0;
}
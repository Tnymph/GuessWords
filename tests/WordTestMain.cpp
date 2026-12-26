#include "WordTest.h"

// ============================================================
//  词库模块自检的独立启动入口
//
//  为什么单独一个 main：
//    主工程 / 队友的 main.cpp 将来也会有自己的 main，若把本文件加进主工程
//    会出现“main 重复定义”。所以本文件只在单独编译测试时使用
//    （run_word_tests.bat 会自动带上它），不要加进主工程的源文件列表。
//
//  队友若要接入总测试：把 WordTest.h + WordTest.cpp 加入工程，
//    在 tests/AllTestEntrances.h 里声明 test_word()，
//    并在 src/main.cpp 的 "--test wordlib" 分支调用 Word::test_word()。
// ============================================================

int main()
{
	int failed = Word::runTests();
	return failed == 0 ? 0 : 1;   // 退出码：0 全部通过，1 有失败
}

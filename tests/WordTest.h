#pragma once

// ============================================================
//  词库模块自检（WordTest）
//  作用：检查 wordlib.h 中 loadWord / containsWord 的行为是否符合约定。
//
//  用法：
//    - 并入总测试入口：test_word() 的声明放在 tests/TestEntrances.h，
//      src/main.cpp 在 --test wordlib 时调用 Word::test_word()（全部通过返回 true）；
//      需要失败数量或逐条输出时调用 Word::runTests()。
//    - 失败明细与逐条输出：直接调用 Word::runTests()，它返回失败用例数。
//      主工程不设独立 main 文件，统一通过 --test wordlib 运行。
//
//  约定：只依赖 wordlib.h，不依赖 Log / Console，不修改被测试的三个文件；
//        用例产生的临时词库文件用完即删；输出全部为 ASCII，不受控制台代码页影响。
// ============================================================

namespace Word {

	// 运行全部自检用例，打印逐条结果与汇总。
	// 返回值：失败的用例数（0 表示全部通过）。
	int runTests();

	// 给总测试入口用的简单形式：全部通过返回 true。
	bool test_word();

}

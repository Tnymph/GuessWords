#include "WordTest.h"
#include "wordlib.h"

#include <fstream>
#include <cstdio>

namespace {

	int g_pass = 0;   // 通过的用例数
	int g_fail = 0;   // 失败的用例数

	/* ---------------- 小工具（不依赖 string 库） ---------------- */

	// 把 content 原样写入文件（二进制模式，保证 \r\n 不被改写）
	bool writeFile(const char* path, const char* content)
	{
		std::ofstream ofile(path, std::ios::binary | std::ios::trunc);
		if (!ofile) return false;
		for (unsigned i = 0; content[i] != '\0'; ++i)
			ofile.put(content[i]);
		return ofile.good();
	}

	// 逐字符比较两个 C 风格字符串是否完全相同
	bool same(const char* a, const char* b)
	{
		unsigned i = 0;
		while (a[i] != '\0' && b[i] != '\0') {
			if (a[i] != b[i]) return false;
			++i;
		}
		return a[i] == b[i];
	}

	// 解析 loadWord 返回值：返回有效词数；ret < 0 时置 hasError，词数解码为 -ret - 1
	unsigned loadedCount(int ret, bool& hasError)
	{
		if (ret < 0) {
			hasError = true;
			return static_cast<unsigned>(-ret - 1);
		}
		hasError = false;
		return static_cast<unsigned>(ret);
	}

	// 校验 words[0..n-1] 与期望列表完全一致（个数、顺序、内容）
	bool wordsMatch(char words[][Word::maxWordLen + 1], unsigned n,
		const char* const* expected, unsigned expectCount)
	{
		if (n != expectCount) return false;
		for (unsigned i = 0; i < n; ++i) {
			if (!same(words[i], expected[i])) return false;
		}
		return true;
	}

	// 构造由 fill 重复 len 次、以 '\0' 结尾的字符串（len 不超过缓冲区大小 - 1）
	void repeatChar(char* buf, char fill, unsigned len)
	{
		for (unsigned i = 0; i < len; ++i) buf[i] = fill;
		buf[len] = '\0';
	}

	// 记录并打印一条用例结果（输出全部为 ASCII，避免控制台代码页不一致）
	void check(const char* name, bool ok, const char* detail = nullptr)
	{
		if (ok) {
			++g_pass;
			std::printf("[PASS] %s\n", name);
		}
		else {
			++g_fail;
			std::printf("[FAIL] %s\n", name);
			if (detail != nullptr) std::printf("       %s\n", detail);
		}
	}

	/* ---------------- 用例 ---------------- */

	// 用例1：正常词库 —— 首尾空白、空行、大小写重复、顺序
	void case_basic()
	{
		const char* path = "_wordtest_basic.txt";
		writeFile(path,
			"  Apple  \r\n"
			"banana\r\n"
			"\r\n"
			"\r\n"
			"apple\r\n"
			"   banana  \r\n"
			"cherry\r\n");

		static char words[Word::maxWords][Word::maxWordLen + 1];
		bool err = false;
		int r = Word::loadWord(words, Word::maxWords, path);
		unsigned n = loadedCount(r, err);

		const char* expect[] = { "apple", "banana", "cherry" };
		bool ok = !err && n == 3 && wordsMatch(words, n, expect, 3);

		char detail[256] = "";
		if (!ok) {
			std::snprintf(detail, sizeof(detail),
				"expected ok n=3 [apple,banana,cherry], got ret=%d n=%u [%s] [%s] [%s]",
				r, n, n > 0 ? words[0] : "", n > 1 ? words[1] : "", n > 2 ? words[2] : "");
		}
		check("case 01 basic load: trim / skip blank lines / case-insensitive dedupe / lowercase / first-seen order",
			ok, ok ? nullptr : detail);
		std::remove(path);
	}

	// 用例2、3：容量限制与越界检查
	void case_capacity()
	{
		const char* path = "_wordtest_cap.txt";
		writeFile(path, "one\r\ntwo\r\nthree\r\nfour\r\n");

		static char words[Word::maxWords][Word::maxWordLen + 1];
		// 哨兵：在 words[2] 预置一个值，capacity=2 时这里不应被写入
		const char* sentinel = "SENTINEL";
		unsigned k = 0;
		for (; sentinel[k] != '\0'; ++k) words[2][k] = sentinel[k];
		words[2][k] = '\0';

		bool err = false;
		int r = Word::loadWord(words, 2, path);
		unsigned n = loadedCount(r, err);
		bool okCap = !err && n == 2 && same(words[0], "one") && same(words[1], "two") && same(words[2], sentinel);
		check("case 02 capacity limit: capacity=2 reads 2 words and does not write words[2] (out-of-bounds guard)",
			okCap, "wrong count, or words[2] sentinel was modified (out-of-bounds write)");

		// capacity=0 时一个词也不读
		static char zero[Word::maxWords][Word::maxWordLen + 1];
		int z = Word::loadWord(zero, 0, path);
		check("case 03 capacity=0: reads nothing, returns 0", z == 0, "capacity=0 should return 0");
		std::remove(path);
	}

	// 用例4、5、6：异常输入
	void case_invalid()
	{
		static char words[Word::maxWords][Word::maxWordLen + 1];

		int r1 = Word::loadWord(words, Word::maxWords, "_wordtest_not_exist.txt");
		bool e1 = false;
		unsigned n1 = loadedCount(r1, e1);
		check("case 04 missing file: returns negative error code, 0 words loaded",
			r1 < 0 && e1 && n1 == 0,
			"missing file should return a negative value that decodes to 0 words");

		writeFile("_wordtest_empty.txt", "");
		int r2 = Word::loadWord(words, Word::maxWords, "_wordtest_empty.txt");
		check("case 05 empty file: returns 0 (success, 0 words)", r2 == 0, "empty file should return 0 without error");
		std::remove("_wordtest_empty.txt");

		writeFile("_wordtest_blank.txt", "   \r\n\t\t\r\n\r\n  \t  \r\n");
		int r3 = Word::loadWord(words, Word::maxWords, "_wordtest_blank.txt");
		check("case 06 whitespace-only file: everything skipped, returns 0", r3 == 0, "blank lines should all be skipped");
		std::remove("_wordtest_blank.txt");
	}

	// 用例7：混合空白 + 末行没有换行符
	void case_whitespace()
	{
		const char* path = "_wordtest_ws.txt";
		writeFile(path, "\t  mango \t \r\n   \r\npear");

		static char words[Word::maxWords][Word::maxWordLen + 1];
		bool err = false;
		int r = Word::loadWord(words, Word::maxWords, path);
		unsigned n = loadedCount(r, err);

		const char* expect[] = { "mango", "pear" };
		bool ok = !err && n == 2 && wordsMatch(words, n, expect, 2);

		char detail[200] = "";
		if (!ok) {
			std::snprintf(detail, sizeof(detail),
				"expected ok n=2 [mango,pear], got ret=%d n=%u [%s] [%s]",
				r, n, n > 0 ? words[0] : "", n > 1 ? words[1] : "");
		}
		check("case 07 tabs/spaces at both ends + last line without newline: reads mango / pear", ok, ok ? nullptr : detail);
		std::remove(path);
	}

	// 用例8~11：containsWord 的命中、未命中、查找范围、大小写约定
	void case_contains()
	{
		const char* path = "_wordtest_find.txt";
		writeFile(path, "Apple\r\nbanana\r\ncherry\r\n");

		static char words[Word::maxWords][Word::maxWordLen + 1];
		bool err = false;
		int r = Word::loadWord(words, Word::maxWords, path);
		unsigned n = loadedCount(r, err);
		if (err || n != 3) {
			check("case 08 containsWord group: prerequisite load failed, skipped", false,
				"localWords should load 3 words; check case 01 first");
			std::remove(path);
			return;
		}

		bool okHit = Word::containsWord(words, n, "apple")
			&& Word::containsWord(words, n, "banana")
			&& Word::containsWord(words, n, "cherry");
		check("case 08 containsWord hit: apple / banana / cherry all return true", okHit,
			"existing words were not found");

		bool okMiss = !Word::containsWord(words, n, "grape")
			&& !Word::containsWord(words, n, "app")
			&& !Word::containsWord(words, n, "apples")
			&& !Word::containsWord(words, n, "");
		check("case 09 containsWord miss: unknown word / prefix / longer word / empty string return false", okMiss,
			"a word that does not exist was reported as existing");

		bool okRange = !Word::containsWord(words, 2, "cherry");
		check("case 10 containsWord range: only words[0..count-1] is searched; count=2 cannot find cherry", okRange,
			"search range went beyond count");

		bool okCase = Word::containsWord(words, n, "apple") && !Word::containsWord(words, n, "APPLE");
		check("case 11 containsWord case rule: exact compare as passed (stored words are lowercase, caller lowercases input)",
			okCase, "case rule differs from current implementation; update this case if it is changed on purpose");
		std::remove(path);
	}

	// 用例12：超长行（150 字符）—— 跳过该行，返回负的错误码并保留已读词数
	void case_longline()
	{
		const char* path = "_wordtest_long.txt";
		char content[600];
		unsigned p = 0;
		for (unsigned i = 0; i < 150; ++i) content[p++] = 'a';   // 一行 150 个字符
		const char* tail = "\r\nbanana\r\n";
		for (unsigned i = 0; tail[i] != '\0'; ++i) content[p++] = tail[i];
		content[p] = '\0';
		writeFile(path, content);

		static char words[Word::maxWords][Word::maxWordLen + 1];
		bool err = false;
		int r = Word::loadWord(words, Word::maxWords, path);
		unsigned n = loadedCount(r, err);

		bool ok = err && r < 0 && n == 1 && same(words[0], "banana");
		check("case 12 over-long line (150 chars): skipped, negative error code keeps the 1 valid word (banana)",
			ok, "over-long line should be skipped and loadWord should return -(count+1) with banana loaded");
		std::remove(path);
	}

	// 用例13、14：恰好 maxWordLen 个字符的单词应合格（CRLF 与 LF 两种行尾）
	void case_max_length()
	{
		const char* path = "_wordtest_maxlen.txt";
		char content[600];
		char expectWord[Word::maxWordLen + 1];

		// 13：100 字符 + "\r\n"（Windows 行尾）
		unsigned p = 0;
		for (unsigned i = 0; i < Word::maxWordLen; ++i) content[p++] = 'b';
		const char* tail1 = "\r\npear\r\n";
		for (unsigned i = 0; tail1[i] != '\0'; ++i) content[p++] = tail1[i];
		content[p] = '\0';
		writeFile(path, content);

		static char words[Word::maxWords][Word::maxWordLen + 1];
		bool err = false;
		int r = Word::loadWord(words, Word::maxWords, path);
		unsigned n = loadedCount(r, err);
		repeatChar(expectWord, 'b', Word::maxWordLen);
		const char* expect1[] = { expectWord, "pear" };
		bool ok1 = !err && n == 2 && wordsMatch(words, n, expect1, 2);
		check("case 13 max-length word (100 chars) with CRLF: accepted, not treated as over-long",
			ok1, "a word of exactly maxWordLen chars must load successfully with \\r\\n line ending");

		// 14：100 字符 + "\n"（Unix 行尾）
		p = 0;
		for (unsigned i = 0; i < Word::maxWordLen; ++i) content[p++] = 'c';
		const char* tail2 = "\nfig\n";
		for (unsigned i = 0; tail2[i] != '\0'; ++i) content[p++] = tail2[i];
		content[p] = '\0';
		writeFile(path, content);

		r = Word::loadWord(words, Word::maxWords, path);
		n = loadedCount(r, err);
		repeatChar(expectWord, 'c', Word::maxWordLen);
		const char* expect2[] = { expectWord, "fig" };
		bool ok2 = !err && n == 2 && wordsMatch(words, n, expect2, 2);
		check("case 14 max-length word (100 chars) with LF: accepted, not treated as over-long",
			ok2, "a word of exactly maxWordLen chars must load successfully with \\n line ending");
		std::remove(path);
	}

	// 用例15：maxWordLen + 1 个字符的单词应判为超长并跳过
	void case_over_max_length()
	{
		const char* path = "_wordtest_overmax.txt";
		char content[600];
		unsigned p = 0;
		for (unsigned i = 0; i < Word::maxWordLen + 1; ++i) content[p++] = 'd';
		const char* tail = "\r\nbanana\r\n";
		for (unsigned i = 0; tail[i] != '\0'; ++i) content[p++] = tail[i];
		content[p] = '\0';
		writeFile(path, content);

		static char words[Word::maxWords][Word::maxWordLen + 1];
		bool err = false;
		int r = Word::loadWord(words, Word::maxWords, path);
		unsigned n = loadedCount(r, err);

		bool ok = err && r < 0 && n == 1 && same(words[0], "banana");
		check("case 15 word of 101 chars: treated as over-long, skipped, negative error keeps banana",
			ok, "a word longer than maxWordLen must be skipped and reported as error");
		std::remove(path);
	}

	// 用例16：空指针防护——不崩溃，loadWord 返回负值，containsWord 返回 false
	void case_null_pointers()
	{
		static char words[Word::maxWords][Word::maxWordLen + 1];
		int r1 = Word::loadWord(nullptr, Word::maxWords, "_wordtest_any.txt");
		int r2 = Word::loadWord(words, Word::maxWords, nullptr);
		bool c1 = Word::containsWord(nullptr, 1, "a");
		bool c2 = Word::containsWord(words, 1, nullptr);

		bool ok = r1 < 0 && r2 < 0 && !c1 && !c2;
		check("case 16 null pointers: loadWord returns negative error, containsWord returns false",
			ok, "null pointer arguments were not rejected safely");
	}

} // namespace

namespace Word {

	int runTests()
	{
		g_pass = 0;
		g_fail = 0;

		std::printf("============================================================\n");
		std::printf(" Word module self-test (wordlib.h : loadWord / containsWord)\n");
		std::printf("============================================================\n");

		// 先确认当前目录可写（用例要在当前目录临时建词库文件）
		if (!writeFile("_wordtest_probe.txt", "x")) {
			std::printf("[FAIL] current working directory is not writable; cannot create temporary word files.\n");
			std::printf("       run it inside the project folder.\n");
			return 1;
		}
		std::remove("_wordtest_probe.txt");

		case_basic();
		case_capacity();
		case_invalid();
		case_whitespace();
		case_contains();
		case_longline();
		case_max_length();
		case_over_max_length();
		case_null_pointers();

		std::printf("------------------------------------------------------------\n");
		std::printf(" result: %d passed, %d failed\n", g_pass, g_fail);
		if (g_fail == 0)
			std::printf(" conclusion: ALL PASSED\n");
		else
			std::printf(" conclusion: %d case(s) FAILED, see [FAIL] lines above\n", g_fail);
		std::printf("============================================================\n");
		return g_fail;
	}

	bool test_word()
	{
		return runTests() == 0;
	}

} // namespace Word

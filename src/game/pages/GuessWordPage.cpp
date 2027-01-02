#include "GamePages.h"
#include "Console.h"
#include "SaveLoad.h"
#include "wordlib.h"
#include "WordRound.h"
#include <iostream>
#include <string>
#include <vector>


namespace {
	// 词库地址
	constexpr const char* wordlibPath = "./assets/wordlib.txt";
	// 边框宽度
	constexpr unsigned borderWidth = 45;
	// 当前词数 左边的'-'数量
	constexpr unsigned leftDashCount = 10;
	// 最多输入行数
	constexpr unsigned maxInputCount = 6;

	// 尝试记录
	struct AttemptRecord {
		// 单词
		std::string m_word;
		// 是否猜中
		bool m_hit = false;
		// 匹配的字母
		std::vector<bool> m_matched;
	};

	static void showErrorAndWait(const std::string& msg) {
		using namespace Console::ansi;
		std::cout << CLEAR_ALL << CURSOR_HIDE;
		std::cout << '\n' << BOLD_RED << "        " << msg << RESET << '\n';
		std::cout << '\n' << GRAY << "        按任意键返回主菜单..." << RESET << '\n';
		std::cout.flush();
		(void)Keyboard::getAction();
		std::cout << RESET << CURSOR_SHOW << CLEAR_ALL << std::flush;
	}

	static std::string getBottomBorder(unsigned doneCount, unsigned totalCount, unsigned accuracy) {
		std::string doneStr = std::to_string(doneCount);
		std::string totalStr = std::to_string(totalCount);
		std::string accStr = std::to_string(accuracy) + "%";

		// "已完成:" 占 7 列（3 汉字 + ':'），"-----" 占 5 列，"准确率" 占 6 列（3 汉字）
		unsigned midCols = static_cast<unsigned>(7 + doneStr.size() + 1 + totalStr.size() + 5 + 6 + accStr.size());
		unsigned rightDashCount = 1;
		if (borderWidth > leftDashCount + midCols)
			rightDashCount = borderWidth - leftDashCount - midCols;

		std::string bar;
		bar.append(leftDashCount, '-');
		bar += "已完成:" + doneStr + "/" + totalStr + "-----准确率" + accStr;
		bar.append(rightDashCount, '-');
		return bar;
	}

	static const char* getEncourageMsg(unsigned encourageLevel, unsigned guessesUsed) {
		switch (encourageLevel) {
		case 2:
			if (guessesUsed == 1)
				return "Unbelievable！神的智慧！";
			return "Wow!! That's CRAZZZZYYYY！";
		case 1:
			return "好样的！";
		case 0:
		default:
			return "正确";
		}
	}
}

Game::PageState Game::GuessWordPage::run(Game& game)
{
	using namespace Console::ansi;

	// 读取词库
	char words[Word::maxWords][Word::maxWordLen + 1]{};
	int loadCount = Word::loadWord(words, Word::maxWords, wordlibPath);
	if (loadCount <= 0) {
		if (loadCount < 0) {
			int actualCount = -loadCount - 1;
			if (actualCount <= 0)
				showErrorAndWait("无法读取词库文件或词库为空：./assets/wordlib.txt");
			else
				showErrorAndWait("词库读取出错（有效词数：" + std::to_string(actualCount) + "）");
		}
		else {
			showErrorAndWait("词库为空：./assets/wordlib.txt");
		}
		return PageState::StartMenu;
	}

	// 初始化本轮出题器
	WordRound round(words, static_cast<unsigned>(loadCount), game.m_data.seed);
	WordRound::Settings settings;
	settings.minLength = game.m_data.minWordLength;
	settings.maxLength = game.m_data.maxWordLength;
	settings.hiddenRatio = game.m_data.hideProportion / 100.0;
	settings.maxGuesses = game.m_data.maxChance;

	WordRound::StartResult startRes = round.start(settings);
	if (startRes != WordRound::StartResult::Ok) {
		switch (startRes) {
		case WordRound::StartResult::InvalidLengthRange:
			showErrorAndWait("单词长度范围设置不合法，请前往游戏设置调整");
			break;
		case WordRound::StartResult::InvalidHiddenRatio:
			showErrorAndWait("遮蔽比例设置不合法（需在 1 - 100%），请前往游戏设置调整");
			break;
		case WordRound::StartResult::InvalidMaxGuesses:
			showErrorAndWait("最大尝试次数设置不合法（需大于 0），请前往游戏设置调整");
			break;
		case WordRound::StartResult::NoEligibleWord:
			showErrorAndWait("词库中没有符合当前长度范围的单词");
			break;
		default:
			showErrorAndWait("初始化猜词回合失败");
			break;
		}
		return PageState::StartMenu;
	}

	// 判断是新局还是读档续玩
	unsigned totalWords = static_cast<unsigned>(round.remainingWords());
	// 如果说当前 已猜词语数量 属于(0,词语总量) 就代表是旧存档，
	if (game.m_data.currentWordCount > 0 && game.m_data.currentWordCount < totalWords) {
		game.m_data.currentTotalWordCount = totalWords;
		// 因为 中途退出 就代表 当前词语一定没猜过
		game.m_data.currentWordAttemptCount = 0;
		// 这里只能一个个跳过，我不知道有没有更好的方法
		for (unsigned i = 0; i < game.m_data.currentWordCount; i++) {
			if (!round.skipWord())
				break;
		}
	}
	else {
		// 不是就初始化所有[当局]数据
		game.m_data.currentTotalWordCount = totalWords;
		game.m_data.currentWordCount = 0;
		game.m_data.currentGuessCount = 0;
		game.m_data.currentCorrectCount = 0;
		game.m_data.currentWordAttemptCount = 0;
		game.m_data.currentWordCombo = 0;
		game.m_data.currentAttemptCombo = 0;
	}

	// 这里就是长度为borderWidth的，全是'-'的字符串
	const std::string topBorder(borderWidth, '-');

	// 边框颜色，只是装饰，没有其他用途
	auto getBorderColor = [&]() -> const char* {
		// AP状态用亮黄色
		if (game.m_data.currentGuessCount == game.m_data.currentCorrectCount)
			return BOLD_YELLOW;
		// FC状态用亮蓝色
		if (game.m_data.currentWordCount == game.m_data.currentCorrectCount)
			return BOLD_BLUE;
		return WHITE;
	};

	// 渲染整个界面
	auto drawPage = [&](bool wordFinished,
		bool hitAnswer,
		const std::string& displayWord,
		const std::string& feedbackMsg,
		const char* feedbackColor,
		const std::vector<AttemptRecord>& attemptHistory,
		unsigned& inputRow) {

		// 边框的颜色
		const char* borderColor = getBorderColor();

		// 准确率，如果猜测尝试次数为0，那么准确率为0
		unsigned accuracy = 0;
		// 否则用正确数量 / 猜测总数，这里取整了
		if (game.m_data.currentGuessCount != 0)
			accuracy = game.m_data.currentCorrectCount * 100u / game.m_data.currentGuessCount;

		// 现在就可以获取下边框的全部数据了
		std::string bottomBorder = getBottomBorder(game.m_data.currentWordCount, game.m_data.currentTotalWordCount, accuracy);


		// 开始渲染（或者说打印）
		std::cout << CURSOR_HOME;

		// 上边框
		std::cout << borderColor << topBorder << RESET << CLEAR_LINE << '\n';

		// 第 2 行：当前遮蔽单词 / 本题答案 + 剩余次数
		if (!wordFinished) {
			std::cout << BOLD_WHITE << displayWord << ':' << RESET
				<< GRAY << "  (剩余 " << round.guessesLeft() << '/' << settings.maxGuesses << " 次)"
				<< RESET << CLEAR_LINE << '\n';
		}
		else {
			// 猜对就是绿，不然红色
			const char* ansColor = BOLD_RED;
			if (hitAnswer)
				ansColor = BOLD_GREEN;

			std::cout << ansColor << displayWord << ':' << RESET
				<< GRAY << "  (本词结束)"
				<< RESET << CLEAR_LINE << '\n';
		}

		// 第 3–8 行：历史尝试记录 + 当前输入行（紧贴题目单词下方）
		unsigned maxShownHistory = maxInputCount;
		// 至少留一行作为输入
		if (!wordFinished)
			maxShownHistory = maxInputCount - 1;
		// 历史输入条数
		unsigned historyCount = static_cast<unsigned>(attemptHistory.size());
		// 默认第0条开始
		unsigned startIdx = 0;
		// 这里是为了避免允许的尝试次数太多，超过输入栏上限，所以只显示最近的几条
		if (historyCount > maxShownHistory)
			startIdx = historyCount - maxShownHistory;

		// 打印
		unsigned currentRow = 0;
		for (unsigned i = startIdx; i < historyCount; i++) {
			const AttemptRecord& rec = attemptHistory[i];
			// 命中的只可能是历史最后一条
			if (rec.m_hit) 
				std::cout << BOLD_GREEN << rec.m_word;
			else {
				// 逐个字符比对，相同的白色，不同的用灰色
				for (unsigned j = 0; j < rec.m_word.size(); j++) {
					if (j < rec.m_matched.size() && rec.m_matched[j])
						std::cout << WHITE << rec.m_word[j];
					else
						std::cout << GRAY << rec.m_word[j];
				}
			}
			std::cout << RESET << CLEAR_LINE << '\n';
			currentRow++;
		}

		if (!wordFinished) {
			// 这里是用户输入的行，要加三，因为上边框+待猜词占两行
			inputRow = 3 + currentRow;
			std::cout << CLEAR_LINE << '\n';
			currentRow++;
		}
		else {
			//这里如果结束了就清零，算是回归初始状态
			inputRow = 0;
		}

		// 保持页面宽度
		while (currentRow < maxInputCount) {
			std::cout << CLEAR_LINE << '\n';
			currentRow++;
		}

		// 第 9 行：状态反馈（仅用于非法输入与本题结束结果）
		if (!feedbackMsg.empty())
			std::cout << feedbackColor << feedbackMsg << RESET << CLEAR_LINE << '\n';
		else
			std::cout << CLEAR_LINE << '\n';

		// 第 10 行：下边框（含进度与准确率）
		std::cout << borderColor << bottomBorder << RESET << CLEAR_LINE << '\n';

		// 第 11 行：操作提示
		if (!wordFinished)
			std::cout << GRAY << "输入 q 返回主菜单" << RESET << CLEAR_LINE << '\n';
		else
			std::cout << GRAY << "按任意键进入下一题（ESC 返回主菜单）" << RESET << CLEAR_LINE << '\n';
	};

	std::cout << CLEAR_ALL << CURSOR_HIDE;

	while (round.nextWord()) {
		GameData wordStartData = game.m_data;
		std::vector<AttemptRecord> attemptHistory;
		std::string feedbackMsg;
		const char* feedbackColor = WHITE;
		bool isWordFinished = false;
		bool isWordWon = false;

		while (!isWordFinished) {
			unsigned inputRow = 3;
			drawPage(false, false, round.display(), feedbackMsg, feedbackColor, attemptHistory, inputRow);

			// 将光标定位到输入行行首原位输入
			std::cout << "\x1b[" << inputRow << ";1H" << CURSOR_SHOW << std::flush;
			std::string rawInput;
			if (!std::getline(std::cin, rawInput)) {
				std::cin.clear();
				rawInput.clear();
			}
			std::cout << CURSOR_HIDE;
			if (rawInput.size() > 44)
				std::cout << CLEAR_ALL;

			// 去掉原始输入两侧的空格
			std::string input = rawInput;
			input.resize(Word::trim(input.data()));

			//q的话返回初始页面，当前这轮不算
			if (input == "q" || input == "Q") {
				game.m_data = wordStartData;
				round.endRound();
				game.m_data.save();
				std::cout << RESET << CURSOR_SHOW << CLEAR_ALL << std::flush;
				return PageState::StartMenu;
			}
			// 空回车直接结束本轮
			if (input.empty()) {
				std::string answer = round.forfeitWord();
				game.m_data.currentGuessCount++;
				game.m_data.currentWordCount++;
				game.m_data.currentWordCombo = 0;
				game.m_data.currentAttemptCombo = 0;
				game.m_data.currentWordAttemptCount = 0;
				game.m_data.save();

				feedbackMsg = "已跳过，正确答案是：" + answer;
				feedbackColor = BOLD_RED;
				isWordFinished = true;
				isWordWon = false;
				continue;
			}

			// 这里把
			WordRound::LetterHintResult hintRes = round.submitGuessWithLetterHints(rawInput.c_str());
			const WordRound::GuessResult& res = hintRes.guess;
			switch (res.outcome) {
			case WordRound::GuessOutcome::InvalidInput:
				feedbackMsg = "请输入纯英文字母单词";
				feedbackColor = BOLD_RED;
				break;
			case WordRound::GuessOutcome::Wrong:
				attemptHistory.push_back({ input, false, hintRes.matchedPositions });
				game.m_data.currentGuessCount++;
				game.m_data.currentWordAttemptCount = res.guessesUsed;
				game.m_data.currentAttemptCombo = 0;
				feedbackMsg.clear();
				break;
			case WordRound::GuessOutcome::Correct:
				attemptHistory.push_back({ input, true, hintRes.matchedPositions });
				game.m_data.currentGuessCount++;
				game.m_data.currentCorrectCount++;
				game.m_data.currentWordCount++;
				game.m_data.currentWordCombo++;
				game.m_data.currentAttemptCombo++;
				game.m_data.currentWordAttemptCount = 0;
				if (game.m_data.currentWordCombo > game.m_data.maxWordCombo)
					game.m_data.maxWordCombo = game.m_data.currentWordCombo;
				if (game.m_data.currentAttemptCombo > game.m_data.maxAttemptCombo)
					game.m_data.maxAttemptCombo = game.m_data.currentAttemptCombo;
				game.m_data.save();

				feedbackMsg = getEncourageMsg(game.m_data.encourageLevel, res.guessesUsed);
				feedbackColor = BOLD_GREEN;
				isWordFinished = true;
				isWordWon = true;
				break;
			case WordRound::GuessOutcome::Exhausted:
				attemptHistory.push_back({ input, false, hintRes.matchedPositions });
				game.m_data.currentGuessCount++;
				game.m_data.currentWordCount++;
				game.m_data.currentWordCombo = 0;
				game.m_data.currentAttemptCombo = 0;
				game.m_data.currentWordAttemptCount = 0;
				game.m_data.save();

				feedbackMsg = "次数用尽，正确答案是：" + res.answer;
				feedbackColor = BOLD_RED;
				isWordFinished = true;
				isWordWon = false;
				break;
			}
		}

		// 本题结束，展示完整答案与最终边框色并等待按键
		unsigned unusedRow = 0;
		drawPage(true, isWordWon, round.display(), feedbackMsg, feedbackColor, attemptHistory, unusedRow);
		std::cout.flush();

		Keyboard::Action act = Keyboard::getAction();
		if (act == Keyboard::Action::Esc) {
			round.endRound();
			game.m_data.save();
			std::cout << RESET << CURSOR_SHOW << CLEAR_ALL << std::flush;
			return PageState::StartMenu;
		}
	}

	game.m_data.save();
	std::cout << RESET << CURSOR_SHOW << CLEAR_ALL << std::flush;
	return PageState::GameResult;
}

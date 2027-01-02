#include "GamePages.h"
#include "Console.h"
#include <iostream>


namespace {
	constexpr const char* apTitle = R"(
    _    _     _       ____  _____ ____  _____ _____ ____ _____
   / \  | |   | |     |  _ \| ____|  _ \|  ___| ____/ ___|_   _|
  / _ \ | |   | |     | |_) |  _| | |_) | |_  |  _|| |     | |
 / ___ \| |___| |___  |  __/| |___|  _ <|  _| | |__| |___  | |
/_/   \_\_____|_____| |_|   |_____|_| \_\_|   |_____\____| |_|
-----------------------------------------------------------------
)";

	constexpr const char* fcTitle = R"(
     _____ _   _ _     _        ____ ___  __  __ ____   ___
    |  ___| | | | |   | |      / ___/ _ \|  \/  | __ ) / _ \
    | |_  | | | | |   | |     | |  | | | | |\/| |  _ \| | | |
    |  _| | |_| | |___| |___  | |__| |_| | |  | | |_) | |_| |
    |_|    \___/|_____|_____|  \____\___/|_|  |_|____/ \___/
-----------------------------------------------------------------
)";
}

Game::PageState Game::GameResultPage::run(Game& game)
{
	using namespace Console::ansi;

	// 取出本局统计数据，看着顺眼一点
	unsigned wordCount = game.m_data.currentWordCount;

	unsigned totalWordCount = game.m_data.currentTotalWordCount;
	if (totalWordCount == 0)
		totalWordCount = wordCount;

	unsigned correctCount = game.m_data.currentCorrectCount;
	unsigned guessCount = game.m_data.currentGuessCount;

	// 按尝试次数计算猜测正确率（百分比取整）
	unsigned accuracy = 0;
	if (guessCount != 0)
		accuracy = correctCount * 100u / guessCount;

	// AP和fc的判定
	bool ap = (wordCount > 0 && correctCount == wordCount && guessCount == correctCount);
	bool fc = (!ap && wordCount > 0 && correctCount == wordCount);

	// 归档到 [last]
	game.m_data.lastCorrectCount = correctCount;
	game.m_data.lastGuessWordCount = wordCount;
	game.m_data.lastGuessAttemptCount = guessCount;

	// 归档到 [history]
	if (ap) {
		game.m_data.allPerfect++;
		game.m_data.fullCombo++;
	}
	else if (fc) {
		game.m_data.fullCombo++;
	}

	if (correctCount > game.m_data.maxCorrectWordCount)
		game.m_data.maxCorrectWordCount = correctCount;
	if (accuracy > game.m_data.maxCorrectProportion)
		game.m_data.maxCorrectProportion = accuracy;
	if (game.m_data.currentWordCombo > game.m_data.maxWordCombo)
		game.m_data.maxWordCombo = game.m_data.currentWordCombo;
	if (game.m_data.currentAttemptCombo > game.m_data.maxAttemptCombo)
		game.m_data.maxAttemptCombo = game.m_data.currentAttemptCombo;

	game.m_data.totalCorrectCount += correctCount;
	game.m_data.totalGuessWordCount += wordCount;
	game.m_data.totalGuessAttemptCount += guessCount;

	// 清空本局进度并保存（防止玩家直接关窗口丢失结算记录）
	game.m_data.currentTotalWordCount = 0;
	game.m_data.currentWordCount = 0;
	game.m_data.currentGuessCount = 0;
	game.m_data.currentCorrectCount = 0;
	game.m_data.currentWordAttemptCount = 0;
	game.m_data.currentWordCombo = 0;
	game.m_data.currentAttemptCombo = 0;
	game.m_data.save();

	// 渲染结算界面
	std::cout << CLEAR_ALL << CURSOR_HIDE;
	if (ap) {
		std::cout << BOLD_YELLOW << apTitle << RESET << '\n';
	}
	else if (fc) {
		std::cout << BOLD_BLUE << fcTitle << RESET << '\n';
	}
	else {
		std::cout << "\n\n";
	}

	std::cout << WHITE
		<< "        猜对单词：" << correctCount << " / " << totalWordCount
		<< "    总尝试：" << guessCount
		<< "    猜测正确率：" << accuracy << "%"
		<< RESET << '\n';

	std::cout << '\n' << GRAY << "                    按回车键返回标题界面..." << RESET << '\n';
	std::cout.flush();

	// 等待按下回车
	while (Keyboard::getAction() != Keyboard::Action::Enter);

	std::cout << RESET << CURSOR_SHOW << CLEAR_ALL << std::flush;
	return PageState::StartMenu;
}

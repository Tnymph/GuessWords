#include "GamePages.h"
#include "SaveLoad.h"
#include "Console.h"
#include <iostream>
#include <iomanip>


Game::PageState Game::SaveDetailPage::run(Game& game) {
	// 同其他页面
	using namespace Console::ansi;
	std::cout << CLEAR_ALL << CURSOR_HIDE;

	for (const auto& data : SaveLoad::fieldMap) {
		// 判断是不是单词长度
		if (data.value == &GameData::minWordLength)
			continue;
		if (data.value == &GameData::maxWordLength){
			std::cout << std::left << std::setw(30) << "wordLength";
			std::cout << '[' << game.m_data.minWordLength << ',' << game.m_data.maxWordLength << ']';
			std::cout << '\n' << std::right;
			continue;
		}
		
		// 不是单词长度的情况
		if (data.value == nullptr)
			std::cout << BOLD_YELLOW << data.key << RESET;
		else {
			std::cout << std::left << std::setw(30) << data.key << std::right;
			std::cout << game.m_data.*(data.value);
		}
		std::cout << '\n';
	}
	std::cout << GRAY << "        按任意键返回..." << RESET << '\n';
	std::cout << CURSOR_HOME;
	std::cout.flush();

	// 任意键返回
	(void)Keyboard::getAction();
	std::cout << RESET << CURSOR_SHOW << CLEAR_ALL << std::flush;
	return PageState::SaveSelecting;
}
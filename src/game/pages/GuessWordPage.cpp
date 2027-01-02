#include "GamePages.h"
#include "Console.h"
#include <conio.h>
#include <iostream>


Game::PageState Game::GuessWordPage::run(Game&)
{
	std::cout << Console::ansi::CLEAR << "[猜词页面 - 开发中，按任意键前往结算页面...]\n" << std::flush;
	int key = _getch();
	if (key == 0 || key == 224)
		(void)_getch();
	std::cout << Console::ansi::CLEAR << std::flush;
	return PageState::GameResult;
}

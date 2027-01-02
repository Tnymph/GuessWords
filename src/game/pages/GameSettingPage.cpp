#include "GamePages.h"
#include "Console.h"
#include <conio.h>
#include <iostream>


Game::PageState Game::GameSettingPage::run(Game&)
{
	std::cout << Console::ansi::CLEAR << "[游戏设置页面 - 开发中，按任意键返回主菜单...]\n" << std::flush;
	int key = _getch();
	if (key == 0 || key == 224)
		(void)_getch();
	std::cout << Console::ansi::CLEAR << std::flush;
	return PageState::StartMenu;
}

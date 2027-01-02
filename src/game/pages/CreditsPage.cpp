#include "GamePages.h"
#include "Console.h"
#include <conio.h>
#include <iostream>


Game::PageState Game::CreditsPage::run(Game&)
{
	using namespace Console::ansi;

	std::cout << CLEAR << CURSOR_HIDE;
	std::cout << BOLD_CYAN << "\n        GuessWord - 鸣谢名单\n\n" << RESET;
	std::cout << WHITE;
	std::cout << "          李丞韵 - Tnymph        架构/日志/控制台/存档/界面\n";
	std::cout << "          漆思禹 - MrBeas66666   词库读取\n";
	std::cout << "          王煜锴 - EGoIstiMe02   随机出题与猜词逻辑\n";
	std::cout << RESET;
	std::cout << '\n' << GRAY << "        按任意键返回主菜单..." << RESET << '\n';
	std::cout.flush();

	// 任意键返回
	Keyboard::Action act = Keyboard::getAction();

	std::cout << RESET << CURSOR_SHOW << CLEAR << std::flush;
	return PageState::StartMenu;
}

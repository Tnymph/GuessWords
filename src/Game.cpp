#include "Game.h"
#include "Console.h"
#include "Log.h"

void game()
{
	// 默认进入初始界面
	State state = StartMenu;

	// 游戏主体
	while (state != Quit) {
		switch (state)
		{
		case StartMenu:

			break;

		case NewGame:

			break;

		case ContinueGame:

			break;

		case Settings:

			break;

		case Error:
		default:
			goto GAME_ERROR;
		}
	}
	return;

GAME_ERROR:
	Console::exportErr();
}
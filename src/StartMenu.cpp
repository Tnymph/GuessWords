#include "StartMenu.h"
#include "Console.h"
#include "Log.h"

int startMenu()
{
	// 游戏界面的状态
	enum State {
		Quit = 0,
		StartMenu = 1,
		NewGame = 2,
		ContinueGame = 3,
		Settings = 4,
		Error = -1
	};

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

		if (Log::abort)
			state = Error;
	}
	return 0;

GAME_ERROR:
	Console::exportErr();
	return -1;
}
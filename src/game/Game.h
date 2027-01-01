#pragma once

// 游戏界面的状态
enum State {
	Quit = 0,
	StartMenu = 1,
	NewGame = 2,
	ContinueGame = 3,
	Settings = 4,
	Error = -1
};

void game();
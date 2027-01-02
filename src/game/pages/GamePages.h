#pragma once
#include "game/Game.h"


// 开始菜单页面
class Game::StartMenuPage : public Game::Page {
public:
	// 主函数没有涉及到游戏数据的更改
	// 所以直接不写参数都行
	PageState run(Game& game) override;
};

// 鸣谢页面
class Game::CreditsPage : public Game::Page {
public:
	PageState run(Game& game) override;
};

// 存档选择页面
class Game::SaveSelectingPage : public Game::Page {
public:
	PageState run(Game& game) override;
};

// 游戏设置页面
class Game::GameSettingPage : public Game::Page {
public:
	PageState run(Game& game) override;

private:
	enum class OptionState {
		None = 0,
		// 对应 SaveLoad.h 里面的各项游戏数据
		Seed = 1,
		MaxChance = 2,
		HideProportion = 3,
		EncourageLevel = 4,
		// 返回主菜单
		Back = 5,

		Error = -1
	};

	OptionState m_optionState = OptionState::Seed;
};

// 猜词主界面
class Game::GuessWordPage : public Game::Page {
public:
	PageState run(Game& game) override;

private:
	enum class OptionState {
		None = 0,
		InputGuess = 1,
		SaveAndExit = 2,
		// 前往结算页
		GameOver = 3,

		Error = -1
	};

	OptionState m_optionState = OptionState::InputGuess;
};

// 结算界面
class Game::GameResultPage : public Game::Page {
public:
	PageState run(Game& game) override;

private:
	enum class OptionState {
		None = 0,
		PlayAgain = 1,

		// 前往主界面
		ReturnMenu = 2,
		Quit = 3,

		Error = -1
	};

	OptionState m_optionState = OptionState::PlayAgain;
};

// 存档细节页面
class Game::SaveDetailPage : public Game::Page {
public:
	PageState run(Game& game) override;
};
#pragma once
#include "SaveLoad.h"


class Log;

class Game {
public:
	// 初始化
	void init(Log* log = nullptr);

	// 运行游戏主体
	void run();

private:
	// 游戏日志
	Log* m_log = nullptr;
	// 游戏数据（配置、统计与当前对局状态）
	GameData m_data;

public:
	// 页面的状态
	enum class PageState {
		// 开始界面
		StartMenu = 0,

		// 开始界面内，不同选项通向的页面，新游戏和继续游戏都会导向主流程
		NewGame = 1,
		ContinueGame = 2,
		SaveSelecting = 3,
		GameSetting = 4,

		// 猜词界面
		GuessWord = 5,
		// 结算界面
		GameResult = 6,
		// 鸣谢界面
		Credits = 7,

		// 存档细节页面
		SaveDetail = 8,

		// 退出
		Quit = -1,

		// 出现错误时的特殊出口
		Error = -2
	};

	// 父类 页面
	class Page {
	public:
		// 运行当前页面
		virtual PageState run(Game& game) = 0;

		// 析构函数
		virtual ~Page() = default;
	};

	// 各页面子类（具体定义在 pages/GamePages.h 中）
	class StartMenuPage;

	class CreditsPage;
	class SaveSelectingPage;
	class GameSettingPage;
	class GuessWordPage;
	class SaveDetailPage;

	class GameResultPage;
};

namespace Keyboard {
	enum class Action { None, Up, Down, Left, Right, Enter, Esc };
	// 具体实现放在 Game.cpp 里面了
	Action getAction();
	void clear();
}
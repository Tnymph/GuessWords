#include "GamePages.h"
#include "Console.h"
#include <iostream>
#include <cstdlib>


namespace {
	// R"()"代表 原始字符串字面量 ，简单来说，所见即所得
	constexpr const char* title = R"(
    ____                     __        __                  _ 
   / ___|_   _  ___  ___ ___ \ \      / /  ___  _ __    __| |
  | |  _| | | |/ _ \/ __/ __| \ \ /\ / /  / _ \| '__|  / _` |
  | |_| | |_| |  __/\__ \__ \  \ V  V /  | (_) | |    | (_| |
   \____|\__,_|\___||___/___/   \_/\_/    \___/|_|     \__,_|
)";
}

Game::PageState Game::StartMenuPage::run(Game&)
{
	// 这里只是为了写着顺手，没有实际用途
	using namespace Console::ansi;

	// 每个选项结构体
	struct Option {
		// 屏幕上显示的字段
		const char* m_desc;
		// 按下后跳转的页面
		PageState m_targetPage;
	};

	// 选项表
	constexpr Option options[] = {
		{ "新的游戏"   ,PageState::NewGame },
		{ "继续游戏"   ,PageState::ContinueGame },
		{ "存档选择"   ,PageState::SaveSelecting },
		{ "游戏设置"   ,PageState::GameSetting },
		{ "鸣谢名单"   ,PageState::Credits },
		{ "退出游戏"   ,PageState::Quit },
	};
	// 获得表的大小（元素数量）
	constexpr unsigned optionCount = sizeof(options) / sizeof(options[0]);

	// 开始菜单下方的提示
	constexpr const char* tips[] = {
	"               试试 w、s、↑、↓、回车，还有ESC！",
	"           在游戏设置里可以自定义遮蔽比例和尝试次数",
	"                  All Perfect？一次全猜对！",
	R"(	       想要提建议？欢迎访问我们的仓库!
	     https://github.com/Tnymph/GuessWords)",
	"                      你也为单词疯狂吗？",
	"                猜词时直接回车可以跳过当前单词"
	};
	constexpr unsigned tipCount = sizeof(tips) / sizeof(tips[0]);



	// 目前聚焦的选项
	unsigned selected = 0;
	// 随机使用一条小贴士
	const char* randTip = tips[std::rand() % tipCount];

	// 进入菜单时清一次屏并隐藏光标，后续仅用 CURSOR_HOME 原地重绘避免闪屏
	std::cout << CLEAR_ALL << CURSOR_HIDE;

	while (true) {
		// 重绘这一帧，使用覆盖，可以避免 清屏+重写 带来的闪烁
		std::cout << CURSOR_HOME;
		std::cout << BOLD_CYAN << title << RESET << '\n';

		for (unsigned i = 0; i < optionCount; i++) {
			// 如果是被选中的行，高亮显示，并且在选项前用'>'提示
			if (i == selected)
				std::cout << BOLD_YELLOW << "                        > " << options[i].m_desc << RESET << CLEAR_LINE << '\n';
			// 不是的话就是白的
			else
				std::cout << WHITE << "                          " << options[i].m_desc << RESET << CLEAR_LINE << '\n';
		}

		// 显示灰字小贴士
		std::cout << '\n' << GRAY << randTip << RESET << CLEAR_LINE << '\n';
		std::cout.flush();

		// 获取键盘输入
		Keyboard::Action act = Keyboard::getAction();
		switch (act) {
		// 选项切换支持焦点回绕
		case Keyboard::Action::Up:
			selected = (selected + optionCount - 1) % optionCount;
			break;
		case Keyboard::Action::Down:
			selected = (selected + 1) % optionCount;
			break;
		// 回车，返回 目标页面的状态值，控制权递交回上层状态机
		case Keyboard::Action::Enter:
			std::cout << RESET << CURSOR_SHOW << CLEAR_ALL << std::flush;
			return options[selected].m_targetPage;
		// esc，原理同回车
		case Keyboard::Action::Esc:
			std::cout << RESET << CURSOR_SHOW << CLEAR_ALL << std::flush;
			return PageState::Quit;
		}
	}
}

#include "GamePages.h"
#include "Console.h"
#include <cstring>
#include <iostream>


Game::PageState Game::SaveSelectingPage::run(Game& game)
{
	using namespace Console::ansi;

	// 存档选项
	struct SaveOption {
		// 描述
		const char* const m_desc;
		// 具体存档路径
		const char* const m_path;
	};

	constexpr SaveOption saveOptions[] = {
		{ "save 1", "./assets/saves/save1.txt" },
		{ "save 2", "./assets/saves/save2.txt" },
		{ "save 3", "./assets/saves/save3.txt" },
	};
	constexpr unsigned saveCount = sizeof(saveOptions) / sizeof(saveOptions[0]);

	// 底部按钮
	struct BottomOption {
		// 描述
		const char* const m_desc;
		// 跳转的页面
		PageState m_targetPage;
	};

	constexpr BottomOption bottomOptions[] = {
		{ "返回",     PageState::StartMenu },
		{ "存档详情", PageState::SaveDetail },
	};
	constexpr unsigned bottomOptionCount = sizeof(bottomOptions) / sizeof(bottomOptions[0]);

	// 根据当前 game.m_data.savePath 确定哪个存档处于已选定状态
	int activeSave = -1;
	if (game.m_data.savePath != nullptr) {
		for (unsigned i = 0; i < saveCount; i++) {
			if (std::strcmp(game.m_data.savePath, saveOptions[i].m_path) == 0) {
				activeSave = static_cast<int>(i);
				break;
			}
		}
	}

	// 双区焦点状态
	enum class FocusArea { SaveList, BottomBar };
	FocusArea focusArea = FocusArea::SaveList;
	unsigned focusedSave = 0;
	if (activeSave >= 0)
		focusedSave = static_cast<unsigned>(activeSave);
	unsigned focusedButton = 0;

	std::cout << CLEAR_ALL << CURSOR_HIDE;

	while (true) {
		std::cout << CURSOR_HOME;
		std::cout << CLEAR_LINE << '\n';
		std::cout << CLEAR_LINE << '\n';
		std::cout << CLEAR_LINE << '\n';

		// 上半区
		for (unsigned i = 0; i < saveCount; i++) {
			bool focused = (focusArea == FocusArea::SaveList && i == focusedSave);
			bool active = (static_cast<int>(i) == activeSave);
			// 如果聚焦，亮黄色并有提示
			if (focused)
				std::cout << BOLD_YELLOW << "                        > ";
			else
				std::cout << WHITE << "                          ";
			// 如果活跃，用加粗白色（上面的 BOLD_YELLOW 会覆盖这里的 BOLD），否则用灰色
			if (active)
				std::cout << BOLD << saveOptions[i].m_desc << RESET;
			else
				std::cout << GRAY << saveOptions[i].m_desc << RESET;

			std::cout << CLEAR_LINE << '\n';
		}

		std::cout << CLEAR_LINE << '\n';
		std::cout << CLEAR_LINE << '\n';

		// 下半区
		std::cout << "                   ";
		for (unsigned i = 0; i < bottomOptionCount; i++) {
			bool isFocused = (focusArea == FocusArea::BottomBar && i == focusedButton);
			if (isFocused)
				std::cout << BOLD_YELLOW << "> " << bottomOptions[i].m_desc << RESET;
			else
				std::cout << WHITE << "  " << bottomOptions[i].m_desc << RESET;

			if (i + 1 < bottomOptionCount)
				std::cout << "    ";
		}
		std::cout << CLEAR_LINE << '\n';
		std::cout.flush();

		Keyboard::Action act = Keyboard::getAction();
		if (focusArea == FocusArea::SaveList) {
			switch (act) {
			case Keyboard::Action::Up:
				// 上移，到顶（save 1）停止，不允许两区环绕
				if (focusedSave > 0)
					--focusedSave;
				break;
			case Keyboard::Action::Down:
				// 下移，到底（save 3）继续向下则进入底部栏并落在“返回”键上
				if (focusedSave + 1 < saveCount) {
					focusedSave++;
				}
				else {
					focusArea = FocusArea::BottomBar;
					focusedButton = 0;
				}
				break;
			case Keyboard::Action::Enter:
				activeSave = static_cast<int>(focusedSave);
				game.m_data.savePath = saveOptions[focusedSave].m_path;
				// 如果对应地址没有存档，就用模板重置内存，保证游戏内数据一定刷新一次
				if (!game.m_data.load()) {
					game.m_data.savePath = SaveLoad::DefaultGamePattern;
					game.m_data.load();
					game.m_data.savePath = saveOptions[focusedSave].m_path;
				}
				focusArea = FocusArea::BottomBar;
				break;
			case Keyboard::Action::Esc:
				// 只退出存档列表，焦点回到先前记住的底部按钮
				focusArea = FocusArea::BottomBar;
				break;
			default:
				break;
			}
		}
		else {
			switch (act) {
			case Keyboard::Action::Left:
				// 在下面两个选项里，支持焦点环绕
				focusedButton = (focusedButton + bottomOptionCount - 1) % bottomOptionCount;
				break;
			case Keyboard::Action::Right:
				focusedButton = (focusedButton + 1) % bottomOptionCount;
				break;
			case Keyboard::Action::Up:
				// 上移至存档 3，因为不支持上下回绕，所以直接不做下键的情况
				focusArea = FocusArea::SaveList;
				focusedSave = saveCount - 1;
				break;
			case Keyboard::Action::Enter:
				std::cout << RESET << CURSOR_SHOW << CLEAR_ALL << std::flush;
				return bottomOptions[focusedButton].m_targetPage;
			case Keyboard::Action::Esc:
				std::cout << RESET << CURSOR_SHOW << CLEAR_ALL << std::flush;
				return PageState::StartMenu;
			default:
				break;
			}
		}
	}
}

#include "Game.h"
#include "pages/GamePages.h"
#include "Console.h"
#include "Log.h"
#include <conio.h>
#include <cstdlib>
#include <ctime>


void Game::init(Log* log)
{
	// 随机数种子，只能用于标题页面！
	std::srand(static_cast<unsigned>(std::time(nullptr)));
	// 分配日志
	m_log = log;
	m_data.logPtr = log;
	m_data.load();
}


// 对应 Game.h 里面的声明
// 清除缓冲区
void Keyboard::clear() {
	while (_kbhit())
		(void)_getch();
}
// 读取键盘输入
Keyboard::Action Keyboard::getAction() {
	int ch = _getch();
	// 这些都不是ascii字符，由两个字符组成，所以要读取两遍
	if (ch == 0 || ch == 224) {
		switch (_getch()) {
		case 72:
			clear();
			return Keyboard::Action::Up;
		case 80:
			clear();
			return Keyboard::Action::Down;
		case 75:
			clear();
			return Keyboard::Action::Left;
		case 77:
			clear();
			return Keyboard::Action::Right;
		default:
			clear();
			return Keyboard::Action::None;
		}
	}
	// 这些都是单字符输入，直接判断就行
	switch (ch) {
	case 'w': case 'W':
		clear();
		return Keyboard::Action::Up;
	case 's': case 'S':
		clear();
		return Keyboard::Action::Down;
	case 'a': case 'A':
		clear();
		return Keyboard::Action::Left;
	case 'd': case 'D':
		clear();
		return Keyboard::Action::Right;
	case 13:
		clear();
		return Keyboard::Action::Enter;
	case 27:
		clear();
		return Keyboard::Action::Esc;
	default:
		clear();
		return Keyboard::Action::None;
	}
}

void Game::run()
{
	// 默认进入开始界面
	PageState state = PageState::StartMenu;

	while (state != PageState::Quit) {
		switch (state){
		case PageState::StartMenu: {
			// 开始菜单
			StartMenuPage page;
			state = page.run(*this);
			break;
		}
		case PageState::NewGame: {
			// 初始化对局，重置当前对局字段，然后跳转到猜单词界面
			m_data.currentTotalWordCount = 0;
			m_data.currentWordCount = 0;
			m_data.currentGuessCount = 0;
			m_data.currentCorrectCount = 0;
			m_data.currentWordAttemptCount = 0;
			m_data.currentWordCombo = 0;
			m_data.currentAttemptCombo = 0;
			state = PageState::GuessWord;
			break;
		}
		case PageState::ContinueGame: {
			// 保留当前已加载的存档进度，由 GuessWordPage 按 currentWordCount 续玩
			state = PageState::GuessWord;
			break;
		}
		case PageState::SaveSelecting: {
			// 选择存档界面
			SaveSelectingPage page;
			state = page.run(*this);
			break;
		}
		case PageState::SaveDetail: {
			// 存档详情界面
			SaveDetailPage page;
			state = page.run(*this);
			break;
		}
		case PageState::GameSetting: {
			// 游戏参数设置界面
			GameSettingPage page;
			state = page.run(*this);
			break;
		}
		case PageState::GuessWord: {
			// 猜单词界面
			GuessWordPage page;
			state = page.run(*this);
			break;
		}
		case PageState::GameResult: {
			// 游戏结算界面
			GameResultPage page;
			state = page.run(*this);
			break;
		}
		case PageState::Credits: {
			// 鸣谢清单界面，最喜欢的一集
			CreditsPage page;
			state = page.run(*this);
			break;
		}
		case PageState::Error:
		default:
			// 导出错误日志
			// 说实话感觉没啥用，和main里面的重复了
			Console::exportLog();
			return;
		}
	}
}
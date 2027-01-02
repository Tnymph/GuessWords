#include "GamePages.h"
#include "SaveLoad.h"
#include "Console.h"
#include <iostream>
#include <string>


Game::PageState Game::GameSettingPage::run(Game& game)
{
	using namespace Console::ansi;

	// 设置项类型，和设置项一一对应（供 switch 分发）
	enum class SettingType {
		Seed,
		MaxChance,
		HideProportion,
		EncourageLevel,
		MinWordLength,
		MaxWordLength,
		SaveAndBack
	};

	// 设置选项
	struct SettingOption {
		// 设置项类型
		SettingType m_type;
		// 描述
		const char* const m_desc;
		// 对应 GameData 中的字段指针
		unsigned GameData::* const m_value;
	};

	// 标签手工补齐到 16 个显示列（汉字占 2 列，ASCII 占 1 列），避免 std::setw 受 UTF-8 字节数影响错位
	constexpr SettingOption settingOptions[] = {
		{ SettingType::Seed,           "随机数种子      ", &GameData::seed },
		{ SettingType::MaxChance,      "最大尝试次数    ", &GameData::maxChance },
		{ SettingType::HideProportion, "遮蔽比例(%)     ", &GameData::hideProportion },
		{ SettingType::EncourageLevel, "鼓励等级(0-2)   ", &GameData::encourageLevel },
		{ SettingType::MinWordLength,  "最小单词长度    ", &GameData::minWordLength },
		{ SettingType::MaxWordLength,  "最大单词长度    ", &GameData::maxWordLength },
		{ SettingType::SaveAndBack,    "保存并返回",       nullptr },
	};
	constexpr unsigned settingOptionCount = sizeof(settingOptions) / sizeof(settingOptions[0]);

	unsigned focusedOption = 0;
	std::string feedbackMsg;
	bool isFeedbackError = false;

	auto setFeedback = [&](const std::string& msg, bool isError) {
		feedbackMsg = msg;
		isFeedbackError = isError;
	};

	auto applyInput = [&](unsigned option, const std::string& input) {
		unsigned GameData::* valuePtr = settingOptions[option].m_value;
		if (valuePtr == nullptr)
			return;

		unsigned num = 0;
		if (!SaveLoad::stou(input.c_str(), num)) {
			setFeedback("输入无效：可能的数字为 0 - 4294967295 的非负整数", true);
			return;
		}

		switch (settingOptions[option].m_type) {
		case SettingType::MaxChance:
			if (num < 1 || num > 100) {
				setFeedback("最大尝试次数范围为 1 - 100", true);
				return;
			}
			break;
		case SettingType::HideProportion:
			if (num < 1 || num > 100) {
				setFeedback("遮蔽比例范围为 1 - 100", true);
				return;
			}
			break;
		case SettingType::EncourageLevel:
			if (num > 2) {
				setFeedback("鼓励等级范围为 0 - 2", true);
				return;
			}
			break;
		case SettingType::MinWordLength:
			if (num < 1 || num > 100) {
				setFeedback("单词长度范围为 1 - 100", true);
				return;
			}
			if (num > game.m_data.maxWordLength) {
				setFeedback("你再看一下你设置的最大长度是多少呢？", true);
				return;
			}
			break;
		case SettingType::MaxWordLength:
			if (num < 1 || num > 100) {
				setFeedback("单词长度范围为 1 - 100", true);
				return;
			}
			if (num < game.m_data.minWordLength) {
				setFeedback("你再看一下你设置的最小长度是多少呢？", true);
				return;
			}
			break;
		default:
			break;
		}

		game.m_data.*valuePtr = num;
		setFeedback("已更新", false);
	};

	std::cout << CLEAR_ALL << CURSOR_HIDE;

	while (true) {
		std::cout << CURSOR_HOME;
		std::cout << CLEAR_LINE << '\n';
		std::cout << BOLD_CYAN << "                         游戏设置" << RESET << CLEAR_LINE << '\n';
		std::cout << CLEAR_LINE << '\n';

		for (unsigned i = 0; i < settingOptionCount; i++) {
			if (settingOptions[i].m_value == nullptr)
				std::cout << CLEAR_LINE << '\n';

			bool isFocused = (i == focusedOption);
			if (isFocused)
				std::cout << BOLD_YELLOW << "                > " << settingOptions[i].m_desc;
			else
				std::cout << WHITE << "                  " << settingOptions[i].m_desc;

			if (settingOptions[i].m_value != nullptr)
				std::cout << game.m_data.*(settingOptions[i].m_value);

			std::cout << RESET << CLEAR_LINE << '\n';
		}

		std::cout << CLEAR_LINE << '\n';
		if (!feedbackMsg.empty()) {
			const char* color = BOLD_GREEN;
			if (isFeedbackError)
				color = BOLD_RED;
			std::cout << color << "                " << feedbackMsg << RESET << CLEAR_LINE << '\r';
		}
		else {
			std::cout << CLEAR_LINE << '\r';
		}
		std::cout.flush();

		Keyboard::Action act = Keyboard::getAction();
		switch (act) {
		case Keyboard::Action::Up:
			focusedOption = (focusedOption + settingOptionCount - 1) % settingOptionCount;
			feedbackMsg.clear();
			break;
		case Keyboard::Action::Down:
			focusedOption = (focusedOption + 1) % settingOptionCount;
			feedbackMsg.clear();
			break;
		case Keyboard::Action::Enter:
			if (settingOptions[focusedOption].m_value == nullptr) {
				game.m_data.save();
				std::cout << RESET << CURSOR_SHOW << CLEAR_ALL << std::flush;
				return PageState::StartMenu;
			}
			else {
				std::cout << BOLD_CYAN << "                请输入新数值 (直接回车取消): " << RESET << CURSOR_SHOW << std::flush;
				std::string input;
				if (!std::getline(std::cin, input)) {
					std::cin.clear();
					input.clear();
				}
				std::cout << CURSOR_HIDE << CLEAR_ALL;
				if (!input.empty())
					applyInput(focusedOption, input);
			}
			break;
		case Keyboard::Action::Esc:
			game.m_data.save();
			std::cout << RESET << CURSOR_SHOW << CLEAR_ALL << std::flush;
			return PageState::StartMenu;
		default:
			break;
		}
	}
}

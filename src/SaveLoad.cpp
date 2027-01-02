#include "SaveLoad.h"
#include "Log.h"
#include <fstream>
#include <string>
#include <climits>


namespace {
	// 保存存档
	Log::ROEntry save_open = {
		Log::Success,
		"save: open file"
	};
	Log::ROEntry save_success = {
		Log::Success,
		"save: finish"
	};
	Log::ROEntry save_default_address = {
		Log::Execution,
		"save: save at default address"
	};
	Log::ROEntry save_no_address = {
		Log::Warning,
		"save: get no address"
	};
	Log::ROEntry save_write_failed = {
		Log::Warning,
		"save: unable to write"
	};
	Log::ROEntry save_cant_open = {
		Log::Warning,
		"save: file can't open"
	};
	// 读取存档
	Log::ROEntry load_open = {
		Log::Success,
		"load: open file"
	};
	Log::ROEntry load_finish = {
		Log::Success,
		"load: finish"
	};
	Log::ROEntry load_cant_found_key = {
		Log::Attention,
		"load: can't find data"
	};
	Log::ROEntry load_unexpected_data = {
		Log::Warning,
		"load: get unexpected data"
	};
	Log::ROEntry load_no_address = {
		Log::Warning,
		"load: get no address"
	};
	Log::ROEntry load_cant_open = {
		Log::Warning,
		"load: file can't open"
	};
	Log::ROEntry load_istream_broken = {
		Log::Warning,
		"load: ifstream is broken"
	};
}

// 添加日志
static bool addLog(Log* logPtr, Log::ROEntry entry) {
	if (logPtr == nullptr)
		return false;

	return logPtr->add(entry);
}
static bool addLog(Log* logPtr, Log::Type type, const char* content) {
	if (logPtr == nullptr)
		return false;

	return logPtr->add(content, type);
}

// 字符串转化无符号整形
// 必须全部是数字
bool SaveLoad::stou(const char* str, unsigned& num) {
	if (str == nullptr)
		return false;

	std::string s(str);
	// 超过无符号的上限（十进制下十位数：4294967295），直接退出
	if (s.size() > 10)
		return false;

	// 找不是数字的位，找到就返回false
	size_t notNum = s.find_first_not_of("0123456789");
	if (notNum != std::string::npos || s == "")
		return false;

	// 避免数字过大
	unsigned long long rawNum = std::stoull(s);
	if (rawNum > UINT_MAX)
		return false;

	// 转换格式并输出
	num = static_cast<unsigned>(rawNum);
	return true;
}

bool GameData::save() const
{
	// 是否使用默认地址
	bool useDefaultPath = false;
	// 存档文件
	std::ofstream saveFile;

	// 没有给出地址，使用默认地址
	if (this->savePath == nullptr) {
		addLog(this->logPtr, save_no_address);
		useDefaultPath = true;
	}
	else {
		// 否则打开给定地址
		saveFile.open(this->savePath);
		// 打不开就关掉，清理错误标志，改用默认地址
		if (!saveFile.is_open()) {
			addLog(this->logPtr, save_cant_open);
			saveFile.close();
			saveFile.clear();
			useDefaultPath = true;
		}
	}

	// 若最后决定使用默认位置，打开，并判断是否可用
	if (useDefaultPath) {
		addLog(this->logPtr, save_default_address);
		saveFile.open(SaveLoad::defaultSavePath);
		// 默认还是打不开，只能返回false
		if (!saveFile.is_open()) {
			addLog(this->logPtr, save_cant_open);
			return false;
		}
	}
	addLog(this->logPtr, save_open);

	// 到这里，无论如何肯定打开/创造了一个存档文件，准备写入
	// 首行是提示
	bool firstLine = true;
	saveFile << ";Note: Text in [] does not affect game loading.\n";
	// 遍历字段映射表并写入
	for (const auto& data : SaveLoad::fieldMap) {
		if (data.value == nullptr) {
			// 从第二个[]开始，段落之间空一行
			if (!firstLine)
				saveFile << '\n';
			else
				firstLine = false;

			saveFile << data.key << '\n';
		}
		else
			saveFile << data.key << '=' << this->*data.value << '\n';

		// 校验是否成功，流损坏直接返回false
		if (saveFile.fail()) {
			std::string detail = std::string(save_write_failed.m_content) + ' ' + data.key;
			addLog(this->logPtr, save_write_failed.m_type, detail.c_str());
			return false;
		}
	}

	addLog(this->logPtr, save_success);
	return true;
}

bool GameData::load() {
	// 没有给出地址，停止读取
	if (this->savePath == nullptr) {
		addLog(this->logPtr, load_no_address);
		return false;
	}

	std::ifstream loadFile(this->savePath);
	// 打不开
	if (!loadFile.is_open()) {
		addLog(this->logPtr, load_cant_open);
		return false;
	}
	addLog(this->logPtr, load_open);

	// 按行读取
	std::string loadLine;
	unsigned lineNum = 0;
	while (std::getline(loadFile,loadLine)) {
		lineNum++;

		// 跳过空行、注释行
		if (!loadLine.empty() && loadLine.back() == '\r')
			loadLine.pop_back();
		if (loadLine.empty() || loadLine[0] == ';' || loadLine[0] == '[')
			continue;

		// 找第一个'='
		auto pos = loadLine.find_first_of('=');
		// 没找到就跳过
		if (pos == std::string::npos)
			continue;

		// 寻找匹配项
		unsigned* valuePtr = nullptr;
		std::string key = loadLine.substr(0, pos);
		for (auto& desc : SaveLoad::fieldMap) {
			// 跳过注释项
			if (desc.value == nullptr)
				continue;
			// 匹配则分配对应成员的地址
			if (std::string(desc.key) == key) {
				valuePtr = &(this->*desc.value);
				break;
			}
		}
		// 没找到就记录在日志里，然后找下一项
		if (valuePtr == nullptr) {
			addLog(this->logPtr, load_cant_found_key.m_type, (load_cant_found_key.m_content + (" called " + key)).c_str());
			continue;
		}

		// 等号后面的转成整形
		std::string numString = loadLine.substr(pos + 1);
		unsigned num = 0;
		if (!SaveLoad::stou(numString.c_str(), num)) {
			addLog(this->logPtr, load_unexpected_data.m_type, (load_unexpected_data.m_content + (" when loading " + key)).c_str());
			return false;
		}

		*valuePtr = num;
	}

	// 出现流损坏的情况
	if (loadFile.bad()) {
		addLog(this->logPtr, load_istream_broken.m_type, (load_istream_broken.m_content + (" when analyzing line " + std::to_string(lineNum))).c_str());
		return false;
	}

	addLog(this->logPtr, load_finish);
	return true;
}
#include "TestEntrances.h"
#include "SaveLoad.h"
#include "Console.h"
#include <iostream>
#include <fstream>
#include <cstdio>


static void test_save(GameData& data, const char* path)
{
	data.savePath = path;
	data.seed = 66666;
	data.maxChance = 5;
	data.maxWordCombo = 12;
	data.save();
	Console::exportLog();
}

static void test_load(GameData& data, const char* path)
{
	data.savePath = path;
	data.load();
	Console::exportLog();

	// 逐个打印读取的键值对
	for (const auto& field : SaveLoad::fieldMap) {
		if (field.value == nullptr)
			continue;

		std::cout << field.key << " = " << data.*field.value << '\n';
	}
}

static void test_bad_file(Log* log, const char* badPath)
{
	// 制造一个含未知键和非法数值的临时测试文件
	{
		std::ofstream badFile(badPath);
		badFile << ";test comment a=b\n"
			<< "[settings]\n"
			<< "unknownKey=123\n"
			<< "seed=12abc\n";
	}

	GameData temp;
	temp.logPtr = log;

	// 读取不存在的文件
	temp.savePath = "./assets/saves/_not_exist.txt";
	temp.load();
	Console::exportLog();

	// 读取坏文件
	temp.savePath = badPath;
	temp.load();
	Console::exportLog();

	std::remove(badPath);
}

void test_saveload(Log* log, const char* savePath, const char* loadPath)
{
	const char* tmpPath = (savePath != nullptr) ? savePath : "./assets/saves/_test_save.txt";
	const char* readPath = (loadPath != nullptr) ? loadPath : tmpPath;

	GameData outData;
	outData.logPtr = log;
	test_save(outData, tmpPath);

	GameData inData;
	inData.logPtr = log;
	test_load(inData, readPath);

	test_bad_file(log, "./assets/saves/_test_bad.txt");

	// 删除测试生成的临时存档
	if (savePath == nullptr)
		std::remove(tmpPath);
}

#include "Log.h"

// 两个最低容量均为10
Log::Log(unsigned logCapacity, unsigned entryCapacity)
{
	enabled = false;

	auto max = [](unsigned a, unsigned b) {return (a >= b)?a:b;};
	logCapacity = max(logCapacity,10);
	entryCapacity = max(entryCapacity,10);

	currentPos = 0;
	endPos = 0;

	container = new Entry[logCapacity];
	for (int i = 0;i < logCapacity;i++) {
		container[i].m_content = new char[entryCapacity];
	}

}

void Log::on() { enabled = true; }
void Log::off() { enabled = false; }

bool Log::add(const char* content, type type = Execution)
{
	// 日志未开则退出
	if (!enabled)
		return false;
	// 空间已满则退出
	if (currentPos == endPos - 1 || currentPos == entryCapacity + endPos - 1)
		return false;

	// count包括末尾的'\0'
	// 获取长度
	unsigned count = 0;
	bool too_long = true;
	while (count <= entryCapacity) {
		if (content[count] == '\0') {
			too_long = false;
			count++;
			break;
		}
		count++;
	}

	// 清空旧项，然后new一个合适大小的空间
	auto add_new = [&](Log::type type, unsigned count) {
		delete container[currentPos].m_content;
		container[currentPos].m_type = type;
		container[currentPos].m_content = new(char[count]);
		};
	add_new(type, count);

	// 逐个字符拷贝过来
	for (int i = 0;i < count;i++) {
		container->m_content[i] = content[i];
	}

	// 超长则记录为"xx...\0"形式
	if (too_long) {
		container->m_content[count - 4] = '.';
		container->m_content[count - 3] = '.';
		container->m_content[count - 2] = '.';
	}
	
	// 日志位置后移，到达末尾则返回开头
	auto move = [&]() {
		currentPos++;
		if (currentPos == entryCapacity)
			currentPos = 0;
		};
	move();

	// 若只剩最后一个空间，则插入日志已满的提示
	if (currentPos == endPos - 2 || currentPos == endPos + entryCapacity - 2) {
		char warning[10] = "Log: full";
		add_new(Log::Warning,10);
		for (int i = 0;i < 10;i++) {
			container->m_content[i] = warning[i];
		}
		move();
	}
	return true;
}

Log::Entry Log::release()
{
	// 日志未开则退出
	if (!enabled)
		return;
	// 日志为空则退出
	if (currentPos == endPos)
		return;

	const Log::Entry& latestEntry = container[endPos];

	endPos++;
	if (endPos == entryCapacity)
		endPos = 0;

	return latestEntry;
}

void Log::clear()
{
	currentPos = 0;
	endPos = 0;
}

Log::~Log()
{
	for (int i = 0;i < entryCapacity;i++) {
		delete container[i].m_content;
	}
	delete container;
}
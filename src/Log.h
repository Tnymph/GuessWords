#pragma once


// 记录每条程序的运行结果，允许实时导出
// 日志不固定起止位置，空间循环利用
class Log {
	// 日志开关，默认关闭
	bool enabled = false;

	// 当前记录位置、允许记录的最后位置
	// 左闭右开，[currPos,endPos)
	unsigned currentPos = 0;
	unsigned endPos = 0;

	// 日志容量
	unsigned logCapacity = 200;
	// 单条目字数上限
	unsigned entryCapacity = 50;

public:
	// 条目的类型(执行成功与否)
	enum Type{
		Success = 0,		// 成功
		Execution = 1,		// 执行，代表无法确定动作的成功与否（例如用来表示某个动作的开始）
		Attention = 2,		// 提示，代表可能存在风险
		Warning = 3			// 警告，代表出现错误
	};

	// 日志的单个条目
	// 类型 + 内容(字符数组常量)
	struct Entry {
		Type m_type = Execution;
		char* m_content = nullptr;
	};

	// 只读的条目，用于预设
	struct ROEntry {
		Type m_type = Execution;
		const char* const m_content = "";
	};

private:
	// 存放条目的数组
	Entry* container = nullptr;

public:
	// 构造函数，用于初始化一个空白的日志
	// 允许自定义日志容量、单条目字数上限
	Log(unsigned logCapacity = 200, unsigned entryCapacity = 50);

	// 去除拷贝构造和拷贝赋值
	Log(const Log&) = delete;
	Log& operator=(const Log&) = delete;

	// 开关日志的记录模式
	void on();
	void off();

	// 获取日志的相关信息
	unsigned getLogCapacity();
	unsigned getEntryCapacity();

	// 增加新的条目
	bool add(const char* content, Type type = Execution);
	bool add(const ROEntry& entry);

	// 导出最老的条目
	Entry release();
	
	// 全部清空
	void clear();

	// 析构函数
	~Log();
};
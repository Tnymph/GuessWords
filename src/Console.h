#pragma once


// 控制台模块依赖日志模块
// 初始化时必须传入日志指针，否则在调用时会报错
// 所有输出，结尾都必须带有哨兵，每条后面有\0；一组输出的所有条结束后，必须有nullptr或是{}(对于Msg这类结构体来说)
class Log;
namespace Console 
{
	// 默认字符编码为 UTF-8，也就是 Windows 的 65001
	inline const unsigned defaultCodePage = 65001;
	// 内容的类型（决定他们的颜色等）
	enum Type{
		Success = 0,
		Normal = 1,
		Attention = 2,
		Warning = 3
	};

	// 默认单条输入缓冲区大小
	inline const unsigned defaultInputSize = 256;

	// 消息，包含内容、状态
	struct Msg
	{
		Type m_type = Normal;
		const char* m_content = nullptr;
	};

	// 控制台初始化，必须传入有效的日志指针，编码默认为UTF8
	void init(Log* log, unsigned codePageIdentifier = defaultCodePage);
	// 控制台清理，重置终端颜色并解绑日志指针
	void cleanup();

	// 检查消息是否为空
	bool msgIsEmpty(const Msg& msg);

	// 重置之后的消息为指定颜色
	void changeColor(Type type);

	// 最基本的打印，单色（可直接传字符串指针，或传 Msg 结构体）
	void print(const char* content, Type type = Normal);
	void print(const Msg& msg);
	// 可实现多种颜色的打印，传入消息数组；触及空哨兵或'\0'停止
	void print(const char* const msgList[], Type type = Normal);
	void print(const Msg* msgList);

	// 单纯的获取输入，要求传入单个字符指针作为参数（maxLen 为缓冲区容量）
	void get(char* answer, unsigned maxLen = defaultInputSize);
	
	// 用于询问，直接传引用，便于获得返回值
	void ask(const Msg& msg, char* answer, unsigned maxLen = defaultInputSize);

	// 控制台导出错误报告
	void exportLog();
}

// ansi转义码常量
namespace Console::ansi
{
	// 样式
	inline constexpr char RESET[] = "\x1b[0m";					// 重置所有样式与颜色
	inline constexpr char BOLD[] = "\x1b[1m";					// 加粗 / 高亮
	inline constexpr char DIM[] = "\x1b[2m";					// 暗淡
	inline constexpr char UNDERLINE[] = "\x1b[4m";				// 下划线

	// 前景色
	inline constexpr char RED[] = "\x1b[31m";					// 红
	inline constexpr char GREEN[] = "\x1b[32m";					// 绿
	inline constexpr char YELLOW[] = "\x1b[33m";				// 黄
	inline constexpr char BLUE[] = "\x1b[34m";					// 蓝
	inline constexpr char MAGENTA[] = "\x1b[35m";				// 品红
	inline constexpr char CYAN[] = "\x1b[36m";					// 青
	inline constexpr char WHITE[] = "\x1b[37m";					// 白
	inline constexpr char GRAY[] = "\x1b[90m";					// 深灰（提示文字）

	// 组合高亮色（加粗 + 前景色）
	inline constexpr char BOLD_RED[] = "\x1b[1;31m";			// 亮红
	inline constexpr char BOLD_GREEN[] = "\x1b[1;32m";			// 亮绿
	inline constexpr char BOLD_YELLOW[] = "\x1b[1;33m";			// 亮黄
	inline constexpr char BOLD_BLUE[] = "\x1b[1;34m";			// 亮蓝
	inline constexpr char BOLD_CYAN[] = "\x1b[1;36m";			// 亮青
	inline constexpr char BOLD_WHITE[] = "\x1b[1;37m";			// 亮白

	// 光标与清屏控制
	inline constexpr char CURSOR_HOME[] = "\x1b[H";				// 光标回到左上角
	inline constexpr char CURSOR_HIDE[] = "\x1b[?25l";			// 隐藏光标
	inline constexpr char CURSOR_SHOW[] = "\x1b[?25h";			// 显示光标
	inline constexpr char CLEAR_LINE[] = "\x1b[K";				// 清除光标至行尾
	inline constexpr char CLEAR[] = "\x1b[2J\x1b[H";			// 清可见区 + 光标归位
	inline constexpr char CLEAR_ALL[] = "\x1b[3J\x1b[2J\x1b[H";	// 连回滚缓冲一起清
}
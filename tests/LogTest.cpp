#include "AllTestEntrances.h"
#include <iostream>
#include "Log.h"

static void test_log_add(Log* log)
{
	char temp[] = {'1','2','3','\0'};
	log->add(temp, Log::Attention);
	log->add("Execution: start", Log::Execution);
	log->add("Execution: end", Log::Success);
	log->add("GameDetail: tooooooooooo loooooooooooooooooooooooooooooooonggg", Log::Warning);

	// 容量已满的情况
	while (log->add(temp));
	log->add(temp);
}

static void test_log_release(Log* log)
{
	for (int i = 0;i < 10000;i++) {
		char *temp = log->release().m_content;
		if (temp != nullptr)
			std::cout << temp << std::endl;
	}
}

static void test_log_clear(Log* log)
{
	log->clear();
}

void test_log(Log* log)
{
	log->on();
	test_log_add(log);
	test_log_release(log);
	test_log_clear(log);
}
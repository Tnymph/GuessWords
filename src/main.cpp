#include "AllTestEntrances.h"
#include "StartMenu.h"

static enum argument {
	
};

int main(int argc, char* argv[]) {
	// 不传参默认正常启动
	if (argc == 1) 
		return startMenu();

	// 传参则逐个参数执行
	for (int i = 1;i < argc;i++) {
		if (argv[i] == "--test") {
			test_log();
		}
	}
}
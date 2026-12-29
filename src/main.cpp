#include <iostream>
#include <cli/cli_operate.h>
#include <windows.h>

int main(void) {
	initCLI();

	loopPage("迷宫问题", { { "创建迷宫",nullptr },{ "从文件导入迷宫",nullptr },{ "帮助",nullptr },{ "退出",nullptr } });
	
	return 0;
}
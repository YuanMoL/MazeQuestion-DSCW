#include <iostream>
#include <gui/ui_sprite.h>
#include <cli/cli.h>
#include <windows.h>

int main(void) {
	initCLI();

	printOptionPage("迷宫问题", { "创建迷宫", "从文件导入迷宫", "帮助", "退出" }, 0);
	
	return 0;
}
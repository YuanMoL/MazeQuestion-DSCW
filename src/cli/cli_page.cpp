#include <cli/cli_page.h>
#include <cli/cli_operate.h>

#include <Windows.h>
#include <conio.h>

#include <fstream>

#include <maze/maze_core.h>

void cbTraverse(void) {
	
}

void cbPathfinding(void) {
	
}

void cbCreateMaze(void) {
	clearCLI();

	std::cout << R"(直接在命令行按照规定格式输入迷宫，本处会对迷宫进行遍历、最短路查找。
输入格式：
第 1 行，输入两个整数 m、n，
第 2 行到第 1 + m 行，每行 n 个 0/1 的元素，组成一个 m × n 的 01 矩阵，作为迷宫地图
第 2 + m 行，输入四个整数 y_1、x_1、y_2、x_2，并且 0 < y_1、y_2 < m, 0 < x_1、x_2 < m
内容示例：
5 7
0011000
1001101
0010000
0100110
0001110
0 1 2 6

请输入：
)";

	bool ctn = true;

	flushCLIOutput();

	int m, n;
	if (!(std::cin >> m >> n)) {
		std::cout << "输入第 1 行格式错误！必须为两个整数！\n";
		ctn = false;
	}

	RegularMaze maze(m, n);
	char c;
	bool nor = ctn;
	for (int i = 0; i < m && nor; ++i)
		for (int j = 0; j < n && nor; ++j)
			if (std::cin >> c) {
				if (c == '1') maze.setPoint({ i,j }, 1);
				else if (c == '0') maze.setPoint({ i,j }, 0);
				else {
					nor = false;
					std::cout << "迷宫地图出现不符合规范的写法！\n";
					ctn = false;
				}
			}

	Point pBeg, pEnd;
	if (ctn) {
		if (std::cin >> pBeg.y >> pBeg.x >> pEnd.y >> pEnd.x) {
			if (!pBeg.between(-1, m, -1, n)) {
				std::cout << "起点、终点坐标值超出迷宫！\n";
				ctn = false;
			}
		}
		else {
			std::cout << "输入第 " << 2 + m << " 行格式错误！必须为四个整数！\n";
			ctn = false;
		}
	}

	if (ctn) {
		loopPage("选择查看哪种结果？", { { "全路径遍历",cbTraverse },{ "最短路查找", cbPathfinding } });
	}
	else {
		std::cout << "按下回车键或ESC键退出...";
		bool alive = true;
		while (alive) {
			if (_kbhit()) {
				int c = _getch();
				switch (c) {
				case VK_RETURN:
				case VK_ESCAPE:
					alive = false;
					break;
				}
			}
		}
	}
}

void cbFromFile(void) {
	clearCLI();
	
	std::cout << R"(文件输入的迷宫可能会过大，故不进行遍历，只进行最短路查找。
输入格式：
第 1 行，输入两个整数 m、n，
第 2 行到第 1 + m 行，每行 n 个 0/1 的元素，组成一个 m × n 的 01 矩阵，作为迷宫地图
第 2 + m 行，输入四个整数 y_1、x_1、y_2、x_2，并且 0 < y_1、y_2 < m, 0 < x_1、x_2 < m
内容示例：
5 7
0011000
1001101
0010000
0100110
0001110
0 1 2 6

程序输出格式:
第 1 行，输出最短步数 n
第 2 行，输出直观的正序路径序列
内容示例：
13
(0,1) -> (1,1) -> (2,1) -> (2,0) -> ...此处略... -> (2,5) -> (2,6)

请输入文件绝对路径：)";

	std::string fileName;
	std::cin >> fileName;

	std::fstream file;
	file.open(fileName, std::ios::in);

	if (file) {
		std::cout << "读取中...\n";

		bool ctn = true;

		int m, n;
		if (!(file >> m >> n)) {
			std::cout << "输入文件第 1 行格式错误！必须为两个整数！\n";
			ctn = false;
		}

		RegularMaze maze(m, n);
		char c;
		bool nor = ctn;
		for (int i = 0; i < m && nor; ++i)
			for (int j = 0; j < n && nor; ++j)
				if (file >> c) {
					if (c == '1') maze.setPoint({ i,j }, 1);
					else if (c == '0') maze.setPoint({ i,j }, 0);
					else {
						nor = false;
						std::cout << "迷宫地图出现不符合规范的写法！\n";
						ctn = false;
					}
				}
				else {
					std::cout << "迷宫地图缺失！\n";
					ctn = false;
				}

		Point pBeg, pEnd;
		if (ctn) {
			if (file >> pBeg.y >> pBeg.x >> pEnd.y >> pEnd.x) {
				if (!pBeg.between(-1, m, -1, n)) {
					std::cout << "起点、终点坐标值超出迷宫！\n";
					ctn = false;
				}
			}
			else if (file.eof()) {
				std::cout << "迷宫地图缺失！\n";
				ctn = false;
			}
			else {
				std::cout << "输入文件第 " << 2 + m << " 行格式错误！必须为四个整数！\n";
				ctn = false;
			}
		}
		
		file.close();
		
		if (ctn) {
			file.open("answer.out", std::ios::out);

			std::vector<Point> path = maze.findPath(pBeg, pEnd, regularAstar_pf);
			if (path.size()) {
				file << path.size() - 1 << '\n';
				file << "(" << path[0].y << "," << path[0].x << ")";
				for (int i = 1; i < path.size(); ++i)
					file << " -> " << "(" << path[i].y << "," << path[i].x << ")";
			}
			else {
				file << 0;
			}
			std::cout << "结果已输出到程序目录下的 answer.out！\n";
			file.close();
		}
	}
	else std::cout << "文件打开失败！\n";
	
	std::cout << "按下回车键或ESC键退出...";
	bool alive = true;
	while (alive) {
		if (_kbhit()) {
			int c = _getch();
			switch (c) {
			case VK_RETURN:
			case VK_ESCAPE:
				alive = false;
				break;
			}
		}
	}
}

void cbHelp(void) {
	printTable();

	std::string title = "帮助";
	int rowTitle = PAGE_ROW / 6;
	int colTitle = (PAGE_COL - dispWidth(title)) / 2;

	setCLICursor(rowTitle, colTitle);
	std::cout << title;

	std::vector<std::string> body = {
		"本项目已在 GitHub 上开源，使用 MIT 开源许可证",
		"项目地址：https://github.com/YuanMoL/MazeQuestion-DSCW"
	};

	int rowBody = (PAGE_ROW * 2 / 3 - body.size()) / 2 + PAGE_ROW / 6;
	for (int i = 0; i < body.size(); ++i) {
		int colOption = (PAGE_COL - dispWidth(body[i])) / 2;
		setCLICursor(rowBody + i, colOption);
		std::cout << body[i];
	}

	bool alive = true;
	while (alive) {
		if (_kbhit()) {
			int c = _getch();
			switch (c) {
			case VK_ESCAPE:
				alive = false;
				break;
			}
		}
	}
}

void cbExit(void) {
	HANDLE in = GetStdHandle(STD_INPUT_HANDLE);

	INPUT_RECORD rec{};
	rec.EventType = KEY_EVENT;
	rec.Event.KeyEvent.bKeyDown = TRUE;
	rec.Event.KeyEvent.wRepeatCount = 1;
	rec.Event.KeyEvent.wVirtualKeyCode = VK_ESCAPE;
	rec.Event.KeyEvent.wVirtualScanCode = MapVirtualKey(VK_ESCAPE, MAPVK_VK_TO_VSC);
	rec.Event.KeyEvent.uChar.AsciiChar = 0x1B;

	DWORD n;
	WriteConsoleInput(in, &rec, 1, &n);
}

void pageMain(void) {
	loopPage("迷宫问题", { { "创建迷宫",cbCreateMaze },{ "从文件导入迷宫",cbFromFile },{ "帮助",cbHelp },{ "退出",cbExit } });
}

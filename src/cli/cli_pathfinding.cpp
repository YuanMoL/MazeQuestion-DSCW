#include <cli/cli_pathfinding.h>
#include <cli/cli_page.h>

static std::string pathGlyph(const Point& prev, const Point& cur, const Point& next) {
	bool up = false, down = false, left = false, right = false;

	auto mark = [&](const Point& p) {
		if (p.y == cur.y - 1 && p.x == cur.x) up = true;
		else if (p.y == cur.y + 1 && p.x == cur.x) down = true;
		else if (p.y == cur.y && p.x == cur.x - 1) left = true;
		else if (p.y == cur.y && p.x == cur.x + 1) right = true;
		};

	mark(prev);
	mark(next);

	if (up && down)    return "┃";
	if (left && right) return "━";
	if (up && right)   return "┗";
	if (up && left)    return "┛";
	if (down && right) return "┏";
	if (down && left)  return "┓";
	return " ";
}

std::string drawMazePath(Map& maze, std::vector<Point> path) {
	Map p(maze, true);

	int rows = p.getRow();
	int cols = p.getCol();

	if (!path.empty()) {
		p[path.front()] = 3;
		for (size_t i = 1; i + 1 < path.size(); ++i)
			p[path[i]] = 2;
		p[path.back()] = 4;
	}

	std::vector<std::string> glyph(rows * cols, " ");
	for (size_t i = 1; i + 1 < path.size(); ++i) {
		const Point& cur = path[i];
		glyph[cur.y * cols + cur.x] = pathGlyph(path[i - 1], cur, path[i + 1]);
	}

	std::string out;
	for (int j = 0; j < cols + 2; ++j) out += "█";
	out += "\n";

	for (int i = 0; i < rows; ++i) {
		out += "█";

		for (int j = 0; j < cols; ++j) {
			switch (p[i][j]) {
			case 0: out += " "; break;
			case 1: out += "█"; break;
			case 2: out += glyph[i * cols + j]; break;
			case 3: out += "○"; break;
			case 4: out += "●"; break;
			default: out += " "; break;
			}
		}

		out += "█\n";
	}

	for (int j = 0; j < cols + 2; ++j) out += "█";
	out += "\n";

	return out;
}

void cbAstar(void) {
	clearCLI();
	std::cout << drawMazePath(*(mazeNow->getMap()), mazeNow->findPath(*ppBeg, *ppEnd, regularAstar_pf));
	std::cout << R"(算法介绍：
A*(A Star) 算法，是一种带期望的最短路算法。
它围绕最小堆展开，目标是在遍历尽可能少的路径分支的情况下，尽可能快地接近终点。A* 更多用于图论算法而非二维迷宫，在二维迷宫中它的优势突出体现。
核心原理就是，每个路径搜索分支，它以 “分支抵达所在点所花费的代价 + 所在点距离目标点的期望距离 = 期望代价” 进行优先计算，减小开销。
这个期望距离要根据具体场景具体抽象，在二维迷宫中一般使用“曼哈顿距离”，即两点间坐标差值之和。
然后每次处理分支并迭代时，挑选最小期望代价（由最小堆维护）的分支进行迭代。)";
	waitEscape();
}

void cbDFS(void) {
	clearCLI();
	std::cout << drawMazePath(*(mazeNow->getMap()), mazeNow->findPath(*ppBeg, *ppEnd, regularDFS_pf));
	waitEscape();
}

void cbBFS(void) {
	clearCLI();
	std::cout << drawMazePath(*(mazeNow->getMap()), mazeNow->findPath(*ppBeg, *ppEnd, regularBFS_pf));
	
	waitEscape();
}
#include <maze_core.h>
#include <stack>

bool rdfs(Map& map, Map& book, Point pNow, Point pEnd, std::vector<Point>& path) {
	static const Point dp[] = { { 0,1 },{ 1,0 },{ 0,-1 },{ -1,0 } };

	if (pNow == pEnd) {
		path.push_back(pNow);
		return true;
	}

	for (int i = 0; i < 4; ++i) {
		Point pNext = pNow + dp[i];
		if (pNext.y >= 0 && pNext.y < map.getRow() && pNext.x >= 0 && pNext.x < map.getCol())
			if (book[pNext] == 0 && map[pNext] == 0) {
				book[pNext] = book[pNext] + 1;
				if (rdfs(map, book, pNext, pEnd, path)) {
					path.push_back(pNow);
					return true;
				}
			}
	}

	return false;
}

std::vector<Point> regularDFS(Map& map, Point pBegin, Point pEnd) {
	Map book(map, false);
	book.clear();
	book[pBegin.y][pBegin.x] = 1;

	// DFS 寻路
	std::vector<Point> path;
	if (rdfs(map, book, pBegin, pEnd, path)) {
		for (int i = 0; i < path.size() / 2; ++i) {
			Point tp;
			tp = path[i];
			path[i] = path[path.size() - 1 - i];
			path[path.size() - 1 - i] = tp;
		}
	}

	return path;
}

std::vector<Point> regularBFS(Map& map, Point pBegin, Point pEnd) {
	std::stack<Point> stack;

	Map book(map, false);
	book.clear();
	book[pBegin.y][pBegin.x] = 1;
	stack.push(pBegin);

	bool get = false;
	// BFS 寻路
	while (!stack.empty()) {
		static const Point dp[] = { { 0,1 },{ 1,0 },{ 0,-1 },{ -1,0 } };

		Point pNow = stack.top();
		stack.pop();
		if (pNow == pEnd) {
			break;
		}

		for (int i = 0; i < 4; ++i) {
			Point pNext = pNow + dp[i];
			if (pNext.y >= 0 && pNext.y < map.getRow() && pNext.x >= 0 && pNext.x < map.getCol())
				if (book[pNext] == 0 && map[pNext] == 0) {
					book[pNext] = book[pNow] + 1;
					stack.push(pNext);
				}
		}
	}

	std::vector<Point> path;
	if (get) {
		Point pNow = pEnd;
		path.push_back(pNow);
		while (book[pNow] != 1) {
			static const Point dp[] = { { 0,1 },{ 1,0 },{ 0,-1 },{ -1,0 } };

			for (int i = 0; i < 4; ++i) {
				Point pNext = pNow + dp[i];
				if (pNext.y >= 0 && pNext.y < map.getRow() && pNext.x >= 0 && pNext.x < map.getCol())
					if (book[pNext] == book[pNow] - 1) {
						path.push_back(pNext);
						pNow = pNext;
						continue;
					}
			}
		}

		// 翻转 path
		for (int i = 0; i < path.size() / 2; ++i) {
			Point tp;
			tp = path[i];
			path[i] = path[path.size() - 1 - i];
			path[path.size() - 1 - i] = tp;
		}
	}

	return path;
}

std::vector<Point> regularAstar(Map& map, Point pBegin, Point pEnd) {
	return {};
}

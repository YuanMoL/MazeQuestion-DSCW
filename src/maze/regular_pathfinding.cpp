#include <maze/maze_core.h>
#include <queue>
#include <algorithm>

/*
最短路算法
*/

bool rp_dfs(Map& map, Map& book, Point pNow, Point pEnd, std::vector<Point>& path) {
	static const Point dp[] = { { 0,1 },{ 1,0 },{ 0,-1 },{ -1,0 } };

	if (pNow == pEnd) {
		path.push_back(pNow);
		return true;
	}

	for (int i = 0; i < 4; ++i) {
		Point pNext = pNow + dp[i];
		if (pNext.y >= 0 && pNext.y < map.getRow() && pNext.x >= 0 && pNext.x < map.getCol())
			if (map[pNext] == 0 && (book[pNext] == 0 || book[pNext] > book[pNow] + 1)) {
				book[pNext] = book[pNext] + 1;
				if (rp_dfs(map, book, pNext, pEnd, path)) {
					path.push_back(pNow);
					return true;
				}
			}
	}

	return false;
}

std::vector<Point> regularDFS_pf(Map& map, Point pBegin, Point pEnd) {
	Map book(map, false);
	book.clear();
	book[pBegin.y][pBegin.x] = 1;

	// DFS 寻路
	std::vector<Point> path;
	if (rp_dfs(map, book, pBegin, pEnd, path)) {
		for (int i = 0; i < path.size() / 2; ++i) {
			Point tp;
			tp = path[i];
			path[i] = path[path.size() - 1 - i];
			path[path.size() - 1 - i] = tp;
		}
	}

	return path;
}

std::vector<Point> regularBFS_pf(Map& map, Point pBegin, Point pEnd) {
	std::queue<Point> q;

	Map book(map, false);
	book.clear();
	book[pBegin] = 1;
	q.push(pBegin);

	bool get = false;
	// BFS 寻路
	while (!q.empty()) {
		static const Point dp[] = { { 0,1 },{ 1,0 },{ 0,-1 },{ -1,0 } };

		Point pNow = q.front();
		q.pop();
		if (pNow == pEnd) {
			get = true;
			break;
		}

		for (int i = 0; i < 4; ++i) {
			Point pNext = pNow + dp[i];
			if (pNext.y >= 0 && pNext.y < map.getRow() && pNext.x >= 0 && pNext.x < map.getCol())
				if (book[pNext] == 0 && map[pNext] == 0) {
					book[pNext] = book[pNow] + 1;
					q.push(pNext);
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
						break;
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

int mht(Point pDelta) {
	return abs(pDelta.y) + abs(pDelta.x);
}

std::vector<Point> regularAstar_pf(Map& map, Point pBegin, Point pEnd) {
	struct Compare {
		bool operator()(const std::pair<int, Point>& a,
			const std::pair<int, Point>& b) const {
			return a.first > b.first;
		}
	};

	std::priority_queue<std::pair<int, Point>,
		std::vector<std::pair<int, Point>>,
		Compare> pq;

	Map book(map, false);
	book.clear();
	book[pBegin] = 1;
	pq.push({ book[pBegin] + mht(pBegin - pEnd),pBegin});

	bool get = false;
	// BFS 寻路
	while (!pq.empty()) {
		static const Point dp[] = { { 0,1 },{ 1,0 },{ 0,-1 },{ -1,0 } };
		if (pq.top().first - mht(pq.top().second - pEnd) > book[pq.top().second]) {
			pq.pop();
			continue;
		}

		Point pNow = pq.top().second;
		pq.pop();
		if (pNow == pEnd) {
			get = true;
			break;
		}

		for (int i = 0; i < 4; ++i) {
			Point pNext = pNow + dp[i];
			if (pNext.y >= 0 && pNext.y < map.getRow() && pNext.x >= 0 && pNext.x < map.getCol())
				if ((book[pNow] + 1 < book[pNext] || book[pNext] == 0) && map[pNext] == 0) {
					book[pNext] = book[pNow] + 1;
					pq.push({ book[pNext] + mht(pNext - pEnd),pNext });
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
						break;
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

	return {};
}

void rt_dfs(Map& map, Map& book, Point pNow, Point pEnd, std::vector<Point>& path, std::vector<std::vector<Point>>& paths) {
	static const Point dp[] = { { 0,1 },{ 1,0 },{ 0,-1 },{ -1,0 } };
	path.push_back(pNow);

	if (pNow == pEnd) {
		paths.push_back(path);
	}
	else {
		for (int i = 0; i < 4; ++i) {
			Point pNext = pNow + dp[i];
			if (pNext.y >= 0 && pNext.y < map.getRow() && pNext.x >= 0 && pNext.x < map.getCol())
				if (map[pNext] == 0 && book[pNext] == 0) {
					book[pNext] = 1;
					rt_dfs(map, book, pNext, pEnd, path, paths);
					book[pNext] = 0;
				}
		}
	}

	path.pop_back();
}

/*
路径遍历算法
*/

bool regularDFS_tvs(Map& map, Point pBegin, Point pEnd, std::vector<std::vector<Point>>& paths) {
	Map book(map, false);
	book.clear();
	book[pBegin.y][pBegin.x] = 1;

	// DFS 寻路
	std::vector<Point> path;
	rt_dfs(map, book, pBegin, pEnd, path, paths);

	return paths.size() > 0;
}
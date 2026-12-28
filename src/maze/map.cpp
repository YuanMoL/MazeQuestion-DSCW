#include <maze/maze_core.h>

Map::Map(int y, int x) {
	row_ = y;
	col_ = x;

	map_ = new int* [row_];
	map_[0] = new int;
	*map_[0] = row_;
	for (int i = 0; i < row_; ++i)
		map_[i] = new int[col_];
}

Map::Map(Map& map, bool copyValue) : Map(map.getRow(), map.getCol()) {
	if (copyValue) {
		for (int i = 0; i < map.getRow(); ++i)
			for (int j = 0; j < map.getCol(); ++j)
				map_[i][j] = map[i][j];
	}
}

 Map::~Map() {
	 if (map_ != nullptr) {
		 for (int i = 0; i < row_; ++i)
			 delete map_[i];
		 delete map_;
	 }
 }

int* const Map::operator[](unsigned int index) {
	 return map_[index];
}

int& const Map::operator[](Point point) {
	return map_[point.y][point.x];
}

 int Map::getRow(void) {
	 return row_;
 }

 int Map::getCol(void) {
	 return col_;
 }

 void Map::clear() {
	 for (int i = 0; i < row_; ++i)
		 for (int j = 0; j < col_; ++j)
			 map_[i][j] = 0;
 }

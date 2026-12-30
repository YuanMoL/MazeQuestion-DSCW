#pragma once
#include <cli/cli_operate.h>
#include <maze/maze_core.h>
#include <memory>

void pageMain(void);

extern std::unique_ptr<RegularMaze> mazeNow;
extern std::unique_ptr<Point> ppBeg;
extern std::unique_ptr<Point> ppEnd;
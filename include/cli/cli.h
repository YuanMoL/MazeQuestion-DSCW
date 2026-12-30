#pragma once

#include <iostream>
#include <vector>

extern const int PAGE_ROW;
extern const int PAGE_COL;

void printTable(void);
void printOptionPage(const std::string& title, const std::vector<std::string>& options, const int posCursor);

int dispWidth(const std::string& s);
void setCLICursor(int row, int col);

void initCLI(void);

void clearCLI(void);
void flushCLIOutput(void);
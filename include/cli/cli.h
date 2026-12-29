#pragma once

#include <iostream>
#include <vector>


void printOptionPage(const std::string& title, const std::vector<std::string>& options, const int posCursor);

void initCLI(void);

void CLI_main(void);
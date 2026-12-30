#pragma once

#include <cli/cli.h>

typedef void (*Callback)(void);

void loopPage(const std::string& title, const std::vector<std::pair<std::string, Callback>>& options);

void waitEscape(void);

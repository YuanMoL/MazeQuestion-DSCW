#pragma once

#include <cli/cli.h>
#include <functional>

typedef void (*Callback)(void);

void loopPage(const std::string& title, const std::vector<std::pair<std::string, Callback>>& options);
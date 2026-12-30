#include <cli/cli_operate.h>

#include <windows.h>
#include <conio.h>

void loopPage(const std::string& title, const std::vector<std::pair<std::string, Callback>>& options) {
	// 抽出字符串
	std::vector<std::string> strOptions;
	strOptions.reserve(options.size());
	for (const auto& i : options)
		strOptions.push_back(i.first);

	int cursor = 0;
	bool alive = true;
	printOptionPage(title, strOptions, cursor);
	while (alive) {
		if (_kbhit()) {
			int c = _getch();
			switch (c) {
			case 'W':
			case 'w':
			case VK_UP:
				cursor = max(cursor - 1, 0);
				printOptionPage(title, strOptions, cursor);
				break;
			case 'S':
			case 's':
			case VK_DOWN:
				cursor = min(cursor + 1, options.size() - 1);
				printOptionPage(title, strOptions, cursor);
				break;
			case VK_RETURN:
				if (options[cursor].second != nullptr)
					options[cursor].second();
				printOptionPage(title, strOptions, cursor);
				break;
			case VK_ESCAPE:
				alive = false;
				break;
			default:
				break;
			}
		}
	}
}

void waitEscape(void) {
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

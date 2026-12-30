#include <cli/cli.h>
#include <Windows.h>

static const std::string signTable[3][3] = {
	{ "╔","═","╗"},
	{ "║"," ","║"},
	{ "╚","═","╝"}
};

static const std::string signCursor = "▶";

const int PAGE_ROW = 24;
const int PAGE_COL = 80;

static HANDLE hStd;

void setCLICursor(int row, int col) {
	COORD pos = { col, row };
	SetConsoleCursorPosition(hStd, pos);
}

void initCLI(void) {
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);

	SetConsoleTitle("迷宫问题-控制台终端");
	hStd = GetStdHandle(STD_OUTPUT_HANDLE);

	CONSOLE_CURSOR_INFO cci;
	GetConsoleCursorInfo(hStd, &cci);
	cci.bVisible = false;
	SetConsoleCursorInfo(hStd, &cci);
}

int dispWidth(const std::string& s) {
	int w = 0;
	for (size_t i = 0; i < s.size(); ) {
		unsigned char c = s[i];
		uint32_t cp; int n;
		if (c < 0x80) { cp = c; n = 1; }
		else if ((c >> 5) == 0x6) { cp = c & 0x1F; n = 2; }
		else if ((c >> 4) == 0xE) { cp = c & 0x0F; n = 3; }
		else { cp = c & 0x07; n = 4; }
		for (int k = 1; k < n && i + k < s.size(); ++k)
			cp = (cp << 6) | (s[i + k] & 0x3F);

		bool wide = (cp >= 0x1100 && cp <= 0x115F)
			|| (cp >= 0x2E80 && cp <= 0xA4CF)
			|| (cp >= 0xAC00 && cp <= 0xD7A3)
			|| (cp >= 0xF900 && cp <= 0xFAFF)
			|| (cp >= 0xFE30 && cp <= 0xFE6F)
			|| (cp >= 0xFF00 && cp <= 0xFF60)
			|| (cp >= 0xFFE0 && cp <= 0xFFE6);

		w += wide ? 2 : 1;
		i += n;
	}
	return w;
}

std::string repeatString(const std::string& str, int n) {
	std::string res;
	for (int i = 0;i < n;++i)
		res.append(str);
	return res;
}

void printTable(void) {
	clearCLI();
	setCLICursor(0, 0);
	std::string line = repeatString(signTable[0][1], (PAGE_COL - 2));
	std::cout << signTable[0][0] << line << signTable[0][2] << '\n';

	std::string sp = repeatString(signTable[1][1], (PAGE_COL - 2));
	for (int i = 1; i < PAGE_ROW; ++i)
		std::cout << signTable[1][0] << sp << signTable[1][2] << '\n';
	std::cout << signTable[2][0] << line << signTable[2][2];
}

void printOptionPage(const std::string& title, const std::vector<std::string>& options, const int posCursor) {
	printTable();

	int rowTitle = PAGE_ROW / 6;
	int colTitle = (PAGE_COL - dispWidth(title)) / 2;

	setCLICursor(rowTitle, colTitle);
	std::cout << title;

	int rowOptions = (PAGE_ROW * 2 / 3 - options.size()) / 2 + PAGE_ROW / 3;
	for (int i = 0; i < options.size(); ++i) {
		int colOption = (PAGE_COL - dispWidth(options[i])) / 2;
		setCLICursor(rowOptions + i, colOption);
		std::cout << options[i];
	}

	if (posCursor < options.size()) {
		int colOption = (PAGE_COL - dispWidth(options[posCursor])) / 2;
		setCLICursor(rowOptions + posCursor, colOption - 2);
		std::cout << signCursor;
	}

	setCLICursor(PAGE_ROW + 1, 0);
}

void clearCLI(void) {
	CONSOLE_SCREEN_BUFFER_INFO info;
	GetConsoleScreenBufferInfo(hStd, &info);

	DWORD size = info.dwSize.X * info.dwSize.Y;
	DWORD written;

	FillConsoleOutputCharacter(hStd, ' ', size, { 0, 0 }, &written);
	FillConsoleOutputAttribute(hStd, info.wAttributes, size, { 0, 0 }, &written);
	SetConsoleCursorPosition(hStd, { 0, 0 });
}

void flushCLIOutput(void) {
	FlushConsoleInputBuffer(hStd);
}

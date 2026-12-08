#include "ConsoleUI.h"

#include<iostream>
#include<cstdio>
#include<cstdlib>

#ifdef _WIN32
#include<windows.h>
#include<io.h>
#else
#include<unistd.h>
#include<sys/ioctl.h>
#endif

using namespace std;

static bool stdinIsConsole() {
#ifdef _WIN32
	return _isatty(0) != 0;
#else
	return isatty(STDIN_FILENO) != 0;
#endif
}

static bool stdoutIsConsole() {
#ifdef _WIN32
	return _isatty(1) != 0;
#else
	return isatty(STDOUT_FILENO) != 0;
#endif
}

ConsoleUI::ConsoleUI() {
	inputConsole = stdinIsConsole();
	outputConsole = stdoutIsConsole();
	interactive = inputConsole && outputConsole;
	originalColor = 7;

#ifdef _WIN32
	if(outputConsole) {
		HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
		CONSOLE_SCREEN_BUFFER_INFO info;
		if(GetConsoleScreenBufferInfo(handle, &info)) {
			originalColor = info.wAttributes;
		}
	}
#endif
}

void ConsoleUI::setColor(int color) {
	if(!outputConsole) {
		return;
	}
	cout.flush();

#ifdef _WIN32
	WORD attribute = (WORD)originalColor;
	switch(color) {
		case COLOR_RED:
			attribute = FOREGROUND_RED;
			break;
		case COLOR_BRIGHT_RED:
			attribute = FOREGROUND_RED | FOREGROUND_INTENSITY;
			break;
		case COLOR_GREEN:
			attribute = FOREGROUND_GREEN | FOREGROUND_INTENSITY;
			break;
		case COLOR_YELLOW:
			attribute = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
			break;
		case COLOR_CYAN:
			attribute = FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
			break;
		case COLOR_MAGENTA:
			attribute = FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
			break;
		case COLOR_WHITE:
			attribute = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
			break;
		case COLOR_GRAY:
			attribute = FOREGROUND_INTENSITY;
			break;
		default:
			attribute = (WORD)originalColor;
			break;
	}
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), attribute);
#else
	switch(color) {
		case COLOR_RED:
			cout << "\033[31m";
			break;
		case COLOR_BRIGHT_RED:
			cout << "\033[91m";
			break;
		case COLOR_GREEN:
			cout << "\033[92m";
			break;
		case COLOR_YELLOW:
			cout << "\033[93m";
			break;
		case COLOR_CYAN:
			cout << "\033[96m";
			break;
		case COLOR_MAGENTA:
			cout << "\033[95m";
			break;
		case COLOR_WHITE:
			cout << "\033[97m";
			break;
		case COLOR_GRAY:
			cout << "\033[90m";
			break;
		default:
			cout << "\033[0m";
			break;
	}
	cout.flush();
#endif
}

void ConsoleUI::resetColor() {
	if(!outputConsole) {
		return;
	}
	cout.flush();

#ifdef _WIN32
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), (WORD)originalColor);
#else
	cout << "\033[0m";
	cout.flush();
#endif
}

void ConsoleUI::moveCursor(int row, int column) {
	if(!outputConsole) {
		return;
	}
	cout.flush();

#ifdef _WIN32
	COORD position;
	position.X = (SHORT)column;
	position.Y = (SHORT)row;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), position);
#else
	cout << "\033[" << (row + 1) << ";" << (column + 1) << "H";
	cout.flush();
#endif
}

void ConsoleUI::hideCursor(bool hide) {
	if(!outputConsole) {
		return;
	}

#ifdef _WIN32
	HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO info;
	if(GetConsoleCursorInfo(handle, &info)) {
		info.bVisible = hide ? FALSE : TRUE;
		SetConsoleCursorInfo(handle, &info);
	}
#else
	cout << (hide ? "\033[?25l" : "\033[?25h");
	cout.flush();
#endif
}

void ConsoleUI::sleepMs(int milliseconds) {
#ifdef _WIN32
	Sleep(milliseconds);
#else
	usleep(milliseconds * 1000);
#endif
}

void ConsoleUI::clearScreen() {
	if(!outputConsole) {
		return;
	}
	cout.flush();
#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif
}

void ConsoleUI::getConsoleSize(int& width, int& height) {
	width = 80;
	height = 24;
	if(!outputConsole) {
		return;
	}

#ifdef _WIN32
	CONSOLE_SCREEN_BUFFER_INFO info;
	if(GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info)) {
		width = info.srWindow.Right - info.srWindow.Left + 1;
		height = info.srWindow.Bottom - info.srWindow.Top + 1;
	}
#else
	struct winsize size;
	if(ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) == 0) {
		if(size.ws_col > 0) {
			width = size.ws_col;
		}
		if(size.ws_row > 0) {
			height = size.ws_row;
		}
	}
#endif
}

void ConsoleUI::drawN(int left, int top, int color) {
	static const char* art[9] = {
		"##       ##",
		"###      ##",
		"## #     ##",
		"##  #    ##",
		"##   #   ##",
		"##    #  ##",
		"##     # ##",
		"##      ###",
		"##       ##"
	};

	setColor(color);
	for(int row = 0; row < 9; row++) {
		moveCursor(top + row, left);
		cout << art[row];
	}
	cout.flush();
}

void ConsoleUI::playIntro() {
	if(!interactive) {
		return;
	}

	int width;
	int height;
	getConsoleSize(width, height);

	int left = (width - 11) / 2;
	if(left < 0) {
		left = 0;
	}
	int top = (height - 15) / 2;
	if(top < 1) {
		top = 1;
	}

	clearScreen();
	hideCursor(true);

	// First draw the two vertical bars of the N.
	setColor(COLOR_RED);
	for(int row = 0; row < 9; row++) {
		moveCursor(top + row, left);
		cout << "##";
		moveCursor(top + row, left + 9);
		cout << "##";
		cout.flush();
		sleepMs(35);
	}

	// Then draw the diagonal, row by row.
	setColor(COLOR_BRIGHT_RED);
	for(int row = 1; row <= 7; row++) {
		moveCursor(top + row, left + row + 1);
		cout << "#";
		cout.flush();
		sleepMs(55);
	}

	// Flash the finished N.
	for(int i = 0; i < 2; i++) {
		drawN(left, top, COLOR_WHITE);
		sleepMs(90);
		drawN(left, top, COLOR_BRIGHT_RED);
		sleepMs(110);
	}
	drawN(left, top, COLOR_BRIGHT_RED);

	setColor(COLOR_WHITE);
	moveCursor(top + 10, left);
	cout << "MINI NETFLIX";

	setColor(COLOR_GRAY);
	moveCursor(top + 11, left);
	cout << "Data Structures - Phase 1";

	setColor(COLOR_GREEN);
	moveCursor(top + 13, left);
	cout << "Starting...";
	cout.flush();

	sleepMs(900);
	resetColor();
	hideCursor(false);
	clearScreen();
}

void ConsoleUI::printWelcome() {
	if(!interactive) {
		return;
	}

	setColor(COLOR_BRIGHT_RED);
	cout << "  MINI NETFLIX\n";

	setColor(COLOR_GRAY);
	cout << "  Data Structures - Phase 1\n";

	setColor(COLOR_WHITE);
	cout << "  Type ";
	setColor(COLOR_GREEN);
	cout << "Help";
	setColor(COLOR_WHITE);
	cout << " for commands and ";
	setColor(COLOR_GREEN);
	cout << "Exit";
	setColor(COLOR_WHITE);
	cout << " to quit.\n\n";
	resetColor();
	cout.flush();
}

void ConsoleUI::printPrompt() {
	if(!interactive) {
		return;
	}
	setColor(COLOR_GREEN);
	cout << ">> ";
	resetColor();
	cout.flush();
}

void ConsoleUI::printGoodbye() {
	if(!interactive) {
		return;
	}
	setColor(COLOR_CYAN);
	cout << "\nGoodbye!\n";
	resetColor();
	cout.flush();
}

int ConsoleUI::colorForLine(const string& line) {
	if(line.compare(0, 6, "Error:") == 0) {
		return COLOR_RED;
	}
	if(line.compare(0, 3, "===") == 0) {
		return COLOR_MAGENTA;
	}
	if(line.compare(0, 6, "Count:") == 0) {
		return COLOR_YELLOW;
	}
	if(line.compare(0, 3, "id:") == 0) {
		return COLOR_CYAN;
	}
	if(line == "Available commands:") {
		return COLOR_YELLOW;
	}
	if(line.size() > 2 && line[0] == ' ' && line[1] == ' '
		&& line[2] >= 'A' && line[2] <= 'Z') {
		return COLOR_CYAN;
	}
	if(!line.empty() && line[0] >= '0' && line[0] <= '9'
		&& line.find(": ") != string::npos) {
		return COLOR_GREEN;
	}
	if(line.compare(0, 5, "User ") == 0) {
		return COLOR_CYAN;
	}
	if(line.compare(0, 4, "key=") == 0 || line.compare(0, 3, "id=") == 0) {
		return COLOR_GRAY;
	}
	if(line.compare(0, 6, "nodes=") == 0 || line.compare(0, 7, "movies=") == 0) {
		return COLOR_YELLOW;
	}
	if(line == "no users" || line == "history: empty") {
		return COLOR_GRAY;
	}
	if(line.compare(0, 2, "  ") == 0) {
		return COLOR_GRAY;
	}
	return COLOR_DEFAULT;
}

void ConsoleUI::printLine(const string& line) {
	if(!interactive) {
		cout << line << "\n";
		return;
	}
	setColor(colorForLine(line));
	cout << line << "\n";
	resetColor();
}

void ConsoleUI::printCommandOutput(const string& output) {
	if(output.empty()) {
		return;
	}
	if(!interactive) {
		cout << output;
		cout.flush();
		return;
	}

	size_t start = 0;
	while(start < output.size()) {
		size_t end = output.find('\n', start);
		if(end == string::npos) {
			printLine(output.substr(start));
			break;
		}
		printLine(output.substr(start, end - start));
		start = end + 1;
	}
	cout.flush();
}

#ifndef CONSOLEUI_H
#define CONSOLEUI_H

#include<string>
using namespace std;

enum ConsoleColor {
	COLOR_DEFAULT,
	COLOR_RED,
	COLOR_BRIGHT_RED,
	COLOR_GREEN,
	COLOR_YELLOW,
	COLOR_CYAN,
	COLOR_MAGENTA,
	COLOR_WHITE,
	COLOR_GRAY
};

// Handles the interactive parts: intro animation, prompt and colors.
// When input/output is redirected (tests, graders), everything stays plain.
class ConsoleUI {
	public:
		bool inputConsole;
		bool outputConsole;
		bool interactive;

		ConsoleUI();

		void playIntro();
		void printWelcome();
		void printPrompt();
		void printGoodbye();
		void printCommandOutput(const string& output);

	private:
		int originalColor;

		void clearScreen();
		void setColor(int color);
		void resetColor();
		void moveCursor(int row, int column);
		void hideCursor(bool hide);
		void sleepMs(int milliseconds);
		void getConsoleSize(int& width, int& height);
		void drawN(int left, int top, int color);
		int colorForLine(const string& line);
		void printLine(const string& line);
};

#endif

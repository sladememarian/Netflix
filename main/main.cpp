#include<iostream>
#include<sstream>
#include<string>
#include"ConsoleUI.h"
#include"NetflixSystem.h"
#ifdef _WIN32
#include<fcntl.h>
#include<io.h>
#endif
using namespace std;

int main() {
	ios::sync_with_stdio(false);

	ConsoleUI ui;
#ifdef _WIN32
	if(!ui.outputConsole) {
		_setmode(1, _O_BINARY);
	}
#endif
	if(ui.interactive) {
		ui.playIntro();
		ui.printWelcome();
	}

	ostringstream buffer;
	NetflixSystem system(buffer);
	string line;

	while(true) {
		if(ui.interactive) {
			ui.printPrompt();
		}
		if(!getline(cin, line)) {
			break;
		}
		if(!line.empty() && line[line.size() - 1] == '\r') {
			line.erase(line.size() - 1);
		}
		if(line.empty()) {
			continue;
		}
		if(line == "Exit" || line == "exit" || line == "Quit" || line == "quit") {
			break;
		}

		buffer.str("");
		buffer.clear();
		system.processLine(line);
		ui.printCommandOutput(buffer.str());
	}

	if(ui.interactive) {
		ui.printGoodbye();
	}
	return 0;
}

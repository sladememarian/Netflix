#include<iostream>
#include<string>
#include"NetflixSystem.h"
using namespace std;

int main() {
	ios::sync_with_stdio(false);

	NetflixSystem system(cout);
	string line;
	while(getline(cin, line)) {
		if(line.empty()) {
			continue;
		}
		system.processLine(line);
	}
	return 0;
}

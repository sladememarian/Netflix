#ifndef USER_H
#define USER_H

#include<string>
#include"WatchHistory.h"
using namespace std;

class User {
	public:
		int id;
		string name;
		WatchHistory history;

		User(int id, string name) {
			this->id = id;
			this->name = name;
		}
};

#endif

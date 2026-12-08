#ifndef WATCHHISTORY_H
#define WATCHHISTORY_H

#include"Models.h"

class WatchNode {
	public:
		Movie* movie;
		WatchNode* prev;
		WatchNode* next;

		WatchNode(Movie* movie);
};

// Doubly linked list used as one user's watch history.
class WatchHistory {
	public:
		WatchNode* head;
		WatchNode* tail;
		int count;

		WatchHistory();
		~WatchHistory();

		void pushBack(Movie* movie);
		Movie* popBack();
		int removeMovie(int movieId);
		bool isEmpty();
		void clear();
};

#endif

#include "WatchHistory.h"

WatchNode::WatchNode(Movie* movie) {
	this->movie = movie;
	this->prev = nullptr;
	this->next = nullptr;
}

WatchHistory::WatchHistory() {
	head = nullptr;
	tail = nullptr;
	count = 0;
}

WatchHistory::~WatchHistory() {
	clear();
}

void WatchHistory::pushBack(Movie* movie) {
	WatchNode* node = new WatchNode(movie);
	if(tail == nullptr) {
		head = node;
		tail = node;
	} else {
		tail->next = node;
		node->prev = tail;
		tail = node;
	}
	count++;
}

Movie* WatchHistory::popBack() {
	if(tail == nullptr) {
		return nullptr;
	}
	WatchNode* node = tail;
	Movie* movie = node->movie;
	tail = tail->prev;
	if(tail == nullptr) {
		head = nullptr;
	} else {
		tail->next = nullptr;
	}
	delete node;
	count--;
	return movie;
}

int WatchHistory::removeMovie(int movieId) {
	int removed = 0;
	WatchNode* current = head;
	while(current != nullptr) {
		WatchNode* next = current->next;
		if(current->movie->id == movieId) {
			if(current->prev != nullptr) {
				current->prev->next = current->next;
			} else {
				head = current->next;
			}
			if(current->next != nullptr) {
				current->next->prev = current->prev;
			} else {
				tail = current->prev;
			}
			delete current;
			count--;
			removed++;
		}
		current = next;
	}
	return removed;
}

bool WatchHistory::isEmpty() {
	return head == nullptr;
}

void WatchHistory::clear() {
	WatchNode* current = head;
	while(current != nullptr) {
		WatchNode* next = current->next;
		delete current;
		current = next;
	}
	head = nullptr;
	tail = nullptr;
	count = 0;
}

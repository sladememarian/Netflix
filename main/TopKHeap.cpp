#include "TopKHeap.h"

TopKHeap::TopKHeap(Movie** movies, int count, int metric) {
	this->metric = metric;
	this->size = count;
	this->items = new Movie*[count > 0 ? count : 1];
	for(int i = 0; i < count; i++) {
		items[i] = movies[i];
	}
	build();
}

TopKHeap::~TopKHeap() {
	delete[] items;
}

bool TopKHeap::better(Movie* first, Movie* second) {
	if(metric == METRIC_RATING) {
		if(first->rating != second->rating) {
			return first->rating > second->rating;
		}
	} else {
		if(first->views != second->views) {
			return first->views > second->views;
		}
	}
	return first->id < second->id;
}

void TopKHeap::siftDown(int index) {
	while(true) {
		int best = index;
		int left = 2 * index + 1;
		int right = 2 * index + 2;

		if(left < size && better(items[left], items[best])) {
			best = left;
		}
		if(right < size && better(items[right], items[best])) {
			best = right;
		}
		if(best == index) {
			break;
		}

		Movie* temp = items[index];
		items[index] = items[best];
		items[best] = temp;
		index = best;
	}
}

void TopKHeap::build() {
	for(int i = size / 2 - 1; i >= 0; i--) {
		siftDown(i);
	}
}

Movie* TopKHeap::extractMax() {
	if(size == 0) {
		return nullptr;
	}
	Movie* top = items[0];
	size--;
	if(size > 0) {
		items[0] = items[size];
		siftDown(0);
	}
	return top;
}

#ifndef TOPKHEAP_H
#define TOPKHEAP_H

#include"Models.h"

// Max heap of movie pointers. "Better" means higher metric, then smaller id.
class TopKHeap {
	public:
		Movie** items;
		int size;
		int metric;

		TopKHeap(Movie** movies, int count, int metric);
		~TopKHeap();

		Movie* extractMax();

	private:
		bool better(Movie* first, Movie* second);
		void build();
		void siftDown(int index);
};

#endif

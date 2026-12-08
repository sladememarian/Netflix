#ifndef MERGESORT_H
#define MERGESORT_H

#include"Models.h"

// Stable merge sort over an array of movie pointers.
class MovieSorter {
	public:
		static void sortMovies(Movie** items, int count, int field, bool ascending);

	private:
		static bool comesBefore(Movie* first, Movie* second, int field, bool ascending);
		static void mergeSort(Movie** items, Movie** temp, int left, int right, int field, bool ascending);
		static void merge(Movie** items, Movie** temp, int left, int middle, int right, int field, bool ascending);
};

#endif

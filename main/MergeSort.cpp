#include "MergeSort.h"

void MovieSorter::sortMovies(Movie** items, int count, int field, bool ascending) {
	if(count <= 1) {
		return;
	}
	Movie** temp = new Movie*[count];
	mergeSort(items, temp, 0, count - 1, field, ascending);
	delete[] temp;
}

bool MovieSorter::comesBefore(Movie* first, Movie* second, int field, bool ascending) {
	int compare = 0;

	if(field == FIELD_RATING) {
		if(first->rating < second->rating) {
			compare = -1;
		} else if(first->rating > second->rating) {
			compare = 1;
		}
	} else if(field == FIELD_VIEWS) {
		if(first->views < second->views) {
			compare = -1;
		} else if(first->views > second->views) {
			compare = 1;
		}
	} else {
		if(first->year < second->year) {
			compare = -1;
		} else if(first->year > second->year) {
			compare = 1;
		}
	}

	if(compare != 0) {
		return ascending ? (compare < 0) : (compare > 0);
	}
	// Tie on the sort field: smaller id comes first.
	return first->id < second->id;
}

void MovieSorter::merge(Movie** items, Movie** temp, int left, int middle, int right, int field, bool ascending) {
	int i = left;
	int j = middle + 1;
	int k = left;

	while(i <= middle && j <= right) {
		if(comesBefore(items[i], items[j], field, ascending)) {
			temp[k] = items[i];
			i++;
		} else {
			temp[k] = items[j];
			j++;
		}
		k++;
	}

	while(i <= middle) {
		temp[k] = items[i];
		i++;
		k++;
	}
	while(j <= right) {
		temp[k] = items[j];
		j++;
		k++;
	}

	for(int index = left; index <= right; index++) {
		items[index] = temp[index];
	}
}

void MovieSorter::mergeSort(Movie** items, Movie** temp, int left, int right, int field, bool ascending) {
	if(left >= right) {
		return;
	}
	int middle = left + (right - left) / 2;
	mergeSort(items, temp, left, middle, field, ascending);
	mergeSort(items, temp, middle + 1, right, field, ascending);
	merge(items, temp, left, middle, right, field, ascending);
}

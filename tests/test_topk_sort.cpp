#include "test_common.h"
#include "TopKHeap.h"
#include "MergeSort.h"

int main() {
	Movie five(5, "Five", "C", 2010, 8.0);
	Movie two(2, "Two", "C", 2005, 8.0);
	Movie nine(9, "Nine", "C", 2020, 9.0);
	Movie one(1, "One", "C", 2000, 8.5);

	five.views = 1;
	two.views = 1;
	nine.views = 0;
	one.views = 2;

	Movie* movies[4] = {&five, &two, &nine, &one};

	// Rating: 9, 8.5, 8(id 2), 8(id 5).
	TopKHeap ratingHeap(movies, 4, METRIC_RATING);
	int expectedRating[4] = {9, 1, 2, 5};
	for(int i = 0; i < 4; i++) {
		Movie* current = ratingHeap.extractMax();
		CHECK(current != nullptr);
		CHECK_EQ(current->id, expectedRating[i]);
	}
	CHECK(ratingHeap.extractMax() == nullptr);

	// Views: 2, 1(id 2), 1(id 5), 0.
	TopKHeap viewsHeap(movies, 4, METRIC_VIEWS);
	int expectedViews[4] = {1, 2, 5, 9};
	for(int i = 0; i < 4; i++) {
		Movie* current = viewsHeap.extractMax();
		CHECK(current != nullptr);
		CHECK_EQ(current->id, expectedViews[i]);
	}

	Movie* sorted[4] = {&five, &two, &nine, &one};

	// rating asc: 8(id 2), 8(id 5), 8.5, 9.
	MovieSorter::sortMovies(sorted, 4, FIELD_RATING, true);
	int ratingAsc[4] = {2, 5, 1, 9};
	for(int i = 0; i < 4; i++) {
		CHECK_EQ(sorted[i]->id, ratingAsc[i]);
		CHECK(sorted[i] == movies[0] || sorted[i] == movies[1]
			|| sorted[i] == movies[2] || sorted[i] == movies[3]);
	}

	// rating desc: 9, 8.5, 8(id 2), 8(id 5).
	MovieSorter::sortMovies(sorted, 4, FIELD_RATING, false);
	int ratingDesc[4] = {9, 1, 2, 5};
	for(int i = 0; i < 4; i++) {
		CHECK_EQ(sorted[i]->id, ratingDesc[i]);
	}

	// year asc: 2000, 2005, 2010, 2020.
	MovieSorter::sortMovies(sorted, 4, FIELD_YEAR, true);
	int yearAsc[4] = {1, 2, 5, 9};
	for(int i = 0; i < 4; i++) {
		CHECK_EQ(sorted[i]->id, yearAsc[i]);
	}

	// year desc: 2020, 2010, 2005, 2000.
	MovieSorter::sortMovies(sorted, 4, FIELD_YEAR, false);
	int yearDesc[4] = {9, 5, 2, 1};
	for(int i = 0; i < 4; i++) {
		CHECK_EQ(sorted[i]->id, yearDesc[i]);
	}

	// views asc: 0, 1(id 2), 1(id 5), 2.
	MovieSorter::sortMovies(sorted, 4, FIELD_VIEWS, true);
	int viewsAsc[4] = {9, 2, 5, 1};
	for(int i = 0; i < 4; i++) {
		CHECK_EQ(sorted[i]->id, viewsAsc[i]);
	}

	// views desc: 2, 1(id 2), 1(id 5), 0.
	MovieSorter::sortMovies(sorted, 4, FIELD_VIEWS, false);
	int viewsDesc[4] = {1, 2, 5, 9};
	for(int i = 0; i < 4; i++) {
		CHECK_EQ(sorted[i]->id, viewsDesc[i]);
	}

	// Empty and single-element arrays must not crash.
	MovieSorter::sortMovies(sorted, 0, FIELD_RATING, true);
	MovieSorter::sortMovies(sorted, 1, FIELD_RATING, true);

	return finishTests("test_topk_sort");
}

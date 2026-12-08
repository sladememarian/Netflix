#include "test_common.h"
#include "WatchHistory.h"

int main() {
	Movie one(1, "One", "C", 2000, 5.0);
	Movie two(2, "Two", "C", 2001, 6.0);
	Movie three(3, "Three", "C", 2002, 7.0);

	WatchHistory history;
	CHECK(history.isEmpty());
	CHECK_EQ(history.count, 0);
	CHECK(history.popBack() == nullptr);

	history.pushBack(&one);
	history.pushBack(&two);
	history.pushBack(&one);
	history.pushBack(&three);
	CHECK_EQ(history.count, 4);
	CHECK(!history.isEmpty());
	CHECK(history.head->movie == &one);
	CHECK(history.tail->movie == &three);

	// Remove all occurrences of movie 1, including the head and middle.
	CHECK_EQ(history.removeMovie(1), 2);
	CHECK_EQ(history.count, 2);
	CHECK(history.head->movie == &two);
	CHECK(history.tail->movie == &three);

	// Remove an id that is not present.
	CHECK_EQ(history.removeMovie(99), 0);
	CHECK_EQ(history.count, 2);

	// Undo (pop back).
	Movie* last = history.popBack();
	CHECK(last == &three);
	CHECK_EQ(history.count, 1);
	last = history.popBack();
	CHECK(last == &two);
	CHECK_EQ(history.count, 0);
	CHECK(history.isEmpty());
	CHECK(history.popBack() == nullptr);

	// Clear releases nodes and resets links.
	history.pushBack(&one);
	history.pushBack(&two);
	history.clear();
	CHECK(history.isEmpty());
	CHECK_EQ(history.count, 0);
	CHECK(history.head == nullptr);
	CHECK(history.tail == nullptr);

	return finishTests("test_history");
}

#include "test_common.h"
#include "OrderStatAVL.h"

#include<sstream>

int main() {
	Movie one(1, "Interstellar", "SciFi", 2014, 8.6);
	Movie two(2, "Inception", "SciFi", 2010, 8.8);
	Movie three(3, "Tenet", "SciFi", 2020, 7.5);
	Movie four(4, "Dunkirk", "War", 2017, 7.8);
	Movie five(5, "Memento", "Thriller", 2000, 8.4);

	Movie* movies[5] = {&one, &two, &three, &four, &five};

	OrderStatTree ratings(METRIC_RATING);
	for(int i = 0; i < 5; i++) {
		ratings.insert(movies[i]);
	}
	CHECK_EQ(ratings.count(), 5);
	CHECK_EQ(ratings.atRank(1)->id, 2);
	CHECK_EQ(ratings.atRank(2)->id, 1);
	CHECK_EQ(ratings.atRank(3)->id, 5);
	CHECK_EQ(ratings.atRank(4)->id, 4);
	CHECK_EQ(ratings.atRank(5)->id, 3);
	CHECK(ratings.atRank(0) == nullptr);
	CHECK(ratings.atRank(6) == nullptr);

	CHECK_EQ(ratings.countInRange(7.5, 8.4), 3);
	CHECK_EQ(ratings.countInRange(8.0, 8.8), 3);
	CHECK_EQ(ratings.countInRange(9.0, 10.0), 0);

	ostringstream rangeOutput;
	ratings.printRange(7.5, 8.4, rangeOutput);
	string expectedRange =
		"3: Memento - 8.4\n"
		"4: Dunkirk - 7.8\n"
		"5: Tenet - 7.5\n";
	CHECK_EQ(rangeOutput.str(), expectedRange);

	// Views start at zero for everyone; ties go to the smaller id.
	OrderStatTree views(METRIC_VIEWS);
	for(int i = 0; i < 5; i++) {
		views.insert(movies[i]);
	}
	CHECK_EQ(views.atRank(1)->id, 1);
	CHECK_EQ(views.atRank(5)->id, 5);

	// Simulate WatchMovie twice on Tenet (id 3).
	views.remove(0, 3);
	three.views = 2;
	views.insert(&three);
	CHECK_EQ(views.atRank(1)->id, 3);
	CHECK_EQ(views.atRank(2)->id, 1);
	CHECK_EQ(views.atRank(4)->id, 4);
	CHECK_EQ(views.atRank(5)->id, 5);
	CHECK_EQ(views.countInRange(0, 0), 4);

	// Remove one of several equal view keys; the others must stay correct.
	views.remove(0, 2);
	CHECK_EQ(views.count(), 4);
	CHECK_EQ(views.atRank(1)->id, 3);
	CHECK_EQ(views.atRank(2)->id, 1);
	CHECK_EQ(views.atRank(4)->id, 5);
	CHECK_EQ(views.countInRange(0, 0), 3);
	views.remove(2, 3);
	CHECK_EQ(views.count(), 3);
	CHECK_EQ(views.atRank(1)->id, 1);
	CHECK_EQ(views.atRank(3)->id, 5);

	// Delete Inception from the rating tree.
	ratings.remove(8.8, 2);
	CHECK_EQ(ratings.count(), 4);
	CHECK_EQ(ratings.atRank(1)->id, 1);
	CHECK(ratings.atRank(5) == nullptr);
	CHECK_EQ(ratings.countInRange(7.5, 8.4), 3);

	ostringstream structure;
	ratings.printStructure(structure);
	CHECK(structure.str().find("subtree_size=") != string::npos);

	// Remove everything.
	double ratingKeys[4] = {8.6, 7.5, 7.8, 8.4};
	int ratingIds[4] = {1, 3, 4, 5};
	for(int i = 0; i < 4; i++) {
		ratings.remove(ratingKeys[i], ratingIds[i]);
	}
	CHECK_EQ(ratings.count(), 0);
	CHECK(ratings.root == nullptr);

	return finishTests("test_bonus");
}

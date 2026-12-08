#include "test_common.h"
#include "CatalogAVL.h"

int main() {
	CatalogAVL tree;

	CHECK_EQ(tree.size(), 0);
	CHECK(tree.find(1) == nullptr);
	CHECK(tree.remove(1) == nullptr);

	Movie* fifty = tree.insert(Movie(50, "Fifty", "C", 2000, 5.0));
	CHECK(fifty != nullptr);
	CHECK(tree.insert(Movie(30, "Thirty", "C", 2001, 7.0)) != nullptr);
	CHECK(tree.insert(Movie(70, "Seventy", "C", 2002, 6.0)) != nullptr);
	CHECK(tree.insert(Movie(20, "Twenty", "C", 2003, 8.0)) != nullptr);
	CHECK(tree.insert(Movie(40, "Forty", "C", 2004, 8.5)) != nullptr);
	CHECK(tree.insert(Movie(60, "Sixty", "C", 2005, 9.0)) != nullptr);
	CHECK(tree.insert(Movie(80, "Eighty", "C", 2006, 9.5)) != nullptr);
	CHECK_EQ(tree.size(), 7);

	CHECK(tree.insert(Movie(50, "Duplicate", "C", 2010, 1.0)) == nullptr);
	CHECK_EQ(tree.size(), 7);
	CHECK_EQ(tree.find(50)->name, string("Fifty"));

	Movie* ordered[16];
	int orderedCount = 0;
	tree.collectInOrder(ordered, orderedCount);
	CHECK_EQ(orderedCount, 7);
	int expectedIds[7] = {20, 30, 40, 50, 60, 70, 80};
	for(int i = 0; i < 7; i++) {
		CHECK_EQ(ordered[i]->id, expectedIds[i]);
	}

	// Leaf removal.
	Movie* removed = tree.remove(20);
	CHECK(removed != nullptr);
	CHECK_EQ(removed->id, 20);
	delete removed;
	CHECK(tree.find(20) == nullptr);
	CHECK_EQ(tree.size(), 6);

	// One-child removal (30 now only has right child 40).
	removed = tree.remove(30);
	CHECK(removed != nullptr);
	CHECK_EQ(removed->id, 30);
	delete removed;
	CHECK_EQ(tree.size(), 5);

	// Two-child removal. Movie pointers of other nodes must stay stable.
	Movie* forty = tree.find(40);
	Movie* sixty = tree.find(60);
	CHECK(forty != nullptr);
	CHECK(sixty != nullptr);
	removed = tree.remove(50);
	CHECK(removed != nullptr);
	CHECK_EQ(removed->id, 50);
	delete removed;
	CHECK(tree.find(50) == nullptr);
	CHECK(tree.find(40) == forty);
	CHECK(tree.find(60) == sixty);
	CHECK_EQ(tree.size(), 4);

	tree.collectInOrder(ordered, orderedCount);
	CHECK_EQ(orderedCount, 4);
	int finalIds[4] = {40, 60, 70, 80};
	for(int i = 0; i < 4; i++) {
		CHECK_EQ(ordered[i]->id, finalIds[i]);
	}

	// Delete root until empty.
	while(tree.size() > 0) {
		Movie* current = tree.find(tree.root->movie->id);
		CHECK(current != nullptr);
		Movie* gone = tree.remove(current->id);
		CHECK(gone != nullptr);
		delete gone;
	}
	CHECK_EQ(tree.size(), 0);
	CHECK(tree.root == nullptr);

	return finishTests("test_catalog");
}

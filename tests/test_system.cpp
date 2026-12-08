#include "test_common.h"
#include "NetflixSystem.h"

#include<sstream>

int main() {
	{
		ostringstream output;
		NetflixSystem system(output);
		system.processLine("AddMovie 1 Interstellar SciFi 2014 8.6");
		system.processLine("AddMovie 2 Inception SciFi 2010 8.8");
		system.processLine("AddMovie 1 Tenet SciFi 2020 7.5");
		system.processLine("FindMovie 2");
		system.processLine("FindMovie 99");
		system.processLine("PrintCatalogSorted");
		system.processLine("DeleteMovie 99");
		system.processLine("DeleteMovie 1");
		system.processLine("PrintCatalogSorted");

		string expected =
			"Error: movie id already exists\n"
			"id: 2, name: Inception, category: SciFi, year: 2010, rating: 8.8, views: 0\n"
			"Error: movie not found\n"
			"1: Interstellar (2014) - 8.6\n"
			"2: Inception (2010) - 8.8\n"
			"Error: movie not found\n"
			"2: Inception (2010) - 8.8\n";
		CHECK_EQ(output.str(), expected);
	}

	{
		ostringstream output;
		NetflixSystem system(output);
		system.processLine("AddUser 1 Ali");
		system.processLine("AddUser 2 Sara");
		system.processLine("AddUser 1 Bob");
		system.processLine("WatchMovie 1 1");
		system.processLine("AddMovie 1 One X 2000 5");
		system.processLine("WatchMovie 1 1");
		system.processLine("WatchMovie 1 1");
		system.processLine("WatchMovie 9 1");
		system.processLine("WatchMovie 2 99");
		system.processLine("PrintHistory 1");
		system.processLine("UndoWatch 1");
		system.processLine("MovieAtRank 1 views");
		system.processLine("UndoWatch 1");
		system.processLine("UndoWatch 1");
		system.processLine("PrintHistory 9");

		string expected =
			"Error: user id already exists\n"
			"Error: movie not found\n"
			"Error: user not found\n"
			"Error: movie not found\n"
			"1: One (2000) - 5\n"
			"2: One (2000) - 5\n"
			"id: 1, name: One, category: X, year: 2000, rating: 5, views: 2\n"
			"1: One - 2\n"
			"id: 1, name: One, category: X, year: 2000, rating: 5, views: 2\n"
			"Error: history is empty\n"
			"Error: user not found\n";
		CHECK_EQ(output.str(), expected);
	}

	{
		ostringstream output;
		NetflixSystem system(output);
		system.processLine("AddUser 1 Ali");
		system.processLine("AddUser 2 Sara");
		system.processLine("AddMovie 1 One X 2000 5");
		system.processLine("AddMovie 2 Two X 2001 6");
		system.processLine("WatchMovie 1 1");
		system.processLine("WatchMovie 1 1");
		system.processLine("WatchMovie 2 1");
		system.processLine("DeleteMovie 1");
		system.processLine("PrintHistory 1");
		system.processLine("PrintHistory 2");
		system.processLine("MovieAtRank 1 rating");
		system.processLine("CountInRange rating 0 10");
		system.processLine("TopKMovies 5 views");

		string expected =
			"1: Two - 6\n"
			"Count: 1\n"
			"1: Two - 6\n"
			"1: Two - 0\n";
		CHECK_EQ(output.str(), expected);
	}

	{
		ostringstream output;
		NetflixSystem system(output);
		system.processLine("Help");
		system.processLine("help");

		string text = output.str();
		CHECK(text.find("Available commands:\n") != string::npos);
		CHECK(text.find("  AddUser id name\n") != string::npos);
		CHECK(text.find("  AddMovie id name category year rating\n") != string::npos);
		CHECK(text.find("  PrintStructures\n") != string::npos);
		CHECK(text.find("  Help\n") != string::npos);
		CHECK(text.find("  Exit\n") != string::npos);
		CHECK(text.find("Error:") == string::npos);
	}

	{
		ostringstream output;
		NetflixSystem system(output);
		system.processLine("AddMovie 1 A X 2000 7.0");
		system.processLine("AddMovie 2 B X 2001 9.0");
		system.processLine("AddMovie 3 C X 2002 8.0");
		system.processLine("AddMovie 4 D X 2003 9.0");
		system.processLine("TopKMovies 3 rating");
		system.processLine("TopKMovies 3 views");
		system.processLine("TopKMovies 0 rating");
		system.processLine("TopKMovies 2 score");
		system.processLine("SortMovies rating desc");
		system.processLine("SortMovies year desc");
		system.processLine("SortMovies score asc");
		system.processLine("SortMovies rating up");
		system.processLine("SortMovies views asc");

		string expected =
			"1: B - 9\n"
			"2: D - 9\n"
			"3: C - 8\n"
			"1: A - 0\n"
			"2: B - 0\n"
			"3: C - 0\n"
			"Error: invalid k\n"
			"Error: invalid metric\n"
			"2: B - 9\n"
			"4: D - 9\n"
			"3: C - 8\n"
			"1: A - 7\n"
			"4: D - 2003\n"
			"3: C - 2002\n"
			"2: B - 2001\n"
			"1: A - 2000\n"
			"Error: invalid parameters\n"
			"Error: invalid parameters\n"
			"1: A - 0\n"
			"2: B - 0\n"
			"3: C - 0\n"
			"4: D - 0\n";
		CHECK_EQ(output.str(), expected);
	}

	{
		ostringstream output;
		NetflixSystem system(output);
		system.processLine("AddMovie 1 Interstellar SciFi 2014 8.6");
		system.processLine("AddMovie 2 Inception SciFi 2010 8.8");
		system.processLine("AddMovie 3 Tenet SciFi 2020 7.5");
		system.processLine("AddMovie 4 Dunkirk War 2017 7.8");
		system.processLine("AddMovie 5 Memento Thriller 2000 8.4");
		system.processLine("MovieAtRank 1 rating");
		system.processLine("MovieAtRank 3 rating");
		system.processLine("MovieAtRank 1 views");
		system.processLine("CountInRange rating 7.5 8.4");
		system.processLine("MovieAtRank 9 rating");
		system.processLine("CountInRange rating 9 5");
		system.processLine("MovieAtRank 2 score");
		system.processLine("CountInRange genre 1 2");

		string expected =
			"1: Inception - 8.8\n"
			"3: Memento - 8.4\n"
			"1: Interstellar - 0\n"
			"Count: 3\n"
			"3: Memento - 8.4\n"
			"4: Dunkirk - 7.8\n"
			"5: Tenet - 7.5\n"
			"Error: invalid rank\n"
			"Error: invalid range\n"
			"Error: invalid metric\n"
			"Error: invalid metric\n";
		CHECK_EQ(output.str(), expected);
	}

	{
		ostringstream output;
		NetflixSystem system(output);
		system.processLine("AddUser 7 Amir Pouyan");
		system.processLine("AddMovie 10 The Matrix SciFi 1999 8.7");
		system.processLine("FindMovie 10");
		system.processLine("PrintStructures");

		string text = output.str();
		CHECK(text.find("id: 10, name: The Matrix, category: SciFi, year: 1999, rating: 8.7, views: 0")
			!= string::npos);
		CHECK(text.find("=== Movie Catalog (AVL by id) ===") != string::npos);
		CHECK(text.find("=== Users and Watch Histories ===") != string::npos);
		CHECK(text.find("=== Rating Order-Statistics AVL ===") != string::npos);
		CHECK(text.find("=== Views Order-Statistics AVL ===") != string::npos);
		CHECK(text.find("subtree_size=") != string::npos);
		CHECK(text.find("User 7 (Amir Pouyan)") != string::npos);
	}

	return finishTests("test_system");
}

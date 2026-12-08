#include "NetflixSystem.h"
#include "TopKHeap.h"
#include "MergeSort.h"
#include "TextUtils.h"

NetflixSystem::NetflixSystem(ostream& out)
	: ratingTree(METRIC_RATING), viewsTree(METRIC_VIEWS), out(out) {
	for(int i = 1; i <= 10000; i++) {
		users[i] = nullptr;
	}
}

NetflixSystem::~NetflixSystem() {
	for(int i = 1; i <= 10000; i++) {
		if(users[i] != nullptr) {
			delete users[i];
			users[i] = nullptr;
		}
	}
}

User* NetflixSystem::getUser(int id) {
	if(id < 1 || id > 10000) {
		return nullptr;
	}
	return users[id];
}

int NetflixSystem::metricIndex(const string& name) {
	if(name == "rating") {
		return METRIC_RATING;
	}
	if(name == "views") {
		return METRIC_VIEWS;
	}
	return -1;
}

int NetflixSystem::fieldIndex(const string& name) {
	if(name == "rating") {
		return FIELD_RATING;
	}
	if(name == "views") {
		return FIELD_VIEWS;
	}
	if(name == "year") {
		return FIELD_YEAR;
	}
	return -1;
}

string NetflixSystem::metricText(Movie* movie, int metric) {
	if(metric == METRIC_RATING) {
		return formatDouble(movie->rating);
	}
	return formatInt(movie->views);
}

string NetflixSystem::fieldText(Movie* movie, int field) {
	if(field == FIELD_RATING) {
		return formatDouble(movie->rating);
	}
	if(field == FIELD_VIEWS) {
		return formatInt(movie->views);
	}
	return formatInt(movie->year);
}

void NetflixSystem::printMovie(Movie* movie) {
	out << "id: " << movie->id
		<< ", name: " << movie->name
		<< ", category: " << movie->category
		<< ", year: " << movie->year
		<< ", rating: " << formatDouble(movie->rating)
		<< ", views: " << movie->views << "\n";
}

void NetflixSystem::processLine(const string& line) {
	string words[128];
	int count = 0;
	splitWords(line, words, count, 128);
	if(count == 0) {
		return;
	}

	string command = words[0];
	if(command == "AddUser") {
		addUser(words, count);
	} else if(command == "AddMovie") {
		addMovie(words, count);
	} else if(command == "DeleteMovie") {
		deleteMovie(words, count);
	} else if(command == "FindMovie") {
		findMovie(words, count);
	} else if(command == "PrintCatalogSorted") {
		catalog.printSorted(out);
	} else if(command == "TopKMovies") {
		topKMovies(words, count);
	} else if(command == "WatchMovie") {
		watchMovie(words, count);
	} else if(command == "UndoWatch") {
		undoWatch(words, count);
	} else if(command == "PrintHistory") {
		printHistory(words, count);
	} else if(command == "SortMovies") {
		sortMovies(words, count);
	} else if(command == "MovieAtRank") {
		movieAtRank(words, count);
	} else if(command == "CountInRange") {
		countInRange(words, count);
	} else if(command == "PrintStructures") {
		printStructures();
	} else if(command == "Help" || command == "help") {
		help();
	} else {
		out << "Error: unknown command\n";
	}
}

void NetflixSystem::help() {
	out << "Available commands:\n"
		<< "  AddUser id name\n"
		<< "  AddMovie id name category year rating\n"
		<< "  DeleteMovie movie_id\n"
		<< "  FindMovie movie_id\n"
		<< "  PrintCatalogSorted\n"
		<< "  TopKMovies k rating|views\n"
		<< "  WatchMovie user_id movie_id\n"
		<< "  UndoWatch user_id\n"
		<< "  PrintHistory user_id\n"
		<< "  SortMovies rating|views|year asc|desc\n"
		<< "  MovieAtRank k rating|views\n"
		<< "  CountInRange rating|views low high\n"
		<< "  PrintStructures\n"
		<< "  Help\n"
		<< "  Exit\n";
}

void NetflixSystem::addUser(string words[], int count) {
	if(count < 3) {
		out << "Error: invalid parameters\n";
		return;
	}

	int id;
	if(!parseInt(words[1], id)) {
		out << "Error: invalid parameters\n";
		return;
	}
	if(id < 1 || id > 10000) {
		out << "Error: invalid user id\n";
		return;
	}
	if(users[id] != nullptr) {
		out << "Error: user id already exists\n";
		return;
	}

	string name = joinWords(words, 2, count - 1);
	users[id] = new User(id, name);
}

void NetflixSystem::addMovie(string words[], int count) {
	if(count < 6) {
		out << "Error: invalid parameters\n";
		return;
	}

	int id;
	int year;
	double rating;
	if(!parseInt(words[1], id) || !parseInt(words[count - 2], year)
		|| !parseDouble(words[count - 1], rating)) {
		out << "Error: invalid parameters\n";
		return;
	}
	if(catalog.exists(id)) {
		out << "Error: movie id already exists\n";
		return;
	}

	string name = joinWords(words, 2, count - 4);
	string category = words[count - 3];
	Movie* movie = catalog.insert(Movie(id, name, category, year, rating));
	ratingTree.insert(movie);
	viewsTree.insert(movie);
}

void NetflixSystem::deleteMovie(string words[], int count) {
	if(count < 2) {
		out << "Error: invalid parameters\n";
		return;
	}

	int id;
	if(!parseInt(words[1], id)) {
		out << "Error: invalid parameters\n";
		return;
	}

	Movie* movie = catalog.find(id);
	if(movie == nullptr) {
		out << "Error: movie not found\n";
		return;
	}

	ratingTree.remove(movie->rating, id);
	viewsTree.remove((double)movie->views, id);

	for(int i = 1; i <= 10000; i++) {
		if(users[i] != nullptr) {
			users[i]->history.removeMovie(id);
		}
	}

	Movie* removed = catalog.remove(id);
	if(removed != nullptr) {
		delete removed;
	}
}

void NetflixSystem::findMovie(string words[], int count) {
	if(count < 2) {
		out << "Error: invalid parameters\n";
		return;
	}

	int id;
	if(!parseInt(words[1], id)) {
		out << "Error: invalid parameters\n";
		return;
	}

	Movie* movie = catalog.find(id);
	if(movie == nullptr) {
		out << "Error: movie not found\n";
		return;
	}
	printMovie(movie);
}

void NetflixSystem::topKMovies(string words[], int count) {
	if(count < 3) {
		out << "Error: invalid parameters\n";
		return;
	}

	int k;
	if(!parseInt(words[1], k)) {
		out << "Error: invalid k\n";
		return;
	}
	int metric = metricIndex(words[2]);
	if(metric < 0) {
		out << "Error: invalid metric\n";
		return;
	}
	if(k <= 0) {
		out << "Error: invalid k\n";
		return;
	}

	int total = catalog.size();
	if(total == 0) {
		return;
	}

	Movie** movies = new Movie*[total];
	int index = 0;
	catalog.collectInOrder(movies, index);

	TopKHeap heap(movies, total, metric);
	int limit = (k < total) ? k : total;
	for(int rank = 1; rank <= limit; rank++) {
		Movie* movie = heap.extractMax();
		out << rank << ": " << movie->name << " - " << metricText(movie, metric) << "\n";
	}

	delete[] movies;
}

void NetflixSystem::watchMovie(string words[], int count) {
	if(count < 3) {
		out << "Error: invalid parameters\n";
		return;
	}

	int userId;
	int movieId;
	if(!parseInt(words[1], userId) || !parseInt(words[2], movieId)) {
		out << "Error: invalid parameters\n";
		return;
	}

	Movie* movie = catalog.find(movieId);
	if(movie == nullptr) {
		out << "Error: movie not found\n";
		return;
	}
	User* user = getUser(userId);
	if(user == nullptr) {
		out << "Error: user not found\n";
		return;
	}

	user->history.pushBack(movie);

	// views changed, so the old key leaves the views tree and the new one enters.
	viewsTree.remove((double)movie->views, movieId);
	movie->views++;
	viewsTree.insert(movie);
}

void NetflixSystem::undoWatch(string words[], int count) {
	if(count < 2) {
		out << "Error: invalid parameters\n";
		return;
	}

	int userId;
	if(!parseInt(words[1], userId)) {
		out << "Error: invalid parameters\n";
		return;
	}

	User* user = getUser(userId);
	if(user == nullptr) {
		out << "Error: user not found\n";
		return;
	}
	if(user->history.isEmpty()) {
		out << "Error: history is empty\n";
		return;
	}

	Movie* movie = user->history.popBack();
	printMovie(movie);
}

void NetflixSystem::printUserHistory(User* user) {
	WatchNode* current = user->history.head;
	int position = 1;
	while(current != nullptr) {
		out << "  [" << position << "] movie_id=" << current->movie->id
			<< " name=" << current->movie->name
			<< " prev=" << (current->prev == nullptr ? string("null") : formatInt(current->prev->movie->id))
			<< " next=" << (current->next == nullptr ? string("null") : formatInt(current->next->movie->id))
			<< "\n";
		current = current->next;
		position++;
	}
	if(user->history.head == nullptr) {
		out << "  history: empty\n";
	}
}

void NetflixSystem::printHistory(string words[], int count) {
	if(count < 2) {
		out << "Error: invalid parameters\n";
		return;
	}

	int userId;
	if(!parseInt(words[1], userId)) {
		out << "Error: invalid parameters\n";
		return;
	}

	User* user = getUser(userId);
	if(user == nullptr) {
		out << "Error: user not found\n";
		return;
	}

	WatchNode* current = user->history.head;
	int position = 1;
	while(current != nullptr) {
		out << position << ": " << current->movie->name
			<< " (" << current->movie->year << ") - "
			<< formatDouble(current->movie->rating) << "\n";
		current = current->next;
		position++;
	}
}

void NetflixSystem::sortMovies(string words[], int count) {
	if(count < 3) {
		out << "Error: invalid parameters\n";
		return;
	}

	int field = fieldIndex(words[1]);
	int order = -1;
	if(words[2] == "asc") {
		order = 0;
	} else if(words[2] == "desc") {
		order = 1;
	}
	if(field < 0 || order < 0) {
		out << "Error: invalid parameters\n";
		return;
	}

	int total = catalog.size();
	if(total == 0) {
		return;
	}

	Movie** movies = new Movie*[total];
	int index = 0;
	catalog.collectInOrder(movies, index);
	MovieSorter::sortMovies(movies, total, field, order == 0);

	for(int i = 0; i < total; i++) {
		out << movies[i]->id << ": " << movies[i]->name
			<< " - " << fieldText(movies[i], field) << "\n";
	}

	delete[] movies;
}

void NetflixSystem::movieAtRank(string words[], int count) {
	if(count < 3) {
		out << "Error: invalid parameters\n";
		return;
	}

	int rank;
	if(!parseInt(words[1], rank)) {
		out << "Error: invalid rank\n";
		return;
	}
	int metric = metricIndex(words[2]);
	if(metric < 0) {
		out << "Error: invalid metric\n";
		return;
	}

	OrderStatTree* tree = (metric == METRIC_RATING) ? &ratingTree : &viewsTree;
	if(rank < 1 || rank > tree->count()) {
		out << "Error: invalid rank\n";
		return;
	}

	Movie* movie = tree->atRank(rank);
	out << rank << ": " << movie->name << " - " << metricText(movie, metric) << "\n";
}

void NetflixSystem::countInRange(string words[], int count) {
	if(count < 4) {
		out << "Error: invalid parameters\n";
		return;
	}

	int metric = metricIndex(words[1]);
	if(metric < 0) {
		out << "Error: invalid metric\n";
		return;
	}

	double low;
	double high;
	if(!parseDouble(words[2], low) || !parseDouble(words[3], high) || low > high) {
		out << "Error: invalid range\n";
		return;
	}

	OrderStatTree* tree = (metric == METRIC_RATING) ? &ratingTree : &viewsTree;
	int total = tree->countInRange(low, high);
	out << "Count: " << total << "\n";
	if(total > 0) {
		tree->printRange(low, high, out);
	}
}

void NetflixSystem::printStructures() {
	out << "=== Movie Catalog (AVL by id) ===\n";
	out << "movies=" << catalog.size() << "\n";
	catalog.printStructure(out);

	out << "=== Users and Watch Histories ===\n";
	int userTotal = 0;
	for(int i = 1; i <= 10000; i++) {
		if(users[i] != nullptr) {
			userTotal++;
			out << "User " << users[i]->id << " (" << users[i]->name << ")\n";
			printUserHistory(users[i]);
		}
	}
	if(userTotal == 0) {
		out << "no users\n";
	}

	out << "=== Rating Order-Statistics AVL ===\n";
	out << "nodes=" << ratingTree.count() << "\n";
	ratingTree.printStructure(out);

	out << "=== Views Order-Statistics AVL ===\n";
	out << "nodes=" << viewsTree.count() << "\n";
	viewsTree.printStructure(out);
}

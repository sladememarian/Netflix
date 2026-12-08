#include "OrderStatAVL.h"
#include "TextUtils.h"

#include<sstream>

OrderNode::OrderNode(double key, Movie* movie) {
	this->key = key;
	this->movie = movie;
	this->movieId = movie->id;
	this->height = 1;
	this->subtreeSize = 1;
	this->left = nullptr;
	this->right = nullptr;
}

OrderStatTree::OrderStatTree(int metric) {
	this->root = nullptr;
	this->metric = metric;
}

OrderStatTree::~OrderStatTree() {
	destroy(root);
}

double OrderStatTree::keyOf(Movie* movie) {
	if(metric == METRIC_RATING) {
		return movie->rating;
	}
	return (double)movie->views;
}

// Returns true when (key1, id1) has a better rank than (key2, id2).
bool OrderStatTree::before(double key1, int id1, double key2, int id2) {
	if(key1 > key2) {
		return true;
	}
	if(key1 < key2) {
		return false;
	}
	return id1 < id2;
}

int OrderStatTree::height(OrderNode* node) {
	return (node == nullptr) ? 0 : node->height;
}

int OrderStatTree::sizeOf(OrderNode* node) {
	return (node == nullptr) ? 0 : node->subtreeSize;
}

void OrderStatTree::update(OrderNode* node) {
	int leftHeight = height(node->left);
	int rightHeight = height(node->right);
	node->height = 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
	node->subtreeSize = 1 + sizeOf(node->left) + sizeOf(node->right);
}

int OrderStatTree::balanceFactor(OrderNode* node) {
	return height(node->left) - height(node->right);
}

OrderNode* OrderStatTree::rotateRight(OrderNode* node) {
	OrderNode* newRoot = node->left;
	OrderNode* middle = newRoot->right;

	newRoot->right = node;
	node->left = middle;

	update(node);
	update(newRoot);
	return newRoot;
}

OrderNode* OrderStatTree::rotateLeft(OrderNode* node) {
	OrderNode* newRoot = node->right;
	OrderNode* middle = newRoot->left;

	newRoot->left = node;
	node->right = middle;

	update(node);
	update(newRoot);
	return newRoot;
}

OrderNode* OrderStatTree::balance(OrderNode* node) {
	update(node);
	int bf = balanceFactor(node);

	if(bf > 1) {
		if(balanceFactor(node->left) < 0) {
			node->left = rotateLeft(node->left);
		}
		return rotateRight(node);
	}
	if(bf < -1) {
		if(balanceFactor(node->right) > 0) {
			node->right = rotateRight(node->right);
		}
		return rotateLeft(node);
	}
	return node;
}

OrderNode* OrderStatTree::insertRec(OrderNode* node, Movie* movie) {
	double key = keyOf(movie);

	if(node == nullptr) {
		return new OrderNode(key, movie);
	}

	if(before(key, movie->id, node->key, node->movieId)) {
		node->left = insertRec(node->left, movie);
	} else if(before(node->key, node->movieId, key, movie->id)) {
		node->right = insertRec(node->right, movie);
	} else {
		return node;
	}

	return balance(node);
}

void OrderStatTree::insert(Movie* movie) {
	root = insertRec(root, movie);
}

OrderNode* OrderStatTree::findMin(OrderNode* node) {
	while(node != nullptr && node->left != nullptr) {
		node = node->left;
	}
	return node;
}

OrderNode* OrderStatTree::removeMinNode(OrderNode* node) {
	if(node->left == nullptr) {
		OrderNode* right = node->right;
		delete node;
		return right;
	}
	node->left = removeMinNode(node->left);
	return balance(node);
}

OrderNode* OrderStatTree::removeRec(OrderNode* node, double key, int movieId) {
	if(node == nullptr) {
		return nullptr;
	}

	if(before(key, movieId, node->key, node->movieId)) {
		node->left = removeRec(node->left, key, movieId);
	} else if(before(node->key, node->movieId, key, movieId)) {
		node->right = removeRec(node->right, key, movieId);
	} else {
		if(node->left == nullptr || node->right == nullptr) {
			OrderNode* child = (node->left != nullptr) ? node->left : node->right;
			delete node;
			return child;
		}

		OrderNode* successor = findMin(node->right);
		node->key = successor->key;
		node->movie = successor->movie;
		node->movieId = successor->movieId;
		node->right = removeMinNode(node->right);
	}

	return balance(node);
}

void OrderStatTree::remove(double key, int movieId) {
	root = removeRec(root, key, movieId);
}

Movie* OrderStatTree::atRankRec(OrderNode* node, int rank) {
	if(node == nullptr) {
		return nullptr;
	}
	int leftSize = sizeOf(node->left);
	if(rank <= leftSize) {
		return atRankRec(node->left, rank);
	}
	if(rank == leftSize + 1) {
		return node->movie;
	}
	return atRankRec(node->right, rank - leftSize - 1);
}

Movie* OrderStatTree::atRank(int rank) {
	if(rank < 1 || rank > count()) {
		return nullptr;
	}
	return atRankRec(root, rank);
}

int OrderStatTree::count() {
	return sizeOf(root);
}

int OrderStatTree::countGreaterEqual(OrderNode* node, double value) {
	if(node == nullptr) {
		return 0;
	}
	if(node->key >= value) {
		return sizeOf(node->left) + 1 + countGreaterEqual(node->right, value);
	}
	return countGreaterEqual(node->left, value);
}

int OrderStatTree::countGreaterThan(OrderNode* node, double value) {
	if(node == nullptr) {
		return 0;
	}
	if(node->key > value) {
		return sizeOf(node->left) + 1 + countGreaterThan(node->right, value);
	}
	return countGreaterThan(node->left, value);
}

int OrderStatTree::countInRange(double low, double high) {
	if(low > high) {
		return 0;
	}
	return countGreaterEqual(root, low) - countGreaterThan(root, high);
}

void OrderStatTree::printRangeRec(OrderNode* node, double low, double high, int& rank, ostream& out) {
	if(node == nullptr) {
		return;
	}
	if(node->key > high) {
		printRangeRec(node->right, low, high, rank, out);
		return;
	}
	if(node->key < low) {
		printRangeRec(node->left, low, high, rank, out);
		return;
	}

	printRangeRec(node->left, low, high, rank, out);
	out << rank << ": " << node->movie->name << " - " << keyText(node->key) << "\n";
	rank++;
	printRangeRec(node->right, low, high, rank, out);
}

void OrderStatTree::printRange(double low, double high, ostream& out) {
	int rank = countGreaterThan(root, high) + 1;
	printRangeRec(root, low, high, rank, out);
}

string OrderStatTree::keyText(double key) {
	if(metric == METRIC_VIEWS) {
		ostringstream stream;
		stream << (long long)key;
		return stream.str();
	}
	return formatDouble(key);
}

void OrderStatTree::printStructureRec(OrderNode* node, ostream& out) {
	if(node == nullptr) {
		return;
	}
	printStructureRec(node->left, out);

	out << "key=" << keyText(node->key)
		<< " id=" << node->movieId
		<< " subtree_size=" << node->subtreeSize
		<< " height=" << node->height
		<< " left=";
	if(node->left == nullptr) {
		out << "-";
	} else {
		out << keyText(node->left->key) << "(id=" << node->left->movieId << ")";
	}
	out << " right=";
	if(node->right == nullptr) {
		out << "-";
	} else {
		out << keyText(node->right->key) << "(id=" << node->right->movieId << ")";
	}
	out << "\n";

	printStructureRec(node->right, out);
}

void OrderStatTree::printStructure(ostream& out) {
	printStructureRec(root, out);
}

void OrderStatTree::destroy(OrderNode* node) {
	if(node == nullptr) {
		return;
	}
	destroy(node->left);
	destroy(node->right);
	delete node;
}

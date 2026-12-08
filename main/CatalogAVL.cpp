#include "CatalogAVL.h"
#include "TextUtils.h"

CatalogNode::CatalogNode(Movie movie) {
	this->movie = new Movie(movie);
	this->height = 1;
	this->left = nullptr;
	this->right = nullptr;
}

CatalogAVL::CatalogAVL() {
	root = nullptr;
	nodeCount = 0;
	removedMovie = nullptr;
}

CatalogAVL::~CatalogAVL() {
	destroy(root);
}

int CatalogAVL::height(CatalogNode* node) {
	return (node == nullptr) ? 0 : node->height;
}

void CatalogAVL::update(CatalogNode* node) {
	int leftHeight = height(node->left);
	int rightHeight = height(node->right);
	node->height = 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

int CatalogAVL::balanceFactor(CatalogNode* node) {
	return height(node->left) - height(node->right);
}

CatalogNode* CatalogAVL::rotateRight(CatalogNode* node) {
	CatalogNode* newRoot = node->left;
	CatalogNode* middle = newRoot->right;

	newRoot->right = node;
	node->left = middle;

	update(node);
	update(newRoot);
	return newRoot;
}

CatalogNode* CatalogAVL::rotateLeft(CatalogNode* node) {
	CatalogNode* newRoot = node->right;
	CatalogNode* middle = newRoot->left;

	newRoot->left = node;
	node->right = middle;

	update(node);
	update(newRoot);
	return newRoot;
}

CatalogNode* CatalogAVL::balance(CatalogNode* node) {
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

CatalogNode* CatalogAVL::insertRec(CatalogNode* node, Movie movie, bool& added) {
	if(node == nullptr) {
		added = true;
		return new CatalogNode(movie);
	}

	if(movie.id < node->movie->id) {
		node->left = insertRec(node->left, movie, added);
	} else if(movie.id > node->movie->id) {
		node->right = insertRec(node->right, movie, added);
	} else {
		added = false;
		return node;
	}

	return balance(node);
}

Movie* CatalogAVL::insert(Movie movie) {
	bool added = false;
	root = insertRec(root, movie, added);
	if(!added) {
		return nullptr;
	}
	nodeCount++;
	return find(movie.id);
}

CatalogNode* CatalogAVL::findMin(CatalogNode* node) {
	while(node != nullptr && node->left != nullptr) {
		node = node->left;
	}
	return node;
}

CatalogNode* CatalogAVL::removeMinNode(CatalogNode* node) {
	if(node->left == nullptr) {
		CatalogNode* right = node->right;
		// The movie pointer was copied to the parent, so only the node is deleted.
		delete node;
		return right;
	}
	node->left = removeMinNode(node->left);
	return balance(node);
}

CatalogNode* CatalogAVL::removeRec(CatalogNode* node, int id) {
	if(node == nullptr) {
		return nullptr;
	}

	if(id < node->movie->id) {
		node->left = removeRec(node->left, id);
	} else if(id > node->movie->id) {
		node->right = removeRec(node->right, id);
	} else {
		removedMovie = node->movie;

		if(node->left == nullptr || node->right == nullptr) {
			CatalogNode* child = (node->left != nullptr) ? node->left : node->right;
			delete node;
			return child;
		}

		// Two children: move the successor's movie pointer here, then unlink
		// its old node. Movie addresses stay stable for other structures.
		CatalogNode* successor = findMin(node->right);
		node->movie = successor->movie;
		node->right = removeMinNode(node->right);
	}

	return balance(node);
}

Movie* CatalogAVL::remove(int id) {
	removedMovie = nullptr;
	root = removeRec(root, id);
	if(removedMovie != nullptr) {
		nodeCount--;
	}
	return removedMovie;
}

CatalogNode* CatalogAVL::findRec(CatalogNode* node, int id) {
	while(node != nullptr) {
		if(id < node->movie->id) {
			node = node->left;
		} else if(id > node->movie->id) {
			node = node->right;
		} else {
			return node;
		}
	}
	return nullptr;
}

Movie* CatalogAVL::find(int id) {
	CatalogNode* node = findRec(root, id);
	return (node == nullptr) ? nullptr : node->movie;
}

bool CatalogAVL::exists(int id) {
	return findRec(root, id) != nullptr;
}

int CatalogAVL::size() {
	return nodeCount;
}

void CatalogAVL::collectRec(CatalogNode* node, Movie** output, int& index) {
	if(node == nullptr) {
		return;
	}
	collectRec(node->left, output, index);
	output[index] = node->movie;
	index++;
	collectRec(node->right, output, index);
}

void CatalogAVL::collectInOrder(Movie** output, int& index) {
	index = 0;
	collectRec(root, output, index);
}

void CatalogAVL::printSortedRec(CatalogNode* node, ostream& out) {
	if(node == nullptr) {
		return;
	}
	printSortedRec(node->left, out);
	out << node->movie->id << ": " << node->movie->name
		<< " (" << node->movie->year << ") - "
		<< formatDouble(node->movie->rating) << "\n";
	printSortedRec(node->right, out);
}

void CatalogAVL::printSorted(ostream& out) {
	printSortedRec(root, out);
}

void CatalogAVL::printStructureRec(CatalogNode* node, ostream& out) {
	if(node == nullptr) {
		return;
	}
	printStructureRec(node->left, out);
	out << "id=" << node->movie->id
		<< " name=" << node->movie->name
		<< " year=" << node->movie->year
		<< " rating=" << formatDouble(node->movie->rating)
		<< " views=" << node->movie->views
		<< " height=" << node->height
		<< " left=" << (node->left == nullptr ? string("-") : formatInt(node->left->movie->id))
		<< " right=" << (node->right == nullptr ? string("-") : formatInt(node->right->movie->id))
		<< "\n";
	printStructureRec(node->right, out);
}

void CatalogAVL::printStructure(ostream& out) {
	printStructureRec(root, out);
}

void CatalogAVL::destroy(CatalogNode* node) {
	if(node == nullptr) {
		return;
	}
	destroy(node->left);
	destroy(node->right);
	delete node->movie;
	delete node;
}

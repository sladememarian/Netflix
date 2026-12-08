#ifndef ORDERSTAVL_H
#define ORDERSTAVL_H

#include<iostream>
#include"Models.h"
using namespace std;

class OrderNode {
	public:
		double key;
		Movie* movie;
		int movieId;
		int height;
		int subtreeSize;
		OrderNode* left;
		OrderNode* right;

		OrderNode(double key, Movie* movie);
};

// Augmented AVL tree ordered by metric descending, then id ascending.
// Each node keeps subtreeSize so rank queries run in O(log n).
class OrderStatTree {
	public:
		OrderNode* root;
		int metric;

		OrderStatTree(int metric);
		~OrderStatTree();

		void insert(Movie* movie);
		void remove(double key, int movieId);
		Movie* atRank(int rank);
		int count();
		int countInRange(double low, double high);
		void printRange(double low, double high, ostream& out);
		void printStructure(ostream& out);

	private:
		double keyOf(Movie* movie);
		bool before(double key1, int id1, double key2, int id2);

		int height(OrderNode* node);
		int sizeOf(OrderNode* node);
		void update(OrderNode* node);
		int balanceFactor(OrderNode* node);
		OrderNode* rotateLeft(OrderNode* node);
		OrderNode* rotateRight(OrderNode* node);
		OrderNode* balance(OrderNode* node);

		OrderNode* insertRec(OrderNode* node, Movie* movie);
		OrderNode* removeRec(OrderNode* node, double key, int movieId);
		OrderNode* removeMinNode(OrderNode* node);
		OrderNode* findMin(OrderNode* node);

		Movie* atRankRec(OrderNode* node, int rank);
		int countGreaterEqual(OrderNode* node, double value);
		int countGreaterThan(OrderNode* node, double value);
		void printRangeRec(OrderNode* node, double low, double high, int& rank, ostream& out);
		void printStructureRec(OrderNode* node, ostream& out);
		string keyText(double key);
		void destroy(OrderNode* node);
};

#endif

#ifndef CATALOGAVL_H
#define CATALOGAVL_H

#include<iostream>
#include"Models.h"
using namespace std;

class CatalogNode {
	public:
		Movie* movie;
		int height;
		CatalogNode* left;
		CatalogNode* right;

		CatalogNode(Movie movie);
};

// AVL tree keyed by movie id. It also owns the Movie objects.
class CatalogAVL {
	public:
		CatalogNode* root;
		int nodeCount;

		CatalogAVL();
		~CatalogAVL();

		// Returns the stored movie, or nullptr if the id already exists.
		Movie* insert(Movie movie);
		// Returns the removed movie (caller owns it), or nullptr.
		Movie* remove(int id);
		Movie* find(int id);
		bool exists(int id);
		int size();

		void collectInOrder(Movie** output, int& index);
		void printSorted(ostream& out);
		void printStructure(ostream& out);

	private:
		Movie* removedMovie;

		int height(CatalogNode* node);
		void update(CatalogNode* node);
		int balanceFactor(CatalogNode* node);
		CatalogNode* rotateLeft(CatalogNode* node);
		CatalogNode* rotateRight(CatalogNode* node);
		CatalogNode* balance(CatalogNode* node);
		CatalogNode* insertRec(CatalogNode* node, Movie movie, bool& added);
		CatalogNode* removeRec(CatalogNode* node, int id);
		CatalogNode* removeMinNode(CatalogNode* node);
		CatalogNode* findMin(CatalogNode* node);
		CatalogNode* findRec(CatalogNode* node, int id);
		void collectRec(CatalogNode* node, Movie** output, int& index);
		void printSortedRec(CatalogNode* node, ostream& out);
		void printStructureRec(CatalogNode* node, ostream& out);
		void destroy(CatalogNode* node);
};

#endif

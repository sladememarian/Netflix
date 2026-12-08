#ifndef NETFLIXSYSTEM_H
#define NETFLIXSYSTEM_H

#include<iostream>
#include"CatalogAVL.h"
#include"OrderStatAVL.h"
#include"User.h"
using namespace std;

class NetflixSystem {
	public:
		CatalogAVL catalog;
		OrderStatTree ratingTree;
		OrderStatTree viewsTree;
		User* users[10001];
		ostream& out;

		NetflixSystem(ostream& out);
		~NetflixSystem();

		void processLine(const string& line);

	private:
		void addUser(string words[], int count);
		void addMovie(string words[], int count);
		void deleteMovie(string words[], int count);
		void findMovie(string words[], int count);
		void topKMovies(string words[], int count);
		void watchMovie(string words[], int count);
		void undoWatch(string words[], int count);
		void printHistory(string words[], int count);
		void sortMovies(string words[], int count);
		void movieAtRank(string words[], int count);
		void countInRange(string words[], int count);
		void printStructures();
		void help();

		User* getUser(int id);
		int metricIndex(const string& name);
		int fieldIndex(const string& name);
		string metricText(Movie* movie, int metric);
		string fieldText(Movie* movie, int field);
		void printMovie(Movie* movie);
		void printUserHistory(User* user);
};

#endif

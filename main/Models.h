#ifndef MODELS_H
#define MODELS_H

#include<string>
using namespace std;

// Metric identifiers used by TopK and the order-statistics trees.
enum Metric {
	METRIC_RATING,
	METRIC_VIEWS
};

// Sort fields accepted by SortMovies.
enum SortField {
	FIELD_RATING,
	FIELD_VIEWS,
	FIELD_YEAR
};

struct Movie {
	int id;
	string name;
	string category;
	int year;
	double rating;
	int views;

	Movie() {
		id = 0;
		year = 0;
		rating = 0;
		views = 0;
	}

	Movie(int id, string name, string category, int year, double rating) {
		this->id = id;
		this->name = name;
		this->category = category;
		this->year = year;
		this->rating = rating;
		this->views = 0;
	}
};

inline double metricValue(Movie* movie, int metric) {
	if(metric == METRIC_RATING) {
		return movie->rating;
	}
	return (double)movie->views;
}

#endif

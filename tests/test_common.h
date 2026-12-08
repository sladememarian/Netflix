#ifndef TEST_COMMON_H
#define TEST_COMMON_H

#include<iostream>
#include<string>
using namespace std;

static int testFailures = 0;

#define CHECK(condition) \
	do { \
		if(!(condition)) { \
			testFailures++; \
			cout << "FAIL " << __FILE__ << ":" << __LINE__ << " -> " #condition "\n"; \
		} \
	} while(0)

#define CHECK_EQ(actual, expected) \
	do { \
		if(!((actual) == (expected))) { \
			testFailures++; \
			cout << "FAIL " << __FILE__ << ":" << __LINE__ \
				<< " -> " #actual " != " #expected "\n"; \
		} \
	} while(0)

inline int finishTests(const string& name) {
	if(testFailures == 0) {
		cout << name << ": all tests passed\n";
		return 0;
	}
	cout << name << ": " << testFailures << " failure(s)\n";
	return 1;
}

#endif

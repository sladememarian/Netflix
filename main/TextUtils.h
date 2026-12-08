#ifndef TEXTUTILS_H
#define TEXTUTILS_H

#include<string>
using namespace std;

// Splits a line by whitespace into a fixed array (no STL containers).
void splitWords(const string& line, string words[], int& count, int maxWords);

// Joins words[from..to] with spaces, used for movie/user names.
string joinWords(string words[], int from, int to);

// Formats numbers the same way the samples do (8.8, 7.5, ...).
string formatDouble(double value);
string formatInt(int value);

bool parseInt(const string& text, int& value);
bool parseDouble(const string& text, double& value);

#endif

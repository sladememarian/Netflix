#include "TextUtils.h"

#include<sstream>

void splitWords(const string& line, string words[], int& count, int maxWords) {
	count = 0;
	istringstream stream(line);
	string token;
	while(stream >> token && count < maxWords) {
		words[count] = token;
		count++;
	}
}

string joinWords(string words[], int from, int to) {
	string result = "";
	for(int i = from; i <= to; i++) {
		if(i > from) {
			result += " ";
		}
		result += words[i];
	}
	return result;
}

string formatDouble(double value) {
	ostringstream stream;
	stream << value;
	return stream.str();
}

string formatInt(int value) {
	ostringstream stream;
	stream << value;
	return stream.str();
}

bool parseInt(const string& text, int& value) {
	istringstream stream(text);
	stream >> value;
	return !stream.fail();
}

bool parseDouble(const string& text, double& value) {
	istringstream stream(text);
	stream >> value;
	return !stream.fail();
}

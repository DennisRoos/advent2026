#include <iostream>
#include <algorithm>    
#include <cmath>     
#include <fstream>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <regex>
#include <map>
#include <string>
#include <sstream>

using namespace std;

struct Object {
	int number;
	int x;
	int y;
	bool found;
	string name;
};

enum Type {
	At,
	From,
	Between,
};

struct Instr {
	string name;
	Type type;
	int x_offset;
	int y_offset;
	string other1;
	string other2;
};

map<string, Object> objects = {};
vector<Instr> instructions;
int object_number;

vector<vector<float>> X;
vector<vector<float>> Y;


void make_fresh_object(string name) {
	if (objects.count(name) == 0) {
		Object o = Object();
		o.name = name;
		o.found = false;
		o.number = object_number;
		object_number++;
		objects[name] = o;
	}
}

void Matrix2(int height, int width) {
	for (int j = 1; j <= height; j++) {
		for (int i = 1; i <= height; i++) {
			if (i != j) {
				float b = X[i][j] / X[j][j];
				for (int k = 1; k <= width; k++) {
					X[i][k] = X[i][k] - b * X[j][k];
				}
			}
		}
	}
}

float find_coordinate(vector<vector<float>>& a, string name){
	int object_num = objects[name].number;
	for (int i = 0; i < instructions.size(); i++) {
		if (a[i][object_num] != 0) {
			return a[i][object_number] / a[i][object_num];
		}
	}
}


void gauss(vector<vector<float>> & a, int height, int width) {
	const double EPS = 1e-9;

	for (int col = 0, row = 0; col < width && row < height; ++col) {
		int sel = row;
		for (int i = row; i < height; ++i)
			if (abs(a[i][col]) > abs(a[sel][col]))
				sel = i;
		if (abs(a[sel][col]) < EPS)
			continue;
		for (int i = col; i <= width; ++i)
			swap(a[sel][i], a[row][i]);

		for (int i = 0; i < height; ++i)
			if (i != row) {
				double c = a[i][col] / a[row][col];
				for (int j = col; j <= width; ++j)
					a[i][j] -= a[row][j] * c;
			}
		++row;
	}
}

void add_vector() {
	vector<float> v;
	v.resize(900, 0);
	X.push_back(v);
	vector<float> w;
	w.resize(900, 0);
	Y.push_back(w);
}

int main(int argc, char* argv[]) {
	ifstream infile;
	infile.open("data.txt");
	long long answer1 = 0;
	long long answer2 = 0;
	if (infile.is_open())
	{
		regex at("([A-Z]+) is at (\\d+),(\\d+)");
		regex from("([A-Z]+) is (.\\d+),(.\\d+) from ([A-Z]+)");
		regex between("([A-Z]+) is between ([A-Z]+) and ([A-Z]+)");
		smatch match;
		string s;
		object_number = 0;
		while (getline(infile, s)) {
			string name;
			if (regex_search(s, match, at) == true) {
				name = match.str(1);
				int x = stoi(match.str(2));
				int y = stoi(match.str(3));
				Instr i = Instr();
				make_fresh_object(name);
				i.name = name;
				i.x_offset = x;
				i.y_offset = y;
				instructions.push_back(i);
			}
			else if (regex_search(s, match, from) == true) {
				name = match.str(1);
				int x = stoi(match.str(2));
				int y = stoi(match.str(3));
				string name2 = match.str(4);
				Instr i = Instr();
				i.name = name;
				i.x_offset = x;
				i.y_offset = y;
				i.type = From;
				i.other1 = name2;
				make_fresh_object(name);
				instructions.push_back(i);
				make_fresh_object(name2);
			}
			else if (regex_search(s, match, between) == true) {
				name = match.str(1);
				string name2 = match.str(2);
				string name3 = match.str(3);
				Instr i = Instr();
				i.name = name;
				i.type = Between;
				i.other1 = name2;
				i.other2 = name3;
				instructions.push_back(i);
				make_fresh_object(name);
				make_fresh_object(name2);
				make_fresh_object(name3);
			}
		}
		cout << object_number + 1 << " objects, and " << instructions.size() << " instructions!" << endl;
		for (int i = 0; i < 820; i++) {
			add_vector();
		}

		for (int i = 0; i < instructions.size(); i++) {
			Instr inst = instructions[i];
			int object_num = objects[inst.name].number;
			if (inst.type == At) {
				X[i][object_num] = 1;
				X[i][object_number] = inst.x_offset;

				Y[i][object_num] = 1;
				Y[i][object_number] = inst.y_offset;
			}
			else if (inst.type == From) {
				X[i][object_num] = 1;
				X[i][object_number] = inst.x_offset;
				int other_number = objects[inst.other1].number;
				X[i][other_number] = -1;

				Y[i][object_num] = 1;
				Y[i][object_number] = inst.y_offset;
				Y[i][other_number] = -1;
			}
			else {
				X[i][object_num] = 2;
				X[i][object_number] = 0;
				int other_number1 = objects[inst.other1].number;
				int other_number2 = objects[inst.other2].number;
				X[i][other_number1] = -1;
				X[i][other_number2] = -1;

				Y[i][object_num] = 2;
				Y[i][object_number] = 0;
				Y[i][other_number1] = -1;
				Y[i][other_number2] = -1;
			}
		}


		gauss(X, instructions.size(), object_number + 1);
		cout << "Finished Gauss-Jordan elimination for x coordinates" << endl;
		gauss(Y, instructions.size(), object_number + 1);
		cout << "Finished Gauss-Jordan elimination for y coordinates" << endl;


		cout << "Final answer for part 1 is " << find_coordinate(X, "SHOVEL") << "," << find_coordinate(Y, "SHOVEL") << "\n";
		cout << "Final answer for part 2 is " << find_coordinate(X, "X") << "," << find_coordinate(Y, "X") << "\n";
	}

	else {
		cout << "can't find file?\n";
	}
}

#include <iostream>
#include <algorithm>    
#include <cmath>     
#include <fstream>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <map>
#include <string>
#include <sstream>

using namespace std;

char Grid[150][150];
int gridsize;
int followed_x;
int followed_y;

long long price(long long x, long long y, char c) {
	long long base_time = 0;
	if (c == '#' || c == '.') {
		return 0;
	}
	if (c == '|') {
		base_time = 2;
	}
	else if (c == '-') {
		base_time = 3;
	}
	else if (c == 'F') {
		base_time = 5;
	}
	else if (c == '7') {
		base_time = 7;
	}
	else if (c == 'L') {
		base_time = 11;
	}
	else if (c == 'J') {
		base_time = 13;
	}
	else {
		cout << "Impossible character in price " << c << endl;
		exit(0);
	}
	long long position_factor = 1 + x + (1000 * y);
	return base_time * position_factor;
}

long long calculate_price() {
	long long answer = 0;
	for (long long x = 1; x < gridsize; x++) {
		for (long long y = 1; y < gridsize; y++) {
			answer += price(x - 1, y - 1, Grid[x][y]);
		}
	}
	return answer;
}

bool deduce(long long x, long long y) {
	int obstructions = 0;
	int connections = 0;
	bool obstr_N = false;
	bool obstr_W = false;
	bool obstr_E = false;
	bool obstr_S = false;
	bool conn_N = false;
	bool conn_W = false;
	bool conn_E = false;
	bool conn_S = false;

	char N = Grid[x - 1][y];
	if (N == '#' || N == 'L' || N == 'J' || N == '-') {
		obstructions++;
		obstr_N = true;
	}
	else if (N == 'F' || N == '7' || N == '|') {
		connections++;
		conn_N = true;
	}

	char S = Grid[x + 1][y];
	if (S == '#' || S == '7' || S == 'F' || S == '-') {
		obstructions++;
		obstr_S = true;
	}
	else if (S == 'L' || S == 'J' || S == '|') {
		connections++;
		conn_S = true;
	}

	char W = Grid[x][y - 1];
	if (W == '#' || W == '7' || W == 'J' || W == '|') {
		obstructions++;
		obstr_W = true;
	}
	else if (W == 'F' || W == 'L' || W == '-') {
		connections++;
		conn_W = true;
	}

	char E = Grid[x][y + 1];
	if (E == '#' || E == 'L' || E == 'F' || E == '|') {
		obstructions++;
		obstr_E = true;
	}
	else if (E == '7' || E == 'J' || E == '-') {
		connections++;
		conn_E = true;
	}

	if (obstructions == 2) {
		if (obstr_N && obstr_E) {
			Grid[x][y] = '7';
		}
		else if (obstr_N && obstr_W) {
			Grid[x][y] = 'F';
		}
		else if (obstr_N && obstr_S) {
			Grid[x][y] = '-';
		}
		else if (obstr_E && obstr_W) {
			Grid[x][y] = '|';
		}
		else if (obstr_S && obstr_W) {
			Grid[x][y] = 'L';
		}
		else if (obstr_S && obstr_E) {
			Grid[x][y] = 'J';
		}
		return true;
	}
	if (connections == 2) {
		if (conn_N && conn_E) {
			Grid[x][y] = 'L';
		}
		else if (conn_N && conn_W) {
			Grid[x][y] = 'J';
		}
		else if (conn_N && conn_S) {
			Grid[x][y] = '|';
		}
		else if (conn_E && conn_W) {
			Grid[x][y] = '-';
		}
		else if (conn_S && conn_W) {
			Grid[x][y] = '7';
		}
		else if (conn_S && conn_E) {
			Grid[x][y] = 'F';
		}
		return true;
	}
	return false;
}

void deduce_until_no_change() {
	bool change = true;
	while (change) {
		change = false;
		for (long long x = 1; x < gridsize; x++) {
			for (long long y = 1; y < gridsize; y++) {
				if (Grid[x][y] == '.') {
					if (deduce(x, y)) {
						change = true;
					}
				}
			}
		}
	}
}

void follow_path(int x, int y, int d) {

	char c = Grid[x][y];
	while (c != '.') {

		if (c == '#') {
			cout << "Ran into wall while following path!" << endl;
			exit(0);
		}

		if (
			(d == 0 && c == '|')
			|| (d == 1 && c == 'J')
			|| (d == 3 && c == 'L')
			) { // move north
			x--; 
			d = 0;
		}
		if (
			(d == 0 && c == 'F')
			|| (d == 1 && c == '-')
			|| (d == 2 && c == 'L')
			) { // move east
			y++;
			d = 1;
		}
		if (
			(d == 1 && c == '7')
			|| (d == 2 && c == '|')
			|| (d == 3 && c == 'F')
			) { // move south
			x++;
			d = 2;
		}
		if (
			(d == 0 && c == '7')
			|| (d == 2 && c == 'J')
			|| (d == 3 && c == '-')
			) { // move west
			y--;
			d = 3;
		}

		c = Grid[x][y];
	}
	followed_x = x;
	followed_y = y;
	return;
}

bool try_circuit(int x, int y) {
	int obstructions = 0;
	int connections = 0;
	bool obstr_N = false;
	bool obstr_W = false;
	bool obstr_E = false;
	bool obstr_S = false;
	bool conn_N = false;
	bool conn_W = false;
	bool conn_E = false;
	bool conn_S = false;

	char N = Grid[x - 1][y];
	if (N == '#' || N == 'L' || N == 'J' || N == '-') {
		obstructions++;
		obstr_N = true;
	}
	else if (N == 'F' || N == '7' || N == '|') {
		connections++;
		conn_N = true;
	}

	char S = Grid[x + 1][y];
	if (S == '#' || S == '7' || S == 'F' || S == '-') {
		obstructions++;
		obstr_S = true;
	}
	else if (S == 'L' || S == 'J' || S == '|') {
		connections++;
		conn_S = true;
	}

	char W = Grid[x][y - 1];
	if (W == '#' || W == '7' || W == 'J' || W == '|') {
		obstructions++;
		obstr_W = true;
	}
	else if (W == 'F' || W == 'L' || W == '-') {
		connections++;
		conn_W = true;
	}

	char E = Grid[x][y + 1];
	if (E == '#' || E == 'L' || E == 'F' || E == '|') {
		obstructions++;
		obstr_E = true;
	}
	else if (E == '7' || E == 'J' || E == '-') {
		connections++;
		conn_E = true;
	}


	if (connections != 1 || obstructions != 1) {
		return false; 
	}
	// cell has one connection and one obstruction

	// follow the connected path to its end
	if (conn_N) {
		follow_path(x - 1, y, 0);
	}
	else if (conn_E) {
		follow_path(x, y + 1, 1);
	}
	else if (conn_S) {
		follow_path(x + 1, y, 2);
	}
	else if (conn_W) {
		follow_path(x, y - 1, 3);
	}

	/* 
	We follow the connected path to its endpoint. We know there is an endpoint because it started at the . on this cell.
	If the path ends next to this cell, that cell is obstructed (linking to it would lead to a (not all-encompassing) loop)
	After all, this function can only be called if multiple . still exist (otherwise deduce would have filled them in). Therefore a loop
	would not be completed by this circuit. 

	For example, let's say we call this function for the top-leftmost . in this grid:

	####
	F..7
	L..|
	-7|L

	the path leads to the cell below, next to the L. Connecting them would lead to a small loop:
	F7
	LJ
	This can't be, so this cell must be connected to the right:

	####
	F-.7
	L..|
	-7|L

	Then deduce() can fill in the rest of this part. 
	*/
	if (followed_x == x) {
		if (followed_y == y + 1) {  // path ends east
			obstructions++;
			obstr_E = true;
		}
		else if (followed_y == y - 1) {  // path ends west
			obstructions++;
			obstr_W = true;
		}
	}
	else if (followed_y == y) {
		if (followed_x == x + 1) {  // path ends south
			obstructions++;
			obstr_S = true;
		}
		else if (followed_x == x - 1) {  // path ends north
			obstructions++;
			obstr_N = true;
		}
	}
	
	if (obstructions != 2) {
		return false;
	}

	if (obstr_N && obstr_E) {
		Grid[x][y] = '7';
	}
	else if (obstr_N && obstr_W) {
		Grid[x][y] = 'F';
	}
	else if (obstr_N && obstr_S) {
		Grid[x][y] = '-';
	}
	else if (obstr_E && obstr_W) {
		Grid[x][y] = '|';
	}
	else if (obstr_S && obstr_W) {
		Grid[x][y] = 'L';
	}
	else if (obstr_S && obstr_E) {
		Grid[x][y] = 'J';
	}
	return true;
}


void fill_circuit() {
	bool change = true;
	while (change) {
		change = false;
		for (int x = 1; x < gridsize; x++) {
			for (int y = 1; y < gridsize; y++) {
				if (Grid[x][y] == '.') {
					bool result = try_circuit(x, y);
					if (result) {
						change = true;
						deduce_until_no_change();
					}
				}
			}
		}
	}
}

int main(int argc, char* argv[]) {
	ifstream infile;
	infile.open("data.txt");
	long long answer1 = 0;
	long long answer2 = 0;

	if (infile.is_open())
	{

		string s;
		gridsize = 1;
		while (infile >> s) {
			for (int y = 0; y < s.size(); y++) {
				Grid[gridsize][y + 1] = s[y];
			}
			gridsize++;
		}
		for (int x = 0; x <= gridsize; x++) {
			Grid[x][0] = '#';
			Grid[0][x] = '#';
			Grid[x][gridsize] = '#';
			Grid[gridsize][x] = '#';
		}
		deduce_until_no_change();
		answer1 = calculate_price();
		cout << "Final answer for part 1 is " << answer1 << "\n";

		fill_circuit();
		answer2 = calculate_price();
		
		
		cout << "Final answer for part 2 is " << answer2 << "\n";
	}

	else {
		cout << "can't find file?\n";
	}
}

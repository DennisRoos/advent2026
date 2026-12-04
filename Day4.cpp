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


bool solve_at_length(int length, string barcode) {
	/*In a solution of length l, for each i from 1...l the positions at indexes i, i+l, i+2l... 
	must be the same (excluding ?s). This function checks if this condition applies. 	
	*/
	for (int i = 0; i < length; i++) {
		int p = i;
		char color = '?';
		while (p < barcode.size()) {
			if (barcode[p] != '?') {
				if (color == '?') {
					color = barcode[p];  // first non-? we encounter, that's the color that must repeat this loop.
				}
				else if (color != barcode[p]) {
					return false;
				}
			}
			p += length;
		}
	}
}

int solve(string barcode) {
	int length = 1;
	while (true) {
		if (solve_at_length(length, barcode)) {
			return length;
		}
		length++;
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
		string full_barcode = "";
		while (infile >> s) {
			answer1 += solve(s);
			full_barcode += s;
		}
		cout << "Final answer for part 1 is " << answer1 << "\n";
		answer2 = solve(full_barcode);
		cout << "Final answer for part 2 is " << answer2 << "\n";
	}

	else {
		cout << "can't find file?\n";
	}
}

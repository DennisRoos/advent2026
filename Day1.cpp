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

struct ID {
	int count;
	int id;
};


bool sort_counts(ID i, ID j) {
	bool b = i.count > j.count;
	return b;
}

int main(int argc, char* argv[]) {
	ifstream infile;
	infile.open("data.txt");
	long long answer1 = 0;
	long long answer2 = 0;

	ID A[1000];
	for (int i = 0; i < 1000; i++) {
		ID a;
		a.count = 0;
		a.id = i;
		A[i] = a;
	}

	if (infile.is_open())
	{
		int n;
		while (infile >> n) {
			A[n].count++;
		}
		int m = sizeof(A) / sizeof(A[0]);
		sort(A, A + m, sort_counts);

		answer1 = A[0].id * A[1].id * A[2].id;
		for (int i = 0; i < 1000; i++) {
			if (A[i].count == 0) {
				A[i].count = 1000;
			}
		}
		sort(A, A + m, sort_counts);
		answer2 = A[997].id * A[998].id * A[999].id;

		cout << "Final answer for part 1 is " << answer1 << "\n";
		cout << "Final answer for part 2 is " << answer2 << "\n";
	}

	else {
		cout << "can't find file?\n";
	}
}

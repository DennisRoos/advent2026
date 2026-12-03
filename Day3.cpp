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

char A[150][150];

int main(int argc, char* argv[]) {
	ifstream infile;
	infile.open("data.txt");
	long long answer1 = 0;
	long long answer2 = 0;

	if (infile.is_open())
	{
		int width;
		int height = 0;
		string s;
		while (infile >> s) {
			width = s.size();
			for (int i = 0; i < width; i++) {
				A[height][i] = s[i];
			}
			height++;
		}
		cout << "dimensions are " << width << " x " << height << endl;

		/*
		for (int x = 0; x < height; x++) {
			for (int y = 0; y < width; y++) {
				cout << A[x][y];
			}
			cout << endl;
		}*/

		for (int x = 0; x < height - 1; x++) {
			for (int y = 0; y < width - 1; y++) {
				if (A[x][y] == '#') {
					for (int z = y + 1; z < width; z++) {
						if (A[x][z] == '#') {
							int side = z - y;
							if (x + side < height) {
								if (A[x + side][y] == '#' && A[x + side][z] == '#') {
									answer1++;
									answer2++;
								}
							}
						}
					}
				}
			}
		}


		for (int x = 0; x < height - 1; x++) {
			for (int y = 0; y < width - 1; y++) {
				if (A[x][y] == '#') {
					for (int w = x + 1; w < height; w++) {
						for (int z = y + 1; z < width; z++) {
							if (A[w][z] == '#') {
								int width_diff = z - y;
								int height_diff = w - x;
								if (x + width_diff + height_diff < height && y - height_diff >= 0) {
									if (A[x + width_diff][y - height_diff] == '#' && A[x + width_diff + height_diff][z - height_diff] == '#') {
										answer2++;
									}
								}
							}
						}
					}
				}
			}
		}

		cout << "Final answer for part 1 is " << answer1 << "\n";
		cout << "Final answer for part 2 is " << answer2 << "\n";
	}

	else {
		cout << "can't find file?\n";
	}
}

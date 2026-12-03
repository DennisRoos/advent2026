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

int distances[6][6] = {
	{6, 1, 2, 3, 4, 5},
	{5, 6, 1, 2, 3, 4},
	{4, 5, 6, 1, 2, 3},
	{3, 4, 5, 6, 1, 2},
	{2, 3, 4, 5, 6, 1},
	{1, 2, 3, 4, 5, 6}
};

int counts[6];

long long move_robot(string moves) {
	long long answer = 0;
	int position = 0;
	int move;
	for (int i = 0; i < moves.size(); i++) {
		char new_pos = moves[i];
		if (new_pos == 'r') {
			move = 0;
		}
		else if (new_pos == 'o') {
			move = 1;
		}
		else if (new_pos == 'y') {
			move = 2;
		}
		else if (new_pos == 'g') {
			move = 3;
		}
		else if (new_pos == 'b') {
			move = 4;
		}
		else if (new_pos == 'v') {
			move = 5;
		}
		//cout << "Moved from " << position << " to " << move << " with distance " << distances[position][move] << endl;
		answer += distances[position][move];
		position = move;
		counts[move]++;
	}
	return answer;
}

int main(int argc, char* argv[]) {
	ifstream infile;
	infile.open("data.txt");
	long long answer1 = 0;
	long long answer2 = 0;

	if (infile.is_open())
	{
		string moves;
		infile >> moves;

		int position = 0;
		int move;

		for (int i = 0; i < 6; i++) {
			counts[i] = 0;
		}

		answer1 = move_robot(moves);

		string sorted_moves = string(counts[0], 'r') + string(counts[5], 'v') + string(counts[4], 'b') + string(counts[3], 'g') + string(counts[2], 'y') + string(counts[1], 'o');
		answer2 = move_robot(sorted_moves);
		cout << "Final answer for part 1 is " << answer1 << "\n";
		cout << "Final answer for part 2 is " << answer2 << "\n";
	}

	else {
		cout << "can't find file?\n";
	}
}

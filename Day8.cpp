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

int Grid[50][50];

struct Light {
	int id;
	int num_neighbors;
	int x;
	int y;
	vector<Light*> neighbors;
	bool placed;
};

Light* lights[2050];
int grid_size; // length of one edge of the grid



void place_light(Light* l, int x, int y) {
	l->x = x;
	l->y = y;
	l->placed = true;
	Grid[x][y] = l->id;
}

Light* find_unplaced_neighbor(Light* l, int expected_placed_neighbors, int max_neighbors) {
	for (int i = 0; i < l->num_neighbors; i++) {
		Light* n = l->neighbors[i];
		int placed_neighbors = 0;
		for (int j = 0; j < n->num_neighbors; j++) {
			if (n->neighbors[j]->placed) {
				placed_neighbors++;
			}
		}

		if (n->placed == false && placed_neighbors == expected_placed_neighbors && n->num_neighbors <= max_neighbors) {
			return l->neighbors[i];
		}
	}
	cout << "Didn't find unplaced neighbor for " << l->id << endl;
	exit(0); // shouldn't happen
}

void fill_row(int x, int middle_size, int end_size, int expected_placed_neighbors, int max_expected_neighbors) {
	int y = 1;
	Light* current = lights[Grid[x][0]];
	Light* next = find_unplaced_neighbor(current, expected_placed_neighbors, max_expected_neighbors);
	while (next->num_neighbors != end_size) {
		place_light(next, x, y);
		next = find_unplaced_neighbor(next, expected_placed_neighbors, max_expected_neighbors);
		y++;
	}
	place_light(next, x, y);
	y++;
	grid_size = y;
}

Light* find_or_add_light(int id) {
	if (lights[id] == NULL) {
		Light* l = new Light;
		l->id = id;
		l->num_neighbors = 0;
		l->placed = false;
		lights[id] = l;
	}
	return lights[id];
}

void add_connection(int id_a, int id_b) {
	Light* a = find_or_add_light(id_a);
	Light* b = find_or_add_light(id_b);
	a->num_neighbors++;
	a->neighbors.push_back(b);
	b->num_neighbors++;
	b->neighbors.push_back(a);
}

int try_orientation_x(int x1, int x2, int x3, int x2026) {
	int diff1 = x1 - 47;
	int diff2 = x2 - 29;
	int diff3 = x3 - 56;
	if (diff1 == diff2 && diff1 == diff3) {
		return x2026 + 47 - x1;
	}
	return 0;
}


int try_orientation_y(int y1, int y2, int y3, int y2026) {
	int diff1 = y1 - 30;
	int diff2 = y2 - 59;
	int diff3 = y3 - 35;
	if (diff1 == diff2 && diff1 == diff3) {
		return y2026 + 30 - y1;
	}
	return 0;
}


int main(int argc, char* argv[]) {
	ifstream infile;
	infile.open("data.txt");
	long long answer1 = 0;
	long long answer2 = 0;

	if (infile.is_open())
	{
		string seed;
		long long start;
		long long length;
		string s;
		infile >> s;
		infile >> seed;
		infile >> s;
		infile >> s;
		infile >> start;
		infile >> s;
		infile >> s;
		infile >> length;

		long long step = 1;
		long long seed_length = seed.size();
		long long last_step = 0;
		long long part2_start_index = start + 100000000000000;
		while(seed_length < part2_start_index + length) {
			last_step++;
			seed_length += last_step;
		}
		cout << "After step " << last_step << " the string length is " << seed_length << endl;

		while (seed.size() <= 2 * last_step) {
			string sub = seed.substr(step - 1, step);
			reverse(sub.begin(), sub.end());
			seed += sub;
			step++;
		}
		step--;
		cout << "Needed seed length achieved after " << step << " steps" << endl;

		string answer1_str = seed.substr(start - 1, length);
		cout << "Final answer for part 1 is " << answer1_str << "\n";

		//cout << seed.size();
		string last_str = seed.substr(last_step - 1, last_step);
		reverse(last_str.begin(), last_str.end());
		long long start_last_str = seed_length - last_step;  //index where last_str would start in the full-length seed.


		string answer2_str = last_str.substr((part2_start_index - start_last_str) - 1, length);
		cout << "Final answer for part 2 is " << answer2_str << "\n";
	}

	else {
		cout << "can't find file?\n";
	}
}

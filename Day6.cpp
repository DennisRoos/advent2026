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
	vector<Light*> neighbors;
	bool placed;
};

Light* lights[2050];
int grid_size; // length of one edge of the grid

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
		Grid[x][y] = next->id;
		next->placed = true;
		next = find_unplaced_neighbor(next, expected_placed_neighbors, max_expected_neighbors);
		y++;
	}
	Grid[x][y] = next->id;
	next->placed = true;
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

void print_coordinate(int id) {
	for (int x = 0; x < grid_size; x++) {
		for (int y = 0; y < grid_size; y++) {
			if (Grid[x][y] == id) {
				cout << id << " is at " << x << "," << y << endl;
				return;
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
		for (int i = 0; i < 50; i++) {
			for (int j = 0; j < 50; j++) {
				Grid[i][j] = -1;
			}
		}
		for (int i = 0; i < 2050; i++) {
			lights[i] = NULL;
		}

		string s;
		while (infile >> s) {
			replace(s.begin(), s.end(), '-', ' ');
			replace(s.begin(), s.end(), ',', ' ');
			stringstream ss(s);
			string start;
			ss >> start;
			int start_id = stoi(start);
			string target;
			while (ss >> target) {
				int target_id = stoi(target);
				add_connection(start_id, target_id);
			}
		}

		int topleft_id;
		for (int i = 0; i < 2000; i++) { // Grab the first light with two neighbors to be the topleft corner of the grid
			if (lights[i] != NULL && lights[i]->num_neighbors == 2) {
				topleft_id = i;
				break;
			}
		}
		Grid[0][0] = topleft_id;
		lights[topleft_id]->placed = true;

		fill_row(0, 3, 2, 1, 3); // fill top row
		for (int x = 1; x < grid_size - 1; x++) {
			Light* leftmost = find_unplaced_neighbor(lights[Grid[x - 1][0]], 1, 3);
			leftmost->placed = true;
			Grid[x][0] = leftmost->id;
			fill_row(x, 4, 3, 2, 4);
		}
		Light* leftmost = find_unplaced_neighbor(lights[Grid[grid_size - 2][0]], 1, 3);
		leftmost->placed = true;
		Grid[grid_size - 1][0] = leftmost->id;
		fill_row(grid_size - 1, 3, 2, 2, 3); // fill bottom row

		answer1 = Grid[grid_size / 2][grid_size / 2];
		cout << "Final answer for part 1 is " << answer1 << "\n";

		for (int i = 1; i < 4; i++) {
			print_coordinate(i);
		}
		print_coordinate(2026);

		cout << "Final answer for part 2 is " << answer2 << "\n";
	}

	else {
		cout << "can't find file?\n";
	}
}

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
			place_light(leftmost, x, 0);
			fill_row(x, 4, 3, 2, 4);
		}
		Light* leftmost = find_unplaced_neighbor(lights[Grid[grid_size - 2][0]], 1, 3);
		place_light(leftmost, grid_size - 1, 0);
		fill_row(grid_size - 1, 3, 2, 2, 3); // fill bottom row

		answer1 = Grid[grid_size / 2][grid_size / 2];
		cout << "Final answer for part 1 is " << answer1 << "\n";

		int x1 = lights[1]->x;
		int x2 = lights[2]->x;
		int x3 = lights[3]->x;
		int x2026 = lights[2026]->x;
		int y1 = lights[1]->y;
		int y2 = lights[2]->y;
		int y3 = lights[3]->y;
		int y2026 = lights[2026]->y;

		int real_2026x = 0;
		int real_2026y = 0;

		real_2026x += try_orientation_x(x1, x2, x3, x2026);
		real_2026x += try_orientation_x(y1, y2, y3, x2026);
		real_2026x += try_orientation_x(grid_size - x1, grid_size - x2, grid_size - x3, grid_size - x2026);
		real_2026x += try_orientation_x(grid_size - y1, grid_size - y2, grid_size - y3, grid_size - y2026);

		real_2026y += try_orientation_y(x1, x2, x3, x2026);
		real_2026y += try_orientation_y(y1, y2, y3, x2026);
		real_2026y += try_orientation_y(grid_size - x1, grid_size - x2, grid_size - x3, grid_size - x2026);
		real_2026y += try_orientation_y(grid_size - y1, grid_size - y2, grid_size - y3, grid_size - y2026);

		cout << "Final answer for part 2 is " << real_2026x << "," << real_2026y <<  "\n";
	}

	else {
		cout << "can't find file?\n";
	}
}

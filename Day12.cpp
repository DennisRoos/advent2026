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
#include <list>    
#include <set>      
#include <queue>     
#include <string>
#include <sstream>

using namespace std;

struct Room {
	char room_char;
	char recursive[19][19];
	char mundane[19][19];
	long long distance[11][4][4];
};

vector<Room*> rooms;
map<char, Room*> M;
int width;
int half_width;
long long max_ll;
long long D[19][19];
long long N;
long long E;
long long S;
long long W;



void reset_distances() {
	for (int x = 0; x < width; x++) {
		for (int y = 0; y < width; y++) {
			D[x][y] = max_ll;
		}
	}
	N = max_ll;
	E = max_ll;
	W = max_ll;
	S = max_ll;
}

void floodfill_mundane(Room* r, int x, int y, int d) {
	if (x < 0 || y < 0 || x >= width || y >= width ||
		r->mundane[x][y] == '#' || 
		d >= D[x][y]
	) {
		return;
	}
	D[x][y] = d;
	floodfill_mundane(r, x - 1, y, d + 1);
	floodfill_mundane(r, x + 1, y, d + 1);
	floodfill_mundane(r, x, y + 1, d + 1);
	floodfill_mundane(r, x, y - 1, d + 1);
}

void map_mundane_room(Room* r) {
	reset_distances();
	floodfill_mundane(r, 0, half_width, 1);  // from north
	r->distance[0][0][1] = D[half_width][width - 1];
	r->distance[0][1][0] = D[half_width][width - 1];

	r->distance[0][0][2] = D[width - 1][half_width];
	r->distance[0][2][0] = D[width - 1][half_width];

	r->distance[0][0][3] = D[half_width][0];
	r->distance[0][3][0] = D[half_width][0];

	reset_distances();
	floodfill_mundane(r, half_width, width - 1, 1);  // from east
	r->distance[0][1][2] = D[width - 1][half_width];
	r->distance[0][2][1] = D[width - 1][half_width];

	r->distance[0][1][3] = D[half_width][0];
	r->distance[0][3][1] = D[half_width][0];

	reset_distances();
	floodfill_mundane(r, width - 1, half_width, 1);  // from south
	r->distance[0][2][3] = D[half_width][0];
	r->distance[0][3][2] = D[half_width][0];
}


void floodfill_recursive(Room* r, int x, int y, long long d, int level, int direction) {
	if (y < 0) {// reached west
		W = d;
		return;
	}
	if (y >= width) {// reached east
		E = d;
		return;
	}
	if (x < 0) {// reached north
		N = d;
		return;
	}
	if (x >= width) {// reached south
		S = d;
		return;
	}

	if (d >= D[x][y]) {
		return;
	}


	D[x][y] = d;
	long long move;
	Room* s = M[r->recursive[x][y]];
	//cout << r->room_char << ": " << x << "," << y << " :" << d << " , " << s->room_char << " " << direction << endl;

	move = s->distance[level][direction][1]; //move east
	if (move != max_ll) {
		floodfill_recursive(r, x, y + 1, d + move, level, 3);
	}

	move = s->distance[level][direction][0]; //move north
	if (move != max_ll) {
		floodfill_recursive(r, x - 1, y, d + move, level, 2);
	}

	move = s->distance[level][direction][2]; //move south
	if (move != max_ll) {
		floodfill_recursive(r, x + 1, y, d + move, level, 0);
	}

	move = s->distance[level][direction][3]; //move west
	if (move != max_ll) {
		floodfill_recursive(r, x, y - 1, d + move, level, 1);
	}
}

void map_recursive_room(Room* r, int level) {
	int next_level = level + 1;

	reset_distances();
	//cout << "trying from north" << endl;
	floodfill_recursive(r, 0, half_width, 0, level, 0);  // from north
	r->distance[next_level][0][1] = E;
	r->distance[next_level][1][0] = E;

	r->distance[next_level][0][2] = S;
	r->distance[next_level][2][0] = S;

	r->distance[next_level][0][3] = W;
	r->distance[next_level][3][0] = W;

	reset_distances();
	//cout << "trying from east" << endl;
	floodfill_recursive(r, half_width, width - 1, 0, level, 1);  // from east
	r->distance[next_level][1][2] = S;
	r->distance[next_level][2][1] = S;

	r->distance[next_level][1][3] = W;
	r->distance[next_level][3][1] = W;

	reset_distances();
	//cout << "trying from south" << endl;
	floodfill_recursive(r, width - 1, half_width, 0, level, 2);  // from south
	r->distance[next_level][2][3] = W;
	r->distance[next_level][3][2] = W;
}


int main(int argc, char* argv[]) {
	ifstream infile;
	infile.open("data.txt");
	long long answer1 = 1;
	long long answer2 = 1;
	if (infile.is_open())
	{
		max_ll = numeric_limits<long long>::max() - 1;
		string s;
		while (getline(infile, s)) {
			Room* r = new Room();
			rooms.push_back(r);
			int x = 0;
			char room_char = s[6];
			M[room_char] = r;
			r->room_char = room_char;
			getline(infile, s); //get rid of empty line
			getline(infile, s);
			width = s.size();

			for (int i = 0; i < 11; i++) {
				for (int x = 0; x < 4; x++) {
					for (int y = 0; y < 4; y++) {
						r->distance[i][x][y] = max_ll;
					}
				}
			}

			while (!s.empty()) {
				for (int y = 0; y < s.size(); y++) {
					r->recursive[x][y] = s[y];
				}
				getline(infile, s);
				x++;
			}
			getline(infile, s);
			x = 0;
			while (!s.empty()) {
				for (int y = 0; y < s.size(); y++) {
					r->mundane[x][y] = s[y];
				}
				x++;
				if (!getline(infile, s)) {
					break;
				}
			}
			getline(infile, s);
		}
	}

	else {
		cout << "can't find file?\n";
	}

	half_width = width / 2;
	Room* T = M['T'];

	for (int i = 0; i < rooms.size(); i++) {
		map_mundane_room(rooms[i]);

		/*cout << endl << "Level: -1 for room " << rooms[i]->room_char << endl;
		for (int x = 0; x < 4; x++) {
			for (int y = 0; y < 4; y++) {
				cout << rooms[i]->distance[0][x][y] << " ";
			}
			cout << endl;
		}*/



	}
	cout << endl << "Level: -1 for room " << T->room_char << endl;
	for (int x = 0; x < 4; x++) {
		for (int y = 0; y < 4; y++) {
			cout << T->distance[0][x][y] << " ";
		}
		cout << endl;
	}

	for (int level = 0; level < 10; level++) {
		for (int i = 0; i < rooms.size(); i++) {
			map_recursive_room(rooms[i], level);

		
			/*cout << endl << "Level: " << level << " for room " << rooms[i]->room_char << endl;
			for (int x = 0; x < 4; x++) {
				for (int y = 0; y < 4; y++) {
					cout << rooms[i]->distance[level + 1][x][y] << " ";
				}
				cout << endl;
			}*/

		}
		cout << endl << "Level: " << level << " for room " << T->room_char << endl;
		for (int x = 0; x < 4; x++) {
			for (int y = 0; y < 4; y++) {
				cout << T->distance[level + 1][x][y] << " ";
			}
			cout << endl;
		}
	}
	answer1 = T->distance[9][3][1] - 1;  //distance after 8 recursions, from west to east

	cout << "Final answer for part 1 is " << answer1 << "\n";
	cout << "Final answer for part 2 is " << answer2 << "\n";
}

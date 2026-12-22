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

class Node {
public:
	bool operator<(const Node& node) const { return f < node.f; }
	bool operator>(const Node& node) const { return f > node.f; }

	string positions;
	int f;
	int g;
	int h;
};



char A[100][200];
int D[100][200];
bool change;
int num_robots;
string end_string;
priority_queue<Node, vector<Node>, greater<Node>> pq;
map<string, int> found_strings;

void check_shorter_path(int x, int y, int d) {
	if (A[x][y] != '#' && d < D[x][y]) {
		D[x][y] = d;
		change = true;
	}
}

void find_paths(int max_x, int max_y) {
	change = true;
	while (change) {
		change = false;
		for (int x = 1; x < max_x - 1; x++){
			for (int y = 1; y < max_y - 1; y++) {
				if (A[x][y] != '#' && D[x][y] < 9999) {
					check_shorter_path(x - 1, y, D[x][y] + 1);
					check_shorter_path(x + 1, y, D[x][y] + 1);
					check_shorter_path(x, y - 1, D[x][y] + 1);
					check_shorter_path(x, y + 1, D[x][y] + 1);
				}
			}
		}
	}
}

long long count_distances(int max_x, int max_y) {
	long long result = 0;
	for (int x = 1; x < max_x - 1; x++) {
		for (int y = 1; y < max_y - 1; y++) {
			if (A[x][y] == '@') {
				result += long long(D[x][y]);
			}
		}
	}
	return result;
}


long long try_candidate(vector<int> x, vector<int> y, int x_diff, int y_diff, int g) {
	string s = "";
	int h = 0;
	for (int i = 0; i < x.size(); i++) {
		if (A[x[i] + x_diff][y[i] + y_diff] != '#') {
			x[i] += x_diff;
			y[i] += y_diff;
		}
		s += to_string(x[i]) + "," + to_string(y[i]) + " ";
		h += D[x[i]][y[i]];
	}
	if (s.compare(end_string) == 0) {
		return g;
	}
	int f = g + h;
	//cout << "Trying " << s << " for distance " << g << ", heuristic " << h << " and f " << f << endl;
	if (found_strings.count(s) != 0 && found_strings[s] <= g) {  //faster path to node already found, don't pursue
		return 0;
	}
	//cout << "Better or new path found for " << s << "at distance " << g << " and heuristic " << h << endl;
	Node n;
	n.f = f;
	n.g = g;
	n.h = h;
	n.positions = s;
	pq.push(n);
	found_strings[s] = g;
	return 0;
}

long long a_star() {
	long long result = 0;
	vector<int> x;
	vector<int> y;
	while (!pq.empty()) {
		Node n = pq.top();
		//cout << "Processing node " << n.positions << " with f " << n.f << " and h " << n.h <<  endl;
		pq.pop(); 
		x.clear();
		y.clear();
		stringstream ss(n.positions);
		string robot;
		while (ss >> robot) {
			stringstream robot_stream(robot);
			string coordinate;
			getline(robot_stream, coordinate, ',');
			x.push_back(stoi(coordinate));
			getline(robot_stream, coordinate, ',');
			y.push_back(stoi(coordinate));
		}
		int new_g = n.g + num_robots;
		vector<int> xs = x;
		vector<int> ys = y;
		result += try_candidate(xs, ys, 1, 0, new_g);

		vector<int> xe = x;
		vector<int> ye = y;
		result += try_candidate(xe, ye, 0, 1, new_g);

		vector<int> xw = x;
		vector<int> yw = y;
		result += try_candidate(xw, yw, 0, -1, new_g);

		vector<int> xn = x;
		vector<int> yn = y;
		result += try_candidate(xn, yn, -1, 0, new_g);

		if (result > 0) {
			cout << "Found result: " << result / num_robots << endl;
			return result / num_robots;
		}
	}
	return -1;
}


int main(int argc, char* argv[]) {
	ifstream infile;
	infile.open("data.txt");
	long long answer1 = 1;
	long long answer2 = 1;
	if (infile.is_open())
	{
		string s;
		while (getline(infile, s)) {
			num_robots = 0;
			end_string = "";
			string start_string = "";
			pq = priority_queue<Node, vector<Node>, greater<Node>>();  // assign to pq to clear it
			found_strings.clear();
			int x = 0;
			int y;
			while (!s.empty()) {
				for (y = 0; y < s.size(); y++) {
					A[x][y] = s[y];
					D[x][y] = 9999;
					if (s[y] == 'S') {
						D[x][y] = 0;
						end_string += to_string(x) + "," + to_string(y) + " ";
					}
					if (s[y] == '@') {
						num_robots++;
						start_string += to_string(x) + "," + to_string(y) + " ";
					}
				}
				x++;
				if (!getline(infile, s)) {
					break;
				}
			}
			find_paths(x, y);
			long long total_distances = count_distances(x, y);
			answer1 *= total_distances; 

			Node n;
			n.positions = start_string;
			n.g = 0;
			n.h = 0;
			n.f = total_distances;
			pq.push(n);
			found_strings[start_string] = 0;
			answer2 *= a_star();
		}


		cout << "Final answer for part 1 is " << answer1 << "\n";
		cout << "Final answer for part 2 is " << answer2 << "\n";
	}

	else {
		cout << "can't find file?\n";
	}
}

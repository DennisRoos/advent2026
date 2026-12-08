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

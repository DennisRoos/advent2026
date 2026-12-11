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

enum If {
	None,
	L,
	G,
};

struct Instruction {
	long long value;
	bool add;
	If op;
	long long comparator;
};

vector<Instruction> program;

struct range {
	long long start;
	long long end;
};

vector<range*> ranges;

bool overlaps(range* a, range* b) {
	return (a->end >= b->start - 1 || b->start <= a->end + 1);
}

void merge_ranges() {
	for (int i = 0; i < ranges.size() - 1; i++) {
		if (overlaps(ranges[i], ranges[i+1])) {
			ranges[i]->start = min(ranges[i]->start, ranges[i + 1]->start);
			ranges[i]->end = max(ranges[i]->end, ranges[i + 1]->end);
			ranges.erase(ranges.begin() + i + 1);
			i--;
		}
	}
}

long long apply_operation(bool add, long long acc, long long value) {
	if (add) {
		return acc + value;
	}
	else {
		return value - acc;
	}
}


void apply_reverse_operation(Instruction i, range* r) {
	if (i.add) {
		r->start = r->start - i.value;
		r->end = r->end - i.value;
	}
	else {
		long long temp = r->start;
		r->start = i.value - r->end;
		r->end = i.value - temp;
	}
}

bool compare(range* a, range* b) {
	return a->start < b->start;
}

int main(int argc, char* argv[]) {
	ifstream infile;
	infile.open("data.txt");
	long long answer1 = 0;
	long long answer2 = 0;
	if (infile.is_open())
	{
		long long acc = 2026;
		string s;
		while (getline(infile, s)) {
			stringstream ss(s);
			string temp;
			ss >> temp;
			ss >> temp;
			string first;
			ss >> first;
			long long value;
			bool add;

			if (first.compare("acc") == 0) { // add
				ss >> temp;
				ss >> value;
				add = true;
			}
			else { //sub
				value = stoll(first);
				ss >> temp;
				ss >> temp;
				add = false;
			}

			Instruction i;
			i.value = value;
			i.add = add;

			if (ss >> temp) { //there's an if
				ss >> temp;
				string op;
				ss >> op;
				long long comparator;
				ss >> comparator;
				i.comparator = comparator;
				if (op.compare("<") == 0) {
					i.op = L;
					if (acc < comparator) {
						acc = apply_operation(add, acc, value);
					}
				}
				else {
					i.op = G;
					if (acc > comparator) {
						acc = apply_operation(add, acc, value);
					}
				}
			}
			else {
				i.op = None;
				acc = apply_operation(add, acc, value);
			}
			program.push_back(i);

		}
		answer1 = acc;
		cout << "Final answer for part 1 is " << answer1 << "\n";

		range* r = new range();
		r->start = 2026;
		r->end = 2026;
		ranges.push_back(r);

		vector<range*> new_ranges;
		for (int i = program.size() - 1; i >= 0; i--) {
			Instruction instr = program[i];
			new_ranges.clear();
			for (int j = 0; j < ranges.size(); j++) {
				if (instr.op == None) {
					apply_reverse_operation(instr, ranges[j]);
				}
				else {
					range* r = new range();
					range* old = ranges[j];
					r->start = ranges[j]->start;
					r->end = ranges[j]->end;
					apply_reverse_operation(instr, r);

					if (instr.op == G) {
						if (r->start > instr.comparator) {
							new_ranges.push_back(r);
						}
						else if (r->end > instr.comparator) {
							r->start = instr.comparator + 1;
							new_ranges.push_back(r);
						}

						if (old->start > instr.comparator) {
							ranges.erase(ranges.begin() + j);
							j--;
						}
						else if (old->end > instr.comparator) {
							old->end = instr.comparator;
						}

					}
					else {
						if (r->end < instr.comparator) {
							new_ranges.push_back(r);
						}
						else if (r->start < instr.comparator) {
							r->end = instr.comparator - 1;
							new_ranges.push_back(r);
						}

						if (old->end < instr.comparator) {
							ranges.erase(ranges.begin() + j);
							j--;
						}
						else if (old->start < instr.comparator) {
							old->start = instr.comparator;
						}
					}

				}
			}        
			ranges.reserve(ranges.size() + distance(new_ranges.begin(), new_ranges.end()));
			ranges.insert(ranges.end(), new_ranges.begin(), new_ranges.end());
			sort(ranges.begin(), ranges.end(), compare);
			merge_ranges();
		}

		for (int i = 0; i < ranges.size(); i++) {
			answer2 += (ranges[i]->end - ranges[i]->start) + 1;
		}

		cout << "Final answer for part 2 is " << answer2 << "\n";
	}

	else {
		cout << "can't find file?\n";
	}
}

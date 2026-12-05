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

enum Instruction {
	Append,
	Mult,
	Div,
	Replace,
	Oct,
	Backspace,
};

struct button {
	int value;
	int value2;
	Instruction instr;
};

vector<button> buttons;
int number_of_numbers;
bool numbers[10000];
vector<int> new_numbers;

int decimal_to_octal(int n){
	ostringstream o;
	o << oct << n; // using standard library
	string s = o.str();
	return stoi(s);
}

int replace(int n, int value1, int value2) {
	string s = to_string(n);
	char source = value1 + '0';
	char target = value2 + '0';
	for (int i = 0; i < s.size(); i++) {
		if (s[i] == source) {
			s[i] = target;
		}
	}
	return stoi(s);
}
	

int push_button(int number, button b) {
	// Applies a single button push to the given value
	Instruction i = b.instr;
	if (i == Append) {
		number = (10 * number) + b.value;
	}
	else if (i == Mult) {
		number = number * b.value;
	}
	else if (i == Div) {
		number = number / b.value;
	}
	else if (i == Backspace) {
		number = number / 10;
	}
	else if (i == Oct) {
		number = decimal_to_octal(number);
	}
	else {  // replace
		number = replace(number, b.value, b.value2);
	}
	return number;
}

void append_to_unique_numbers(int value) {
	if (numbers[value]) {
		return;
	}
	numbers[value] = true;
	new_numbers.push_back(value);
	number_of_numbers++;
}

void one_button_press() {
	vector<int> found_numbers;
	for (int i = 0; i < new_numbers.size(); i++) {
		for (int j = 0; j < buttons.size(); j++) {
			int result = push_button(new_numbers[i], buttons[j]);
			if (result <= 9999) {
				found_numbers.push_back(result);
			}
		}
	}
	new_numbers.clear();
	for (int i = 0; i < found_numbers.size(); i++) {
		append_to_unique_numbers(found_numbers[i]);
	}
}

void press_until_no_change() {
	while (true) {
		int prev_size = number_of_numbers;
		one_button_press();
		if (prev_size == number_of_numbers) {  //no new numbers from button press
			return;
		}
	}
}

long long sum_numbers() {
	long long result = 0;
	for (int i = 0; i < 10000; i++) {
		if (numbers[i]) {
			result += i;
		}
	}
	return result;
}

int main(int argc, char* argv[]) {
	ifstream infile;
	infile.open("data.txt");
	long long answer1 = 0;
	long long answer2 = 0;

	if (infile.is_open())
	{
		for (int i = 1; i < 10000; i++) {
			numbers[i] = false;
		}
		numbers[0] = true;
		new_numbers.push_back(0);
		number_of_numbers = 0;
		string s;
		while (infile >> s) { // NOTE: parsing assumes one-digit values
			button b;
			if (s.size() == 3) { // append
				b.instr = Append;
				b.value = s[1] - '0';
			}
			else if (s[1] == '*') {  // multiply
				b.instr = Mult;
				b.value = s[2] - '0';
			}
			else if (s[1] == '/') {  // div
				b.instr = Div;
				b.value = s[2] - '0';
			}
			else if (s[1] == 'o') {  // oct
				b.instr = Oct;
				b.value = -1;
			}
			else if (s[1] == 'b') {  // bksp
				b.instr = Backspace;
				b.value = -1;
			}
			else {  // replace
				b.instr = Replace;
				b.value = s[1] - '0';
				b.value2 = s[4] - '0';
			}
			buttons.push_back(b);
		}

		one_button_press();
		one_button_press();
		one_button_press();
		answer1 = sum_numbers();
		cout << "Final answer for part 1 is " << answer1 << "\n";

		press_until_no_change();
		answer2 = sum_numbers();
		cout << "Final answer for part 2 is " << answer2 << "\n";
	}

	else {
		cout << "can't find file?\n";
	}
}

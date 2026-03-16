#include<iostream>
using namespace std;

int main() {
	int x, i{ 0 };
	int num[10];		//! 本题可以不定义数组
	num[0] = 0;
	num[1] = 0;
	do {
		cout << "Enter an integer<=0,use 1 to stop:";
		cin >> x;
		if (x <= 0) {
			++i;
			if (x <= num[0]) {
				num[1] = num[0];
				num[0] = x;
			}
			else if (x <= num[1]) {
				num[1] = x;
			}
		}
	} while (x != 1);
	
	if (i==0) {
		cout << "No non-positive numbers were entered." << endl;
	}
	if (i == 1) {
		cout << i << " non-positive number was entered." << endl;
		cout << "The smallest number is " << num[0] << endl;
	}
	else if (i >= 2) {
		cout << i << " non-positive numbers were entered." << endl;
		if (num[0] != num[1]) {
			cout << "The smallest number is " << num[0] << endl;
			cout << "The second smallest number is " << num[1] << endl;
		}
		else {
			cout << "The smallest number is " << num[0] << endl;
		}
		
	}
}
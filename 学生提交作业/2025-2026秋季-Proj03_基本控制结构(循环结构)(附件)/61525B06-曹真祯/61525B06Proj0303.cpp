#include <iostream>
#include <climits>
using namespace std;

int main() {
	int num, count = 0;
	int min1=INT_MAX, min2= INT_MAX;
	
	cout << "Enter an integer <= 0, use 1 to stop:";

	for (;;) {
		cin >> num;
		cout <<"Enter an integer <= 0, use 1 to stop:"<< num << endl;
		if (num == 1) {
			break;
		}
		else if (num > 0) {
			continue;
		}
		else {
			count++;
				if (num < min1) {
					min2 = min1;
					min1 = num;
				}
				else if (num < min2) {
					min2 = num;
				}
		}
	}
	if (count == 0) {
		cout << "No non - positive numbers were entered." << endl;
	}
	else if (count == 1) {
		cout << "1 non-positive number was entered." << endl;
		cout << "The smallest number is:" << min1 << endl;
	}
	else {
		cout << count << " non-positive numbers were entered." << endl;
		if (min1 == min2) {
			cout << "The smallest number is:" << min1 << endl;
		}
		else {
			cout << "The smallest number is:" << min1 << endl;
			cout << "The second smallest number is:" << min2 << endl;
		}
	}
	return 0;
}
#include<iostream>
using namespace std;
int main() {
	int num;
	int i = 0;
	int min1, min2;
	bool NO_1 = false;
	bool NO_2 = false;
	cout << "Enter an integer <=0,use 1 to stop:";
	cin >> num;
	while (num != 1) {
		if (num <= 0) {
			i++;
			if (!NO_1) {
				min1 = num;
				NO_1 = true;
			}else if (!NO_2) {
				if (num < min1) {
					min2 = min1;
					min1 = num;
				}
				else {
					min2 = num;
				}
				NO_2 = true;
			}
			else {
				if (num < min1) {
					min2 = min1;
					min1 = num;
				}
				else if (num < min2) {
					min2 = num;
				}
			}
		}
		cout << "Enter an integer<=0,use 1 to stop:";
		cin >> num;
	}
	if (i == 0) {
		cout << "No non-positive numbers were entered." << endl;
	}
	else if (i == 1) {
		cout << "1 non-positive number was entered." << endl;
		cout << "The smallest number is" << min1 << endl;
	}
	else {
		cout << i << "non-positive numbers were entered." << endl;
		cout << "The smallest number is" << min1 << endl;
		cout << "The second smallest number is" << min2 << endl;
	}
	return 0;
}
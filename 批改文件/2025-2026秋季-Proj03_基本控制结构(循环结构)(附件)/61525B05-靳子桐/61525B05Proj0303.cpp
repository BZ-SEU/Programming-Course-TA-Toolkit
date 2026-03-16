#include<iostream>
using namespace std;
int main() {
	int count = 0;
	int min1 = 0, min2 = 0;
	int x;
	while (true) {
		cout << "Enter an integer <= 0, use 1 to stop: ";
		cin >> x;
		if (x == 1) {
			break;
		}
		if (x <=0) {
			count = count + 1;
			if (x <= min1) {
				min2 = min1;
				min1 = x;
			}
			else if (x < min2) {
				min2 = x;
			}
		}
	}
	if (count == 0) {
		cout << "No non-positive numbers were entered." << endl;
	}
	else if (count == 1) {
		cout << count << " non-positive number was entered." << endl;
		cout << "The smallest number is " << min1 << endl;
	}
	else{
		cout << count << " non-positive numbers were entered." << endl;
		cout << "The smallest number is " << min1 << endl;
		cout << "The second smallest number is " << min2 << endl;
	}
	return 0;
}

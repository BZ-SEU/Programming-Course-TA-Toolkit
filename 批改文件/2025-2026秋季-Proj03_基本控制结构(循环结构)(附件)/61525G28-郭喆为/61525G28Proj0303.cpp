#include<iostream>
using namespace std;
int main() {
	int num;
	int count = 0, min1 = 1, min2 = 2;
	cout << "Enter an integer<=0,use 1 to stop: ";
	cin >> num;
	while(num != 1) {
		if (num <= 0) {
			count = count + 1;
			if (num <= min1) {
				min2 = min1;
				min1 = num;
			}
			else if (num < min2) {
				min2 = num;
			}
		}cout << "Enter an integer<=0,use 1 to stop: ";
		cin >> num;
	}
	if (min1 > 0) {
		cout << "No non-positive numbers were entered";
	}
	else {		//£¿ Èô min1==min2 £¿
		cout << count << " non-positive numbers were entered."<<endl;
		if (min1 <= 0 && min2 > 0) {
			cout << "The smallest number is" << min1<<endl;
		}
		else if (min1 <= 0 && min2 <= 0) {
			cout << "The smallest number is" << min1<<endl;
			cout << "The second smallest number is" << min2<<endl;
		}
	}

	//£¿ É¾È¥¶àÓà¿ÕĞĞ




}
#include <iostream>
using namespace std;
void split(int num, int freq[]) {
	int digit;
	while (num > 0) {
		digit = num % 10;
		freq[digit]++;
		num = num / 10;
	}
	return;
}
int main() {
	int num=0;
	cout << "Enter a positive number: ";
	cin >> num;
	while (num <= 0) {
		cout << "a positive one! Again:";
		cin >> num;
	}
	int freq[10] = {0};
	split(num, freq);
	cout << "Digit frequencies:\n";
	for (int i = 0; i < 10; i++) {
		if (freq[i] > 0) {
			cout << i << "\t " << freq[i] << " \n";
		}
	}
	cout << "The maximum number after combination is:";
	for (int i = 9; i >= 0; i--) {
		if (freq[i] > 0) {
			cout << i ;
		}
	}
	return 0;
}
//Enumerate digits from 9 to 0, as larger number on the higer digit. if the frequency isn't 0, which means this digit has existed in the input num, output it, otherwise not.  
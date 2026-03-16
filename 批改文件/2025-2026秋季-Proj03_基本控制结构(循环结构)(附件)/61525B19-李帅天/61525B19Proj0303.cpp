#include<iostream>
using namespace std;

int main() {
	int a, i = 0, m1 = 0, m2 = 0;
	for (;;) {
		cout << "Enter an integer <= 0, use 1 to stop:";
		cin >> a;
		if (a <= 0)
			i++;
		if (a <= m1) {
			m2 = m1;
			m1 = a;
		}
		if (a == 1)
			break;
	}
	if (i > 0) {
		cout << i << " non-positive numbers were entered." << endl
			<< "The smallest number is " << m1 << endl;
		if (i > 1 && m1 != m2)
			cout << "The second smallest number is " << m2 << endl;
	}
	if (i == 0)
		cout << "No non-positive numbers were entered." << endl;
}
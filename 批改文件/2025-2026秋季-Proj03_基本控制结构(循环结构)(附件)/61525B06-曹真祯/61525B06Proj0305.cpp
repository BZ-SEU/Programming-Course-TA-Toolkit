#include <iostream>
using namespace std;

int main() {
	int n;
	cout << "Input n(n<50):";
	cin >> n;

	unsigned long long sum = 0, t = 1;
	cout << "sum =";

	for (int i = 1; i <= n; ++i) {
		t = t * i;
		sum += t;
		cout << i << "!";
		if (i < n) {
			cout << "+";
		}
		else {
			cout << "=";
		}
	}
	cout << sum;
	return 0;
}
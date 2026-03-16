#include<iostream>
using namespace std;
int main() {
	int n;
	cout << "Input n(n<50):";
	cin >> n;
	unsigned long long sum = 0;
	int t = 1;
	cout << "sum = ";
	for (int i = 1; i <= n; i++) {
		t = t * i;
		if (i == 1) {
			cout << i << "!";
		}
		else {
			cout << "+" << i << "!";
		}
		sum = sum + t;
	}
	cout << "=" << sum << endl;
	return 0;
}
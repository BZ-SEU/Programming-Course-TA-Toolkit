#include <iostream>
using namespace std;

int main()
{
	int n;
	cout << "Input n(n<50):";
	cin >> n;
	if (n < 0 || n >= 50) {
		cerr << "Invalid input." << endl;
		return 1;
	}
	int sum = 0, t = 1;
	cout << "sum = ";
	for (int i = 1; i <= n; ++i) {
		t *= i;
		if (i < n)
			cout << i << "!+";
		else if (i >= n)
			cout << i << "!";
		sum = sum + t;
	}
	cout << "= " << sum << endl;
	return 0;
}
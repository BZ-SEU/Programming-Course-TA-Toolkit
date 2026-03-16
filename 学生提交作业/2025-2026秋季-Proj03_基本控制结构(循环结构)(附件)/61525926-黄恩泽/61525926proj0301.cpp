#include <iostream>
#include <iomanip>
using namespace std;

int main() {
	double a = 2, b = 3, c = 1, d = 2, m, n = 0, sum = 0;
	int i;
	for (i = 1; i <= 18; i++) {
		m = a / c;
		sum = m + sum;
		cout << sum << "   ";
		n = b / d;
		sum = n + sum;
		cout << sum << "   ";
		a = a + b;
		b = b + a;
		c = c + d;
		d = d + c;
		if (i % 3 != 0)
			continue;
		else
			cout << "\n";
	}
	cout << a;

	return 0;
}
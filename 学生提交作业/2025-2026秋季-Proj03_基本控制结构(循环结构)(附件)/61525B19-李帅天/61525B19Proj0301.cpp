#include<iostream>
#include<iomanip>
using namespace std;
int main() {
	int n = 0;
	double t = 0, a = 2, b = 1, c = 0;
	for (int i = 1; i <= 18; i++) {
		t += a / b;
		c = a;
		a = a + b;
		b = c;
		n++;
		cout << setw(10) << t;
		if (n % 6 == 0)
			cout << '\n';
	}
}
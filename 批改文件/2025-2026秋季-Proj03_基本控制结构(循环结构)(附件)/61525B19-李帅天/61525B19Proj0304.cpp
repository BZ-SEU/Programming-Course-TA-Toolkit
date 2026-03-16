#include<iostream>
#include<iomanip>
using namespace std;
int ogld(unsigned long long a, unsigned long long b)
{
	while (b != 0)
	{
		int temp = b;
		b = a % b;
		a = temp;
	}
	return a;
}
int main() {
	int n = 0, a = 2, b = 1, c;
	long long x = 0, y = 1;
	for (int i = 1; i <= 18; i++) {
		x = b * x + a * y;
		y = b * y;
		c = a;
		a = a + b;
		b = c;
		n++;
		int t = ogld(x, y);
		x = x / t;
		y = y / t;
		if (x < 0 || y < 0) {
			cout << "在第" << n << "项溢出";
			break;
		}
		cout << setw(20) << x << "/" << y;
		if (n % 2 == 0)
			cout << '\n';
	}
}
#include<iostream>
#include <iomanip>
using namespace std;

int main() {
	//ì³²¨ÄÇÆõ
	long long f[20], GCD, a, b;
	f[0] = 1;
	f[1] = 1;
	long long den = f[1], num = f[2];
	for (int i = 1; i <= 18; ++i) {
		f[i + 1] = f[i] + f[i - 1];
	}
	//×÷±È
	int i = 1;
	while (i <= 18) {
		den = f[i + 1] * den;
		num = f[i + 1] * num + f[i + 2] * den;
		a = num, b = den;
		while (b != 0) {
			GCD = b;
			b = a % b;
			a = GCD;
		}
		cout << endl << num / GCD << "/" << den / GCD;
		++i;
		if ((i - 1) % 6 == 0)
			cout << endl;
	}
}
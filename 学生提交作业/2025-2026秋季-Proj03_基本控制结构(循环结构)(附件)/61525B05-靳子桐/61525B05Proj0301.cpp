#include<iostream>
#include<iomanip>
using namespace std;

const int NUM = 20;
int main() {
	double f1 = 1, f2 = 1, f3, a, b, c, sum = 0;
	for (int i = 3; i <= NUM; ++i) {
		f3 = f1 + f2;
		a = f3;
		b = f2;
		c = a / b;
		sum += c;
		cout << setw(20) << sum;
		f1 = f2; f2 = f3;
		if ((i - 2) % 6 == 0)std::cout << '\n';
	}
}

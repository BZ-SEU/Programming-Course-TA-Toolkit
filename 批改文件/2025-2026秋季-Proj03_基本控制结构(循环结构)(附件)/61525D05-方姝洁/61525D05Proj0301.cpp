#include<iostream>
#include<iomanip>
using namespace std;

int main() {
	int x1{ 1 }, x2{ 2 }, a{},i;
	double sum[20];
	sum[0] = 2;
	cout << setw(9)<<sum[0] << ' ';
	for (i = 1; i <= 17; ++i) {
		a = x1;
		x1 = x2;
		x2 = x1 + a;
		sum[i] = sum[i - 1] + x2*1.0 / x1;
		if ((i + 1) % 6 != 0)
			cout << setw(9) << sum[i] << ' ';
		else
			cout << setw(9) << sum[i] << endl;
	}
}

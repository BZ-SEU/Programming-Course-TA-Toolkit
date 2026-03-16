#include<iostream>
#include<iomanip>
using namespace std;

int main() {
	double numerator = 2.0;
	double denominator = 1.0;
	double sum = 0;

	for (int i = 1; i <= 18; ++i) {
		sum += numerator / denominator;
		cout << setw(10) << setprecision(6) << sum;

		if (i % 6 == 0) {
			cout << endl;
		}
		else {
			cout << " ";
		}
		double numerator1 = numerator + denominator;
		double denominator1 = numerator;
		numerator = numerator1;
		denominator = denominator1;
	}
	return 0;
}
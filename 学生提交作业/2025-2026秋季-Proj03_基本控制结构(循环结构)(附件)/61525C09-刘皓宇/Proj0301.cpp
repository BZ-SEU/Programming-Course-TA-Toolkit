#include<iostream>
#include<iomanip>
using namespace std;
int main() {
	double numerator = 2.0;
	double denominator = 1.0;
	double sum = 0.0;
	double term;
	cout << fixed << setprecision(5);
	for (int i = 1; i <= 18; i++) {
		term = numerator / denominator;
		sum += term;
		cout << setw(10) << sum;
		if (i % 6 == 0) {
			cout << '\n';
		}
		double next_numerator = numerator + denominator;
		double next_denominator = numerator;
		numerator = next_numerator;
		denominator = next_denominator;
	}
	return 0;
}
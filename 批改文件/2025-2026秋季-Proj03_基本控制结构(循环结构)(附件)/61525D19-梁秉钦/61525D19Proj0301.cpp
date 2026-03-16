#include<iostream>
#include<iomanip>
using namespace std;

int main() {
	double molecule = 2.0, denominator = 1.0;
	int i = 0;
	double sum = 0.0;
	double value;
	for (i = 0; i <= 17; i++) {
		
		if (i == 0) {
			value= double(molecule) / denominator;
		}

		else {
			double cur_molecule = molecule + denominator;
			double cur_denominator = molecule;
			value= double(cur_molecule) / cur_denominator;
			molecule = cur_molecule;
			denominator = cur_denominator;
		}
		sum += value;
		
		if (i % 6 == 0) {
			cout << endl;
		}

		cout << setprecision(6) << setw(10) << sum;
	}

	return 0;
}
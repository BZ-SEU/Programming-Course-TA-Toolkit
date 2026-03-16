#include <iostream>
using namespace std;
int main() {
	int numerator = 2, demominitor = 1, temporary = 0;
	double sum = 2;
	for (int row = 0; row < 3; row++) {
		for (int cloumn = 0; cloumn < 6; cloumn++) {
			cout << sum << "\t";
			temporary = numerator;
			numerator += demominitor;
			demominitor = temporary;
			sum += (double)numerator / demominitor;
		}
		cout << endl;
	}
}
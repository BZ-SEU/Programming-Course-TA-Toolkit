#include<iostream>
#include<iomanip>
using namespace std;
int main() {
	double sum = 0, num1 = 2, num2 = 1;
	for (int i = 1; i <= 18; i++){
		sum += num1 / num2;
		cout << setprecision(3) << sum << "   ";
		if (i % 6 == 0) {
			cout << endl;
		}
		num1 = num1 + num2;
		num2 = num1 - num2;
	}
	return 0;
}
#include<iostream>
#include<iomanip>
using namespace std;
int main() {
	double num1 = 1, num2 = 2;
	int n = 0, c = 0;
	double sum = 0;
	do {
		n++;
		sum = sum + (num2 / num1);
		c = num2;		//! 注意类型转换
		num2 = num1 + num2;
		num1 = c;
		if (n % 6 == 0) {
			cout << sum << endl;
		}
		else {
			cout << setw(20) << sum;
		}
	} while (n < 18);
}
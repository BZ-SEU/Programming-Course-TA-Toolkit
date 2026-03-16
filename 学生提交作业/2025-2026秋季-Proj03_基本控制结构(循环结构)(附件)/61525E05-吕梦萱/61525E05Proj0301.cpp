//计算某数列前n项和
#include<iostream>
#include<cmath>
using namespace std;

int main() {
	int n = 1;
	double a = 1, b = 2, c = 2, sum = 0, t = a / b;

	//计算数列各项并且进行加和
	while (n <= 18) {
		t = b / a;
		b = a + b;
		a = c;
		c = b;
		sum = sum + t;

		//n为6的倍数时进行换行
		if (n % 6 == 0) {
			cout << sum << endl;
		}
		else {
			cout << sum << " ";
		}
		n++;
	}
}
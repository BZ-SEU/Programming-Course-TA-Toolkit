#include<iostream>
#include<iomanip>
using namespace std;
int main() {
	//定义分子为a，分母为b
	long long a = 2, b = 1;
	//定义次数i
	int i;
	long long sum = 0, c = 0;//定义和sum，第i项的结果c
	for (i = 1;i <= 18;i++) {
		c = a / b;
		a = a + b;
		b = a - b;
		for (int j = 2;j <= b;j++) {
			if ((a % j == 0) && (b % j == 0)) {
				a = a / j;
				b = b / j;
			}
			else
				continue;
		}
		sum += c;
		cout << setw(10) << sum;
		if (i % 6 == 0)
			cout << endl;
	}
	return 0;
}
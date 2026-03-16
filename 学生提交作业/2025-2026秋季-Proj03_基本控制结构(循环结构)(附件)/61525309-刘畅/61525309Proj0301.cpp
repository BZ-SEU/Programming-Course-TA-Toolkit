#include<iostream>
#include<iomanip>
using namespace std;
int main() {
	//定义分子为a，分母为b
	double a = 2.0, b = 1.0;
	//定义次数i
	int i;
	double sum=0, c=0;//定义和sum，第i项的结果c
	for (i = 1;i <= 18;i++) {
		c = a / b;
		a = a + b;
		b = a - b;
		sum += c;
		cout << setw(10) << sum;
		if (i % 6 == 0)
			cout << endl;
	}
	return 0;
}

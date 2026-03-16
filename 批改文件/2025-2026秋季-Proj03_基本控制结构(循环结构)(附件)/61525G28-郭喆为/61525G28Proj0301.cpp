#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
int main() {
	double b, a1 = 1.0, a2 = 2.0;//a1为分母，a2为分子，b为中间变量用于交换数值
	double sum = 0;
	int n = 1;
	while (n <= 18) {
		if (n % 6 != 0) {				//! 代码可优化，仅处理换行即可
			sum = a2 / a1 + sum;
			cout << sum << " ";
			n++;
			b = a2;
			a2 = a1 + b;
			a1 = b;
		}
		else {
			sum = a2 / a1 + sum;
			cout << sum << endl;
			n++;
			b = a2;
			a2 = a1 + b;
			a1 = b;
		}
	}






}
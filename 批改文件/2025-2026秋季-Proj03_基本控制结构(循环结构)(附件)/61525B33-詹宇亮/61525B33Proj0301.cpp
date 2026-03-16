//编程输出数列结果
#include<iostream>
#include<iomanip>
using namespace std;

int main() {
	//初始化：求出第1项参量
	double p = 2, q = 1;
	double sum = p / q;

	//输出第1项
	cout << fixed << setprecision(5) << setw(15) << sum << setw(15);

	//从第2项开始，执行循环
	const int m = 18;
	for (int i = 2; i <= m; i++) {
		double newp = p + q;
		double newq = p;

		//进行累加
		sum = sum + newp / newq;
		cout << fixed << setprecision(5) << setw(15) << sum << setw(15);

		//每6个换一行
		if (i % 6 == 0) {
			cout << endl;
		}

		//为下一次循环做准备
		p = newp;
		q = newq;
	}
	return 0;
}
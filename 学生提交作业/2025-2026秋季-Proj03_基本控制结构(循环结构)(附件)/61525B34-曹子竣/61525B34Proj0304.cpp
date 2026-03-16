#include<iostream>
#include<iomanip>//保证输出格式顺眼
#include<cmath>
using namespace std;

int main()
{
	long double n1 = 2, m1 = 1;
	long double sum = n1 / m1;
	long long b1 = m1 * n1;
	int count = 1;
	cout << setw(30) << sum;
	for (int i = 1; i <= 17; i++)
	{
		long double a1 = m1 + n1;
		sum = sum + a1 / n1;
		long long f1 = sum * b1;
		long long r = 1; 

		for (long long j = sqrt(b1); j >= 1; j--) {
			if (f1 % j == 0 && b1 % j == 0) {
				r = j;
				break; 
			}
		}
		cout << setw(30) << f1/r << "/" << b1/r;
		m1 = n1;//重新赋值
		n1 = a1;
		b1 = b1 * n1;
		count += 1;
		if (count % 2 == 0)//保证每行六个
		{
			cout << endl;
		}


	}
}
//燃尽了话说我真不知道还能咋改了
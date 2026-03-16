#include<iostream>
using namespace std;
unsigned long long check(unsigned long long a, unsigned long long b)
{
	unsigned long long c;
	c = a % b;
	while (c != 0)
	{
		a = b;
		b = c;
		c = a % b;
	}
	return b;
}
int main()
{
	unsigned long long m=1, n=2; //m分母，n分子
	int a[25];		
	a[1] = 1;
	a[2] = 2;
	cout << "2/1" << " ";
	for (int i = 2; i <= 18; i++)
	{
		a[i + 1] = a[i] + a[i - 1];
		if (a[i + 1] * m / a[i + 1] != m) {		
			cout << "已溢出" << endl;
			break;
		}
		if (a[i] * n / a[i] != n) {
			cout << "已溢出" << endl;
			break;
		}

		n = a[i + 1] * m + a[i] * n;		//? 和可能溢出
		m = a[i] * m;
		unsigned long long p = check(m, n); //最大公约数,化简
		cout << n / p << "/" << m / p<<" ";		//？ 应“记住”约分后的分子、分母
		//? n = n / p; m = m / p;
		if (i % 2 == 0) cout << endl;
	}
	return 0;
}
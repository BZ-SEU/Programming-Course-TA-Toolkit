#include <iostream>
#include<iomanip>
#include<cmath>
using namespace std;
int maxgys(unsigned long long a, unsigned long long b)
{
	while (b != 0)
	{
		int temp = b;
		b = a % b;
		a = temp;
	}
	return a;
}
int main()
{
	int a = 2;
	int b = 1;
	int temp = 0;
	long long x = 0;
	long long y = 1;
	for (int i = 1; i <= 18; i++)
	{
		x = b * x + a * y;
		y = y * b;
		temp = b;
		b = a;
		a = temp + a;
		/*for (int i =1;i <= floor(sqrt(y)); i++)
		{
			if (x % i == 0 && y % i == 0)
			{
				x = x / i;
				y = y / i;
			}
		}*/
		int t=maxgys(x, y);
		x = x / t;
		y = y / t;
		if (x <0||y<0)
		{
			cout << "在第" << i << "项开始溢出" << endl;
			break;
		}
		cout << setw(32) << x << "/" << y << setw(32);
		if (i % 2 == 0)
		{
			cout << '\n';
		}
		
	}
	cout << '\n';
	system("pause");
	return 0;

}
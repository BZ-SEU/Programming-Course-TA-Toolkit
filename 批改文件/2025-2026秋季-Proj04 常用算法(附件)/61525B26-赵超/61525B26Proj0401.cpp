#include <iostream>
#include <iomanip>
#include <cmath>
#include <fstream>
using namespace std;

int main()
{
	ofstream ofile("res.txt");
	if (!ofile)
		cout << "open file error";
	cout << "1~1000中的可逆素数有；" << endl << setw(5) << 2;
	int m = 0;
	for (int i = 3; i < 1000; i++)
	{
		int prime = 1;
		for (int j = 2; j <= sqrt(i); j++)	//？ sqrt(i)在循环外计算一次更好
		{
			if (i % j == 0)
			{
				prime = 0;
				break;
			}
		}
		if (prime)
		{
			m++;
			int num = i, res;
			int a1, a2, a3;
			a1 = num % 10;
			num /= 10;
			a2 = num % 10;
			num /= 10;
			a3 = num % 10;
			if ((a2 != 0) && a3 == 0)
				res = 10 * a1 + a2;
			else if (a2 == 0 && a3 == 0)
				res = 1 * a1;
			else
				res = 100 * a1 + 10 * a2 + a3;
			cout << setw(5) << res;		//？ 返序数还要判断是否为素数！！！
			ofile << setw(5) << res;
		}
	}
	cout << "一共" << m << "个数";
	ofile << "一共" << m << "个数";
	ofile.close();
}
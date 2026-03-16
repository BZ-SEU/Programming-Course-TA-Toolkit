#include<iostream>
#include<cmath> // 需要加头文件！
#include<fstream>
using namespace std;
int main()
{
	int a[1001] = {},i=1;
	for (;i < 1000;i++)
		a[i] =i+1;
	for (int j=1;j < 1000;j++)
	{
		if (a[j] != 0)
		{
			for (int k = 1000;k > j; k--)
			{
				if (a[k] % a[j] == 0)
					a[k] = 0;
			}
		}
	}
	int num=0;
	for (i = 0;i < 1000; i++)
	{
		if (a[i] != 0)
		{
			int b = a[i], x = 1, sum = 0,c;
			for (;b / 10 > 0;b = b / 10)
				x++;
			b = a[i];
			for (;x > 0;x--)
			{
			    c = (b % 10) * pow(10, x-1);
				b = b / 10;
				sum += c;
			}
			if (a[sum - 1] != 0)
			{
				num++;
			}
			else
				a[i] = 0;
		}
	}
	cout << "个数为" << num << endl;
	ofstream ofile("res.txt");
	ofile << "个数为" << num << '\n';
	for (int i = 0;i<1000;i++)
	{
		if (a[i] != 0)
		{
			cout << a[i]<< endl;
			ofile<< a[i] << endl;
		}
	}
	ofile.close();
	return 0;
}
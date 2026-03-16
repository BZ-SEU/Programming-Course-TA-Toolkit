//完美的黄金方阵
#include<iostream>
#include<iomanip>//保证输出格式顺眼
using namespace std;

int main()
{
	double n1 = 2, m1 = 1;
	double sum = n1 / m1 ;
	int count = 1;//计数
	cout <<setw(10)<< sum;//setw（10）是为了整整齐齐
	for (int i = 1; i <=17 ; i++)
	{
		double a1 = m1 + n1;
		sum = sum + a1 / n1;
		cout <<setw(10)<< sum;
		m1 = n1;//重新赋值
		n1 = a1;
		count += 1;
		if (count % 6 == 0)//保证每行六个
		{
			cout << endl;
		}
	}
}

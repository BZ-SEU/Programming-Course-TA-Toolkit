#include<iostream>
#include<stdio.h>
using namespace std;
enum ORDERTYPE { ASC, DES, UNORDER, EQUAL };
ORDERTYPE order(int arr[], int size);
int main()
{
	double a, b, c, d, e;
	cout << "请输入五个整数：";
	cin >> a >> b >> c >> d >> e;
	cout << endl;
	if (a != int(a) || b != int(b) || c != int(c) || d != int(d) || e != int(e))
		cout << "error！" << endl;
	else 
	{
		int arr[5] = { a,b,c,d,e };
		cout << a << "  " << b << "  " << c << "  " << d << "  " << e << "  :";
		if (order(arr, 5) == ASC)
			cout << "升序" << endl;
		if (order(arr, 5) == DES)
			cout << "降序" << endl;
		if (order(arr, 5) == UNORDER)
			cout << "无序" << endl;
		if (order(arr, 5) == EQUAL)
			cout << "相等" << endl;
	}
}
ORDERTYPE order(int arr[], int size)
{
	if (size == 1)
		return ORDERTYPE::EQUAL;
	else
	{
		int panduan = 0;
		for(int i=0;i<(size-1);i++)
		{
			if (arr[i] < arr[i + 1])
				panduan += 1;
			else if (arr[i] > arr[i + 1])
				panduan += -1;
			else
				panduan += 0;
        }
		if (panduan == (size - 1))
			return ORDERTYPE::ASC;
		else if (panduan == (1 - size))
			return ORDERTYPE::DES;
		else if(panduan==0)
		{
			bool xiangdeng = 1;
			for (int i = 0;i < (size - 1);i++) {
				if (arr[i] == arr[i + 1])
					xiangdeng=xiangdeng;
				if (arr[i] != arr[i + 1])
					xiangdeng = 0;
			}
			if (xiangdeng = 1)
				return ORDERTYPE::EQUAL;
			else
				return ORDERTYPE::UNORDER;
		}
		else
			return ORDERTYPE::UNORDER;
	}
}

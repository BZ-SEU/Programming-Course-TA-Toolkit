#include <iostream>
using namespace std;


enum ORDERTYPE{ASC,DES,UNORDER,EQUAL};

ORDERTYPE order(int arr[], int size)
{
	int count1 = 0, count2 = 0, count3 = 0;
	//判断升序排列
	for (int i = 0; i < size-1; i++)
	{
		
		if (arr[i] < arr[i + 1])
		{
			count1++;
			if (count1 == size - 1)
			{
				return ASC;
			}
		}
	}
	//判断降序排列
	for (int i = 0; i < size-1; i++)
	{
		if (arr[i] > arr[i + 1])
		{
			count2++;
			if (count2 == size - 1)
			{
				return DES;
			}
		}
	}
	//判断是否相等
	for (int i = 0; i < size-1; i++)
	{
		if (arr[i] == arr[i + 1])
		{
			count3++;
			if (count3 == size - 1)
			{
				return EQUAL;
			}
		}
	}
	//否则无序
	return UNORDER;
}

int main()
{
	int arr[5];
	cout << "输入5个数：";
	for (int i = 0; i < 5; i++)
	{
		cin >> arr[i];
	}
	enum ORDERTYPE a=order(arr, 5);
	if (a == ASC )
	{
		for (int i = 0; i < 5; i++)
		{
			cout << arr[i] << "   ";
		}
		cout << ":升序";
	}
	if (a == DES)
	{
		for (int i = 0; i < 5; i++)
		{
			cout << arr[i] << "   ";
		}
		cout << ":降序";
	}
	if (a == EQUAL)
	{
		for (int i = 0; i < 5; i++)
		{
			cout << arr[i] << "   ";
		}
		cout << ":相等";
	}
	if (a == UNORDER)
	{
		for (int i = 0; i < 5; i++)
		{
			cout << arr[i] << "   ";
		}
		cout << ":无序";
	}
}
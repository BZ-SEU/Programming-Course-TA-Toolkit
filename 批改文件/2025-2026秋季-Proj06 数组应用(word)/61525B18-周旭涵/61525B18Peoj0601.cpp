#include<iostream>
using namespace std;
enum class ORDER_TYPE { ASC, DESC, UNORDERED, EQUAL };
ORDER_TYPE ordertype(int arr[], int size)
{
	ORDER_TYPE type[]= { ORDER_TYPE::ASC, ORDER_TYPE::DESC, ORDER_TYPE::UNORDERED, ORDER_TYPE::EQUAL };
	int i = 0, j=0;
	ORDER_TYPE pass_if;
	if (size == 1)
	{
		pass_if = type[3];
	}
	
	else
	{
		for (int h = 0; h < size - 1; h++)
		{
			if (arr[h] < arr[h + 1])
				i++;
			if (arr[h] > arr[h + 1])
				j++;
		}
		if (i > 0 && j == 0)
			pass_if = type[0];
		else if (j > 0 && i == 0)
			pass_if = type[1];
		else if (j > 0 && i > 0)
			pass_if = type[2];
		else
			pass_if = type[3];
	}
	return pass_if;
}


int main()
{
	int size = 5;
	cout << "请输入数据" << endl;
	int arr[5];
	for (int i = 0; i < size; i++)
	{
		cin >> arr[i];
	}
	switch (ordertype(arr, 5)) 
	{
	case ORDER_TYPE::ASC:
		cout << "升序" << endl;
		break;
	case ORDER_TYPE::DESC:
		cout << "降序" << endl;
		break;
	case ORDER_TYPE::UNORDERED:
		cout << "无序" << endl;
		break;
	case ORDER_TYPE::EQUAL:
		cout << "相等" << endl;
		break;
	}
	system("pause");
	return 0;
}
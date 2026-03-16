#include <iostream>
#include <iomanip>
using namespace std;

enum class ORDERTYPE { ASC, DES, UNORDER, EQUAL };
ORDERTYPE order(int arr[], int size);

int main()
{
	// 1. 从键盘键入5个整数
	int numbers[5];
	cout << "请输入5个整数(整数间使用空格隔开)：" << endl;
	cin >> numbers[0] >> numbers[1] >> numbers[2] >> numbers[3] >> numbers[4];

	// 2. 输出遍历结果
	for (int index = 0; index < 5; index++) cout << numbers[index] << setw(5);

	// 3. 通过调用order函数输出判断结果
	switch (order(numbers, 5))
	{
	case ORDERTYPE::ASC: 
		cout << "： 升序" << endl;
		break;
	case ORDERTYPE::DES:
		cout << "： 降序" << endl;
		break;
	case ORDERTYPE::UNORDER:
		cout << "： 无序" << endl;
		break;
	case ORDERTYPE::EQUAL:
		cout << "： 相等" << endl;
		break;
	}
}

ORDERTYPE order(int arr[], int size)
{
	// 在order函数中，我们只需要判断特殊情况（升序，降序和相等），不满足就返回无序
	ORDERTYPE res;
	
	// 1. 通过数组中第一第二两个数的关系确定可能的类型
	if (arr[0] < arr[1]) res = ORDERTYPE::ASC;
	else if (arr[0] > arr[1]) res = ORDERTYPE::DES;
	else if (arr[0] == arr[1]) res = ORDERTYPE::EQUAL;

	// 2. 在对应的情况下遍历数组判断所有数是否都满足，若有不满足的，返回无序
	switch (res)
	{
	case ORDERTYPE::ASC:
		for (int index = 1; index < size - 1; index++)
		{
			if (arr[index] >= arr[index + 1]) return ORDERTYPE::UNORDER;
		}
		break;
	case ORDERTYPE::DES:
		for (int index = 1; index < size - 1; index++)
		{
			if (arr[index] <= arr[index + 1]) return ORDERTYPE::UNORDER;
		}
		break;
	case ORDERTYPE::EQUAL:
		for (int index = 1; index < size - 1; index++)
		{
			if (arr[index] != arr[index + 1]) return ORDERTYPE::UNORDER;
		}
		break;
	}

	return res;
	
}
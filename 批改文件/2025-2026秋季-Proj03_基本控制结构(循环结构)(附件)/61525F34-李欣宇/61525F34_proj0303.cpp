#include <iostream>
using namespace std;

int main()
{
	// 1. 初始化程序所需要的变量(键入数num, 非正整数个数count, 最小值num1, 次最小值num2)
	int num{ 0 }, count{ 0 }, min1{ 0 }, min2{ 0 };

	// 2. 通过判断键入数是否为1来决定是否停止键入
	while (num != 1)
	{
		cout << "Enter an integer <= 0, use 1 to stop: ";
		cin >> num;

		// 3. 判断键入数的符号
		// 1) 如果为正整数，则直接结束当前次循环
		if (num > 0) {
			continue;
		}

		// 2) 如果为非正整数，则继续运行下面的代码
		count += 1;

		// 4. 通过比较获得两个最小值(这里先不考虑两者关系)
		if (min1 < min2 && num < min2)
		{
			min2 = num;
		}
		else if (num < min1)
		{
			min1 = num;
		}
	}
	
	// 5. 输出结果
	/* 共有如下输出情况：
	1) 如果输入的非正整数个数为0
	2) 如果输入的非正整数个数为1
	3) 如果输入的非正整数个数大于等于2
		a) 两最小值相等
		b) 两最小值不等
	*/
	switch (count)
	{
	case 0:
		cout << "No non-positive numbers were entered.";
		break;
	case 1:
		cout << count << " non-positive number was entered." << endl;
		cout << "The smallest number is " << min1;
		break;
	default:
		cout << count << " non-positive numbers were entered." << endl;
		if (min1 == min2) 
		{
			cout << "The smallest number is " << min1;
		}
		else
		{
			cout << "The smallest number is " << ((min1 < min2) ? min1 : min2) << endl;
			cout << "The second smallest number is " << ((min1 < min2) ? min2 : min1);
		}
	}
}
//键入非正整数，统计个数、最小的两个数。
#include<iostream>
using namespace std;
int main()
{
	//输入提示
	cout << "Please input some non-positive integers，use 1 to stop: " << '\n';

	//变量说明：num[50]用于存储键入数据，i,j用于控制循环，count用于比较大小
	// item用于统计非正整数的个数，loc_1用于标记1在数组中的位置		
	//min1, min2分别用于标记最小数和第二小数的位置
	int min1 = -1, min2 = -1;		//！ 初值不当，-1有可能是有效数据
	int num[50], i, j, item, loc_1, count;

	//将键入的整数录入数组
	for (i = 0; i < 50; i++)		//! 50个数据限制不合理
	{
		cin >> num[i];
		if (num[i] == 1)
			break;
	}
	loc_1 = i;
	cout << '\n' << '\n';

	//输出输入的数据（<=0 or =1）
	item = 0;
	for (i = 0; i <= loc_1; i++)
	{
		cout << "Enter an integer <= 0,use 1 to stop: " << num[i] << endl;
		//记录有效输入的数据个数
		if (num[i] <= 0 || num[i] == 1)		item++;	
		//找到最小和第二小的数
		count = 0;
		for (j = 0; j <= loc_1 - 1; j++)
			if (num[j] <= 0 && num[i] > num[j])
				count++;
		if (count == 0)
			min1 = i;
		if (count == 1)
			min2 = i;
	}
	cout << '\n';
	//输出非负整数的个数,输出最小和第二小的数
	if (item - 1 == 0)
		cout << "No non-positive numbers were entered." << endl;
	else {
		cout << item - 1 << " non-positive numbers were entered." << endl;
		if (min1 != -1)
			cout << "The smallest number is " << num[min1] << endl;
		if (item - 1 > 1 && min2 != -1)
			cout << "The second smallest number is " << num[min2] << endl;
	}
	return 0;
}
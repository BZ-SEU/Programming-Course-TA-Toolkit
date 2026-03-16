#include <iostream>
using namespace std;

void split(int num, int freq[])
{
	for (int i = 0; i < 10; i++)
	{
		freq[i] = 0;
	}
	while (num != 0)
	{
		int a = num % 10;
		freq[a]++;
		num = num / 10;
	}
	cout << "频度统计结果：" << endl;
	for (int i = 0; i < 10; i++)
	{
		if (freq[i]!=0)
			cout << i << "    "<< freq[i]<<endl;
	}
	cout << "组合后的最大数为：";//通过桶的思想实现计数和去重
	for (int i = 9; i >= 0; i--)
	{
		if (freq[i] != 0)//倒序输入不为0的下标，不会重复
			cout << i;
	}
}

int main()
{
	int input = 0, freq[10] ;
	cout << "请输入一个大于0的数，位数不限：";
	//位数应该有范围吧，否则位数过大会超过int的范围
	cin >> input;
	while (input <= 0)
	{
		cout << "请输入正数，而非0或负数：";
		cin >> input;
	}
	split(input, freq);
	return 0;
}
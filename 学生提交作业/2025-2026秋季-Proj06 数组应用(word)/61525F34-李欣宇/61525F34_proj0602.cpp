#include <iostream>
using namespace std;

void split(int num, int freq[]);

int main()
{
	// 1. 通过程序键入一个大于零的整数
	int num;
	cout << "请输入一个大于0的整数，位数不限：" << endl;
	cin >> num;

	// 2. 判断所输入的整数是否为正数，如不是，则提示重新输入，直到输入的数据为正整数
	while (num <= 0)
	{
		cout << "请输入正数，而非0或负数：" << endl;
		cin >> num;
	}

	// 3. 传入数字和数组接受各位数字的频数
	int freq[10] = { 0 };
	split(num, freq);

	// 4. 统计不为0的数位(count - 频数不为0的数字的个数，nums[] - 从大到小频数不为0的数字的频数，digits[] - 从大到小频数不为0的数字)
	int count = 0, nums[10], digits[10];
	for (int index = 9; index >= 0; index--)
	{
		if (freq[index] != 0)
		{
			nums[count] = freq[index];
			digits[count] = index;
			count++;
		}
	}

	// 5. 输出统计结果和重组最大值
	cout << "频度统计结果：" << endl;
	int max_num = 0;
	for (int index = count - 1; index >= 0; index--)
	{
		int tens = 1;
		cout << digits[index] << "\t" << nums[index] << endl;
		for (int ten = 1; ten <= index; ten++) tens *= 10;
		max_num += tens * digits[count - index - 1];
	}

	cout << "组合后的最大数：" << max_num << endl;
}

void split(int num, int freq[])
{
	while ((num + 9) / 10 != 0)
	{
		for (int digit = 0; digit <= 9; digit++)
		{
			if (num % 10 == digit)
			{
				freq[digit] += 1;
				break;
			}
		}
		num /= 10;
	}
}

/*
组合生成最大没有重复数字的设计思路
	通过新建数组分别记录频数不为0的数字及其频数，并用变量记录个数，再通过遍历存储数字的数组乘以相应的10^n求得重组最大数
*/
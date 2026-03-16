#include<iostream>
using namespace std;
void split(int num, int freq[])
{
	for (int i = 0; i < 10; i++)
	{
		freq[i] = 0;
	}
	int num_ = num;
	do
	{
		num = num_;
		freq[num % 10]++;
		num_ = num / 10;

	} while (num / 10 != 0);
	cout << "频度统计结果：" << endl;
	for (int i = 0; i < 10; i++)
	{
		if (freq[i] != 0)
		{
			cout << i << '\t' << freq[i] << endl;
		}
	}
}

int main()
{
	int num;
	int freq[10];
	cout << "请输入num" << endl;
	cin >> num;
	while (num <= 0)
	{
		cout << "请输入正数，而非0或负数" << endl;
		cin >> num;
	}
	split(num, freq);
	int max=0;
	for (int i = 9; i >= 0; i--)
	{
		if (freq[i] != 0)
		{
			max = max * 10 + i;
		}
	}
	cout << "组合后最大数为" << max << endl;
	system("pause");
	return 0;
}

//倒着遍历数组freq，遇到其内值不为零的项时将已构造的部分值sum*10加上其下标，后继续向前遍历，直到第零项。
#include<iostream>
#include<cmath>
using namespace std;
void split(int num, int freq[]);
int main()
{
	double num;
	cout << "输入一个大于0的整数，位数不限："<<endl;
	cin>>num;
	cout << endl;
	while (num <= 0 || num != int(num)) {
		if (num <= 0)
		{
			cout << "请输入正数，而非0或负数：" << endl;
			cin >> num;
			cout << endl;
		}
		if (num != int(num))
		{
			cout << "请输入正整数数，而非小数或无理数：" << endl;
			cin >> num;
			cout << endl;
		}
	}
		cout << "频度统计结果：" << endl;
		int freq[10];
		split(num,freq);
		for(int i=0;i<=9;i++)
		{
			if(freq[i]>0)
			cout << i << "     " << freq[i] << endl;
		}
		//重新排列
		int sum1 = 0,sum2=0;
		for(int i=0;i<=9;i++)
		{
			if (freq[i] == 0)
				continue;
			if (freq[i] > 0)
			{
				sum1 += i * pow(10, sum2);
				sum2 += 1;
			}
		}
		cout << "组合后的最大数为：" << sum1;
}
void split(int num, int freq[])
{
	for (int i = 0;i<=9;i++)
	{
		freq[i] = 0;
	}
	for(int i=0;;i++)
	{
		freq[num % 10] += 1;
		num /=10;
		if (num == 0)
			break;
	}
}
//从0到9开始筛选在该数中存在的数，每个数只做了一次循环，故不会有重复的数

#include<iostream>
using namespace std;
void spilt(string num, int freq[])
{
	int pos = 0;
	while (num[pos] == '0') pos++;//去除前面的0
	while (pos < num.size())
	{
		int f = num[pos] - '0';
		freq[f]++;
		pos++;
	}
}
int main()
{
	cout << "请输入一个大于0的整数，位数不限：" << endl;
	string num;
	int freq[10];
	cin >> num;
	while (num[0] == '-' || (num[0] == '0' && num.size() == 1)) {
		cout << "请输入正数，而非0或负数：" << endl;
		cin >> num;
	}
	for (int i = 0; i < 10; i++) freq[i] = 0;
	spilt(num, freq);
	cout << "频度统计结果：" << endl;
	for (int i = 0; i < 10; i++)
	{
		if (freq[i]) cout << i << "    " << freq[i] << endl;
	}
	cout << "没有重复数字的最大数为：";
	int ans = 0;
	for (int i = 9; i >= 0; i--) //从大到小扫描，如果数组值不为0，则证明存在，放在后面组成数
	{
		if (freq[i]) {
			ans = ans * 10 + i;
		}
	}
	cout << ans << endl;
	return 0;
}
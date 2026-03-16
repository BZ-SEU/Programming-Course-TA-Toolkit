#include<iostream>
#include<iomanip>
using namespace std;
int main()
{
	char m;
	cin >> m;
	if (m >= 'a' && m <= 'z') m -= 32;
	else if (m > 'Z' || m < 'A') 
	{
		cout << "非法输入" << endl;
		return 0;
	}
	int n = m - 65 + 1, c = n * 2 - 1; //统计最长的一行个数
	for (char i = 'A'; i <= m; i++) //输出上半
	{
		int k = i - 65 + 1;
		for (int j = 1; j <= (c - (k * 2 - 1))/2; j++) cout << " "; //前置空格输出
		for (int j = 1; j <= k; j++)
			cout << i << " ";
		cout << endl;
	}
	for (char i = m - 1; i >= 'A'; i--) //输出下半 与上面基本相同
	{
		int k = i - 65 + 1;
		for (int j = 1; j <= (c - (k * 2 - 1)) / 2; j++) cout << " "; //前置空格输出
		for (int j = 1; j <= k; j++)
			cout << i << " ";
		cout << endl;
	}
}
#include<iostream>
using namespace std;

int main()
{
	char ch;
	cout << "给个字母呗亲" << endl;
	cin >> ch;
	//ASCII码转换大小写,大写字母的ASCII码值比对应小写字母小一个32，故对小写字母减去32得到大写字母
	if (ch >= 'a' && ch <= 'z') 
	{
		ch = ch - 32;
	}
	//打印
	//注意到每一行前面的空格数自上而下先递减至0再递增回去，且第一行空格数为ch-'A',故可用循环控制菱形结构并实现字母递增与递减
	int n = ch - 'A'+1 ;
	for (int i = 0; i <n ; i++) 
	{
		char ch0 = 'A' + i;
		for (int j = 0; j < n - i - 1; j++)
		{
			cout << " ";
		}
		for (int p = 0; p < i + 1; p++)
		{
			cout << ch0 << " ";
		}
		cout << endl;
	}
	//与上半部分原理相同，稍作修改即可
	for (int i = 0; i < n; i++)
	{
		char ch0 = ch - i-1;
		for (int j = 0; j < i+1; j++)
		{
			cout << " ";
		}
		for (int p = 0; p < n-i-1; p++)
		{
			cout << ch0 << " ";
		}
		cout << endl;
	}
}
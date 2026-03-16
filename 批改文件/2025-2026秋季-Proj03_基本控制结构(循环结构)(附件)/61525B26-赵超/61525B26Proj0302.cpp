#include <iostream>
using namespace std;

int main()
{
	char input,output;
	int i = 1, j = 1;
	cout << "enter a letter:";
	cin >> input;
	if (input > 96)
		input = input - 32;//使用ASCII码进行大小写转换
	int num = input - 64;
	for (i = 1; i <= num; i++)
	{
		output = 65+ i - 1;
		for (j = 1; j <= num - i; j++)
		{
			cout << ' ';
		}
		for (int j = 1; j <= i; j++)
		{
			cout << output<<" ";
		}
		if (j = i + 1)
			cout << endl;
	}
	for (i = 1; i <= num-1; i++)
	{
		output = 65 + num-i-1;
		for (j = 1; j <= i; j++)
		{
			cout << ' ';
		}
		for (int j = 1; j <= num-i; j++)
		{
			cout << output << " ";
		}
		if (j = i + 1)
			cout << endl;
	}
}
//question2 通过ASCII码的增加和减少实现字母的递增和递减
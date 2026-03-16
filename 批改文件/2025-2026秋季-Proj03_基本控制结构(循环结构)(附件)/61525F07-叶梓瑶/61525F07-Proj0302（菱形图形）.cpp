//打印英文字母图形
#include<iostream>
#include<limits>
using namespace std;
int main()
{
	cout << "请输入一个英文字母：";
	char letter, letter0 = 'A';
	//字符型变量输入检查
	while(1)
	{
	if(cin>>letter)			//! 注意代码缩进格式
		break;
	else		
	{
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(),'\n');
		cout << "错误输入！" << endl;
		return 1;
	}	
	}

	//实现大小写字母转换
	if (letter > 96)
		letter -= 32;
	//英文字母输入检查
	if (!((letter >= 'A' && letter <= 'Z')))
	{
		cout << "错误输入！" << endl;
		return 1;
	}
	int i;
	//实现各行间字母的依次增加
	for (letter0; letter0 <= letter; letter0++) 
	{
		int r = (int)letter0 + 1 - 65;
		int j = (int)letter - letter0;
		//输出空格，控制居中对齐
		for (i = 0; i < j; i++)
			cout << ' ';
		//控制输出字母的数量
		for (i = 0; i < r; i++)
			cout << ' ' << letter0;
		cout << '\n';

	}
	letter0 = letter - 1;
	//实现各行间字母的依次减小
	for (letter0; letter0 >= 'A'; letter0--) 
	{
		int r = (int)letter0 + 1 - 65;
		int j = (int)letter - letter0;
		//输出空格，控制居中对齐
		for (i = 0; i < j; i++)
			cout << ' ';
		//控制输出字母的数量
		for (i = 0; i < r; i++)
			cout << ' ' << letter0;
		cout << '\n';

	}

	return 0;
}

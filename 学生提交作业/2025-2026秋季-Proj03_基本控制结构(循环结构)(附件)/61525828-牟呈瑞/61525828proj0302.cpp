#include<iostream>
using namespace std;
int main()
{
	char a,output='A',initial_char;
	cout << "Enter a letter"<<'\t';
	cin >> a;//输入变量
	initial_char = a;//记录初始变量
	if (a > 122 || (a < 97 && a>90) || a < 65)//判断字母输入正确
	{
		cout << "字母输入错误";
		return 0;
	}
	if (a >= 97 && a <= 122)//调整大小写
		a = a - 32;
	for(a;a>=65;--a)//输出上三角部分的循环
	{
		int i = a - 65;
		for (;i > 0;i--)//输出字母前的空格
			cout << " ";
		for(i=output;i-64>0;i--)//输出字母及间隔
			cout << " " << output;
		i--;
		output++;
		cout << '\n';//换行
	}
	output-=2;
	for (a;a < initial_char;a++)//输出下三角部分的循环
	{
		int j = a - 63;
		for (;j > 0;j--) // 输出字母前的空格
			cout << " ";
		for (j = output;j - 64 > 0;j--) //输出字母及间隔
			cout << " " << output;
		j--;
		output--;
		cout << '\n';//换行
	}
	return 0;
}
/*利用ascii码判断大小写，再将小写字母减去相应数变为大写
利用循环变量i的i++或i--*/
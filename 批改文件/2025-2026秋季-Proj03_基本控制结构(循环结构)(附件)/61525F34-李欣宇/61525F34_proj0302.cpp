#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
	// 1. 通过键盘键入最中央一行的字母（大写和小写字母）
	char final_letter;
	cout << "请输入图形最中央一行的字母：";
	cin >> final_letter;

	// 2. 判断键入的字母（通过ASCII统一转化为大写字母）
	if (final_letter >= 'a' && final_letter <= 'z')
	{
		final_letter -= ('a' - 'A');	// 利用字母ASCII码的差值转化
	}

	// 3. 根据键入字母输出对应图案

	// 1) 上半部分
	for (char letter = 65; letter <= final_letter; letter++)	// 通过直接循环char类型的变量实现字母增加
	{
		// 通过导入iomanip实现行前缩进（通过空格的递推关系得到setw中的参数）
		cout << setw((final_letter - letter + 1) * 3 - 1);
		for (int count = 1; count <= letter - 64; count++)
		{
			cout << letter << "     ";
		}
		cout << endl;
	}

	// 2) 下半部分
	for (char letter = final_letter - 1; letter >= 65; letter--)
	{
		cout << setw((final_letter - letter + 1) * 3 - 1);
		for (int count = 1; count <= letter - 64; count++)
		{
			cout << letter << "     ";
		}
		cout << endl;
	}

	/*
	 补充说明一下我setw()中参数的数法
	 每两个相同字母的空格数为5，则有：
	    A			--起始为第4格
	 B     B

	       A		--起始为第7格
	    B     B		--起始为第4个
	 C     C     C
	 ...

	 空格数 = 3 * (末 - 初 + 1) + 1
	 */
}
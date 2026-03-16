#include<iostream>
#include<iomanip>
using namespace std;
int main()
{
	char letter;
	std::cout << "请输入字母" << endl;
	cin >> letter;
	char letter1 = 'A';
	char letter2;
	if (letter > 122 || letter < 65)
	{
		std::cout << "输入的不是字母，请重新输入" << endl;
	}
	else
	{
		if (letter > 96)//(1)通过ASCII码判断字母是大写还是小写，并且减去32使得小写转为大写。同理，加上32即为大写转小写。
		{
			letter = letter - 32;
		}
		int k = letter - 64;
		for (int i = 0; i < k; i++)
		{
			std::cout << setw(2*(k-i));
			for (int j = 0; j <= i; j++)
			{
				std::cout << letter1 << setw(4);
			}
			letter1++;
			std::cout << '\n';
		}
		letter2 = letter1 - 2;
		for (int i = k-1; i >0; i--)
		{
			std::cout << setw(2 * (1+k-i));
			for (int j = i; j>0; j--)
			{
				std::cout << letter2 << setw(4);
			}
			letter2--;
			std::cout << '\n';
		}
	}

	system("pause");
	return 0;

}
//第一小问在上面
//（2)使用双重循环，第一重循环循环行数的同时使字母ASCII码+1，第二重循环循环字母出现次数。
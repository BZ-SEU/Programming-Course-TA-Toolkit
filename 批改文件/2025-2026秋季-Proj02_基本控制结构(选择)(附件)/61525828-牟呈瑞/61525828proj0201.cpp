#include<iostream>
using namespace std;
int main()
{
	int a, b, c;
		cin >> a >> b >> c;		//？ 输入应给出必要的提示信息
		if (a == b && a == c)
			cout << "三者都相等" ;
		else
			if (a != b && a != c&& b != c)
				cout << "三者都不相等" ;
			else
				cout << "其中两者相等";		//？ 按题意，应判断哪两个相等
		return 0;
}
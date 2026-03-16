//拉基计算器
#include<iostream>
#include<string>
using namespace std;

int main()
{
	double a = 0, b = 0, c = 0;
	char ch;
	cout << "这是一台非常低能的计算器，只能进行最最最简单的整数加减乘除(不是整数也无伤大雅）。请谨慎使用。" << endl;
	cout << "你想算啥子嘞" << endl;
	cin >> a >> ch >> b;


	//switch初体验
	switch (ch) {
	case '+':c = a + b;
		break;
	case'-':c = a - b;
		break;
	case'*':c = a * b;
		break;
	case'/':if (b == 0) {
		cout << "你在算什么啊彦祖" << endl;
		return 0;
	}
		   c = a / b;
		   break;
	default:cout << "故意找茬来了是吧" << endl;
	}


		//还得学点新东西
		string x = (a < 0) ? "(" + to_string(a) + ")" : to_string(a);		//？ 缩进格式
		string y = (b < 0) ? "(" + to_string(b) + ")" : to_string(b);
		string z = (c < 0) ? "(" + to_string(c) + ")" : to_string(c);
		cout << x << ch << y << "=" << z << endl;

		return 0;
	
}
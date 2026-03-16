//输入三个整数比较相等情况
#include <iostream>
using namespace std;

int main() {
	double num1, num2, num3;//使用double接收输入值,防止输入非整数出错
	cout << "请输入三个整数（非整数将向下取整）：";
	cin >> num1 >> num2 >> num3;
	num1 = static_cast<int>(num1);
	num2 = static_cast<int>(num2);
	num3 = static_cast<int>(num3);//进行三次整形,将输入用int整型截断取整
	if (num1 == num2 && num2 == num3)
		cout << "三个整数均相等" << endl;
	else {
		if (num1 == num2 || num2 == num3 || num1 == num3)
			cout << "三个整数中有两个相等" << endl;		//? 细化结果
		else
			cout << "三个整数均不相等";
	}
	return 0;
}

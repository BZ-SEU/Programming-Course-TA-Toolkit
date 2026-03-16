// 整数除法运算. 实现运算结果商各种形式输出
// 向零取整(trunc)，向上取整（ceil）、向下取整（floor）、四舍五入（round）的除法运算
// 例：
// 15 / 9
//    商：1.66667, trunc:1, ceil : 2, floor : 1, round : 2
// - 15 / 9
//    商： - 1.66667, trunc : -1, ceil : -1, floor : -2, round : -2
// - 9 / -4
//    商：2.25, trunc : 2, ceil : 3, floor : 2, round : 2
// 9 / -4
//    商： - 2.25, trunc : -2, ceil : -2, floor : -3, round : -2


#include<iostream>
#include<cmath>

int main() {
	using namespace std;
	float dividend;
	float divisor;
	//  添加代码1：定义被除数，除数


	// 键盘输入被除数，除数
	cout << "Enter dividend and divisor: ";
	cin >> dividend >> divisor;
	float quotient = dividend / divisor;
	// 添加代码2： 实现运算结果商各种形式输出
	cout << "Entered dividend and divisor" << dividend << divisor<<endl;
	cout << "Real quotient:" << quotient<<endl;
	cout << "Integer quotient:(trunc)" << trunc(quotient)<<endl;
	cout << "Integer quotient:(ceil)" << ceil(quotient)<<endl;
	cout << "Integer quotient:(floor)" << floor(quotient)<<endl;
	cout << "Integer quotient:(round)" << round(quotient)<<endl;

	return 0;
}
// 为什么突然写了这个代码？虽然写得不错，但是提示词还有待改进，可以多打一些空格
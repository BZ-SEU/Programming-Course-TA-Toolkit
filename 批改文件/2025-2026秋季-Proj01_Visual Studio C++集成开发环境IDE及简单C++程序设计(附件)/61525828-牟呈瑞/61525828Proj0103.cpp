#include<iostream>
using namespace std;
const float PI = 3.14; // 会用const float定义常量PI，非常棒
int main()
{
	float s, r, v, m; // 为什么下面缩进了
		cout << "Enter r"; // 用英文书写，很好，但是输入一般用input而不是enter
		cin >> r;
		v = 4.0 / 3 * PI * r * r * r; // 这里4/3会被当成整数运算，结果是1，应该写成4.0/3或者4/3.0。可以用手算一下答案看看是不是匹配
		s = 4 * PI * r * r;
		m = v * 7.8;
		cout << "Radius r:" << r << endl;
		cout << "Ball surface area:" << s << endl;
		cout << "Ball volume:" << v << endl;
		cout << "Ball mass:" << m << endl;
		return 0;
}
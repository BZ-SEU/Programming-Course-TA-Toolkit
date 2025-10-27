#include<iostream>
using namespace std;

int main() {
	int a, b, c, d, e,f,g;
	cout << "输入五科成绩:";
	cin >> a >> b >> c >> d >> e; // 可以加入一定的鲁棒性测试，比如判断输入的成绩是否在0-100之间，是否是数字等
	f = a + b + c + d + e; // 计算总成绩，总成绩可以用sum表示，尽量不要把变量名设置地太简单，容易搞不清
	g = f / 5; // 同上，而且这里出现了精度损失，因为平均数可以是小数，但你定义了它是int，而且这个除法也不对。 
	cout << "平均成绩为：" << g << endl;
	return 0;
}
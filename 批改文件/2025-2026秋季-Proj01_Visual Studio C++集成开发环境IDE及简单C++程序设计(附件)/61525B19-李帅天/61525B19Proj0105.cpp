#include<iostream>
using namespace std;

float main() // 为什么写float？
{
	float a, b, c, d, e,average;
	cout << "请输入五门课程的成绩：";
	cin >> a >> b >> c >> d >> e; // 可以增加这个输入的检测，保证成绩在0-100之间
	average = (a + b + c + d + e) / 5; // 这里的5可以写成5.0，防止出现整数除法精度问题
	cout << "平均成绩为：" << average<<endl;
	return 0;
}
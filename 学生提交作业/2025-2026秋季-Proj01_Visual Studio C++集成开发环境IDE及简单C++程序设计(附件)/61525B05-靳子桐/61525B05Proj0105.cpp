//若学生学习了5门课程，从键盘上键入各门课程的成绩，计算平均成绩并输出。
#include <iostream>
using namespace std;
int main()
{
	float a, b, c, d, e;     //5门课程成绩
	float average;
	cout << "输入各门课程的成绩：";
	cin >> a >> b >> c >> d >> e;
	average = (a + b + c + d + e) / 5;
	cout << "您的平均成绩为：" << average << endl;
	return 0;
}
//若学生学习了5门课程，从键盘上键入各门课程的成绩，计算平均成绩并输出。
#include <iostream>
using namespace std;
int main()
{
	float a, b, c, d, e;     //5门课程成绩（可以尝试利用数组的方式存储）
	float average;
	cout << "输入各门课程的成绩：";
	cin >> a >> b >> c >> d >> e; // 可以加入输入有效性检查，如果输入非数字则提示重新输入
	if (cin.fail()) {
		cout << "输入无效，请重新输入数字。" << endl;
		return 1; // 结束程序
	}
	// 如果输入数字范围有限制，可以在这里添加范围检查
	// 例如：if (a < 0 || a > 100) { cout << "成绩必须在0到100之间。" << endl; return 1; }
	average = (a + b + c + d + e) / 5;
	cout << "您的平均成绩为：" << average << endl;
	return 0;
}
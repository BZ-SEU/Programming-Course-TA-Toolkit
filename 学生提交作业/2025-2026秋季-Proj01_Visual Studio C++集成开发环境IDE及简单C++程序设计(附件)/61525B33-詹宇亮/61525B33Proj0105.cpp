//求学生的平均成绩
#include<iostream>
using namespace std;
int main()
{
	float a, b, c, d, e, x;
	cout << "请分别输入五科成绩:";
	cin >> a >> b >> c >> d >> e;
	x = (a + b + c + d + e) / 5;
	cout << "平均成绩为:" << x << endl;
	return 0;
}
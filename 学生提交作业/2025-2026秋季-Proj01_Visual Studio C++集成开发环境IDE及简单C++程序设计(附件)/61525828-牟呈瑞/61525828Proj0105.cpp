#include<iostream>
using namespace std;

int main()
{
	float a, b, c, d, e, average;
	cout << "输入五门课程成绩a,b,c,d,e";
	cin >> a >> b >> c >> d >> e;
	average = (a + b + c + d + e) / 5;
	cout << "平均成绩：" << average << endl;
	return 0;
}

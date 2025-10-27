#include<iostream>
using namespace std;

float main()
{
	float a, b, c, d, e,average;
	cout << "请输入五门课程的成绩：";
	cin >> a >> b >> c >> d >> e;
	average = (a + b + c + d + e) / 5;
	cout << "平均成绩为：" << average<<endl;
	return 0;
}
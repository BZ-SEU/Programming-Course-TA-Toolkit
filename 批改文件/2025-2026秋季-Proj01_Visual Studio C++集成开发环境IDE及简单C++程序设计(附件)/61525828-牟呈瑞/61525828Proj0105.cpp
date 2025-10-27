#include<iostream>
using namespace std;

int main()
{
	float a, b, c, d, e, average;
	cout << "输入五门课程成绩a,b,c,d,e";
	cin >> a >> b >> c >> d >> e; // 这里可以尝试一下数组的表达方式。
	// 在输入之后，可以判断一下输入的成绩是否在合理范围内。
	// 例如：if(a<0 || a>100) cout<<"输入错误";
	average = (a + b + c + d + e) / 5;
	cout << "平均成绩：" << average << endl;
	return 0;
}

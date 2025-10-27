//计算一个学生的五门学科成绩的平均成绩
#include<iostream>
using namespace std;
int main() {
	double a, b, c, d, e, score{}, average;
	cout << "请分别输入该学生的五门学科成绩:";
	cin >> a >> b >> c >> d >> e;
	score = a + b + c + d + e;
	average = score / 5.0;
	cout << "average:" << average << endl;
	return 0;
}
/*
计算学生的平均成绩。若学生学习了5门课程，从键盘上键入各门课程的成绩，计算平均成绩并输出。
*/

#include "iostream"
using namespace std;

int main(){
	// 声明五门课程的成绩和平均数
	double g1, g2, g3, g4, g5;
	double avg;

	// 输入五门课程的成绩
	cout << "Input the grade of each project：" << endl;
	cin >> g1 >> g2 >> g3 >> g4 >> g5;

	// 求五门课程的平均数并输出
	avg = (g1 + g2 + g3 + g4 + g5) / 5;
	cout << "The average grade of 5 projects is " << avg << endl;

}
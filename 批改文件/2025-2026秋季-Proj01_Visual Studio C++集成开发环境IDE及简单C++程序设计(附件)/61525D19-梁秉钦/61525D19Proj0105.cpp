#include<iostream>
using namespace std;
int main() {
	float grade1, grade2, grade3, grade4, grade5;
	cout << "请分别输入5门课程的成绩:";
	cin >> grade1 >> grade2 >> grade3 >> grade4 >> grade5;
	float AverageGrade = (grade1 + grade2 + grade3 + grade4 + grade5) / 5.0;
	cout << "平均成绩为:" << AverageGrade;
	return 0;
}
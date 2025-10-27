#include <iostream>
using namespace std;

int main() {
	double equal, score0, score1=0, score2=0, score3=0, score4=0;
	cout << "请输入该学生的5门课程成绩(每个数据间用空格隔开): ";
	cin >> score0 >> score1 >> score2 >> score3 >> score4;//数据不多,就不用数组了
	equal = (score0 + score1 + score2 + score3 + score4) / 5.0;
	cout << "该学生的五门课程平均成绩为: " << equal; // 后面可以加一个endl
}
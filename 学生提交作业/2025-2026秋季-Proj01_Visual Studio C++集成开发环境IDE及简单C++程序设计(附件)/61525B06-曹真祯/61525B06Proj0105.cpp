#include <iostream>
using namespace std;

int main() {
	double score1, score2, score3, score4, score5;
	cout << "请依次输入5门课程的成绩：";
	cin >> score1 >> score2 >> score3 >> score4 >> score5;
	double average = (score1 + score2 + score3 + score4 + score5) / 5.0;
	cout << "平均成绩为：" << average << endl;
	return 0;
}
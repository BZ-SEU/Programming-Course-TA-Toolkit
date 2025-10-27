#include <iostream>
using namespace std;

int main() {
	double score1, score2, score3, score4, score5; // 可以考虑用数组来存储成绩
	cout << "请依次输入5门课程的成绩：";
	cin >> score1 >> score2 >> score3 >> score4 >> score5; // 输入成绩时可以进行判断，确保输入的是有效的数字且在合理范围内
	double average = (score1 + score2 + score3 + score4 + score5) / 5.0;
	cout << "平均成绩为：" << average << endl; // 整个程序的提示词写得非常好
	return 0;
}
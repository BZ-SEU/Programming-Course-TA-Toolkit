//计算学生的五门学科成绩的平均值的方法二
#include<iostream>
using namespace std;
int main() {
	double score, sum = 0, average{},i=0;
	cout << "请输入五门学科的成绩" << endl;
	while (i <= 4  ){
		cin >> score;
		sum += score;
		i = i + 1;
	}
	average = sum / 5;
	cout << "五门成绩的平均成绩为：" << average << endl;
	return 0;
}
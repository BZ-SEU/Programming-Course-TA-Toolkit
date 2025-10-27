#include <iostream>
using namespace std;
int main()
{
	double S1, S2, S3, S4, S5, a;      //Si为各课程成绩，a为平均成绩
	cout << "请输入五门课程成绩:" << endl;
	cin >> S1 >> S2 >> S3 >> S4 >> S5;
	a = (S1 + S2 + S3 + S4 + S5) / 5;
	cout <<"平均成绩为:" << a << endl;
	return 0;
}
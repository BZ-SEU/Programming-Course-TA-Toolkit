//计算平均成绩
#include<iostream>
using namespace std;

int main() {
	double x1, x2, x3, x4, x5, mean1;
	cout << "Please key in your scores:";
	cin >> x1 >> x2 >> x3 >> x4 >> x5;
	mean1 = (x1 + x2 + x3 + x4 + x5) / 5;
	cout << "Your average score is " << mean1 << endl;
	return 0;
}
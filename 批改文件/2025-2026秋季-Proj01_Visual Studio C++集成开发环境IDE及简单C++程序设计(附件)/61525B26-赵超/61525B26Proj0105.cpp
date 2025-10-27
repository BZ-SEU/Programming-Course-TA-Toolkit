#include <iostream>
using namespace std;

int main() {
	float a, b, c, d, e,average; // 可以尝试一下数组
	cout << "输入五门成绩："<<endl;
	cin >> a >> b >> c >> d >> e;
	average = (a + b + c + d + e) / 5;
	cout << "你的平均成绩为：" << average << endl;
	return 0;
}

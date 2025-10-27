#include<iostream>
using namespace std;

int main() {
	int a, b, c, d, e,f,g;
	cout << "输入五科成绩:";
	cin >> a >> b >> c >> d >> e;
	f = a + b + c + d + e;
	g = f / 5;
	cout << "平均成绩为：" << g << endl;
	return 0;
}
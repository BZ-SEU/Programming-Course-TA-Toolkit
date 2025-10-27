#include<iostream>
using namespace std;
double r;				//！ 不应定义全局变量
double PI = 3.1415926;	
double s;
double v;
double m;
int main() {
	cout << "请输入半径r=" << endl;
	cin >> r;
	s = 4 * PI * r * r;
	v = 4 * PI * r * r * r / 3;
	m = 7.8 * v;
	cout << "radius=" << r << endl;
	cout << "surface area=" << s << endl;
	cout << "volume=" << v << endl;
	cout << "mass=" << m << endl;
		return 0;			//！ 代码缩进错误，以下多余的空行应删除




}
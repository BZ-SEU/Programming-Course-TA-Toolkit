//直角坐标到极坐标的转换
#include <iostream> 
using namespace std;
#include<cmath>
#include<string>
double Pi = 3.1415926;

int main() {
	cout << "输入直角坐标：";
	double a = 0, b = 0, r = 0, t = 0, theta = 0;
	string position = "0";
	cin >> a >> b;
	r = sqrt(a * a + b * b);
	t = atan2(b, a) * 180 / Pi;
	//使theta范围在0-360
	if (t < 0) {
		theta = t + 360;
	}
	else {
		theta = t;
	}
	//给出该点在直角坐标系中的位置信息
	if (a == 0 and b == 0) {
		position = "origin";
	}
	else if (a == 0) {
		position = "Y axis";
	}
	else if (b == 0) {
		position = "X axis";
	}
	else if (a > 0 and b > 0) {
		position = "First quadrant";
	}
	else if (a < 0 and b>0) {
		position = "Second quadrant";
	}
	else if (a < 0 and b>0) {
		position = "Third quadrant";
	}
	else {
		position = "Fourth quadrant";
	}
	cout << "(" << r << "," << theta << ")@" << position;
	return 0;
}
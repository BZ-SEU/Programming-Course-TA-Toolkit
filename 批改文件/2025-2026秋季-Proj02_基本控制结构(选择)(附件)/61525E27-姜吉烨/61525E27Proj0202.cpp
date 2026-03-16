//实现直角坐标系与极坐标的转换
#include<iostream>
#include<cmath>
using namespace std;
int main() {
	double x, y;
	cout << "请输入直角坐标：(_,_)";
	cin >> x >> y;
	double r = sqrt(x * x + y * y);
	double pi = acos(-1);
	if (x == 0 && y == 0) {
		cout << "极坐标：（0,任意度数）,位置：位于原点" << endl;
	}
	if (x == 0 && y > 0) {
		cout << "极坐标：（" << r << ',' << "90°）, 位置：y轴的正半轴" << endl;
	}
	if (x == 0 && y < 0) {
		cout << "极坐标：（" << r << ',' << "270°）, 位置：y轴的负半轴" << endl;
	}
	if (x > 0 && y == 0) {
		cout << "极坐标：（" << r << ',' << "0°）, 位置：x轴的正半轴" << endl;
	}
	if (x < 0 && y == 0) {
		cout << "极坐标：（" << r << ',' << "180°）, 位置：x轴的负半轴" << endl;
	}
	else {
		double theta = atan2(y,x) * (180 / pi);
		if (theta < 0) {
			theta += 360;
		}
		if (x > 0 && y > 0) {
			cout << "极坐标：（" << r << ',' << theta << "°）, 位置：第一象限";
		}
		if (x > 0 && y < 0) {
			cout << "极坐标：（" << r << ',' << theta << "°）, 位置：第四象限";
		}
		if (x < 0 && y > 0) {
			cout << "极坐标：（" << r << ',' << theta << "°）, 位置：第二象限";
		}
		if (x < 0 && y < 0) {
			cout << "极坐标：（" << r << ',' << theta << "°）, 位置：第三象限";
		}
	}
	return 0;
}
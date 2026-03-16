#include <iostream>
#include <cmath>
using namespace std;
int main() {
	double x, y, theta;
	const double pi = acos(-1);
	cout << "请输入点的横坐标和纵坐标x,y" << endl;
	cin >> x >> y;
	double z = x * x + y * y;
	double r = sqrt(double(z));
	if (x == 0 && y == 0) {
		theta = 0;
		cout << "直角坐标(0,0)---->极坐标(0,0)@Origin" << endl;

	}
	if (x == 0 && y != 0) {
		if (y > 0) {
			theta = 90;
			cout << "直角坐标(" << x << "," << y << ")---->极坐标(" << y << "," << theta << ")@Y axis" << endl;

		}
		if (y < 0) {
			theta = 270;
			cout << "直角坐标(" << x << "," << y << ")---->极坐标(" << -y << "," << theta << ")@Y axis" << endl;
		}
	}
	if (x != 0 && y == 0) {
		if (x > 0) {
			theta = 0;
			cout << "直角坐标(" << x << "," << y << ")---->极坐标(" << x << ",0)@Y axis" << endl;
		}
		if (x < 0) {
			theta = 180;
			cout << "直角坐标(" << x << "," << y << ")---->极坐标(" << -x << ",180)@Y axis" << endl;
		}
	}
	if (x > 0 && y > 0) {
		theta = atan(double(y / x)) * 180 / pi;
		cout << "直角坐标(" << x << "," << y << ")---->极坐标(" << r << "," << theta << ")@ First quadrant" << endl;
	}
	if (x > 0 && y < 0) {
		theta = 360 - atan(double(-y / x)) * 180 / pi;
		cout << "直角坐标(" << x << "," << y << ")---->极坐标(" << r << "," << theta << ")@ Fourth quadrant" << endl;
	}
	if (x < 0 && y>0) {
		theta = 180 - atan(double(-y / x)) * 180 / pi;
		cout << "直角坐标(" << x << "," << y << ")---->极坐标(" << r << "," << theta << ")@ Second quadrant" << endl;
	}
	if (x < 0 && y < 0) {
		theta = 180 + atan(double(y / x)) * 180 / pi;
		cout << "直角坐标(" << x << "," << y << ")---->极坐标(" << r << "," << theta << ")@ Second quadrant" << endl;
	}




	return 0;
}
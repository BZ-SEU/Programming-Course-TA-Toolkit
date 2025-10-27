#include<iostream>
#include<cmath>
const double PI = std::acos(-1);
using namespace std;
int main() {
	cout << "输入一个直角坐标(x,y)(输入x y)";
	double x, y;
	cin >> x >> y;
	double r = sqrt(x * x + y * y);
	double theta = atan2( y, x);
	cout << "直角坐标（" << x << ", " << y << ")--->" << "极坐标（" << r;
	if (x > 0 && y > 0) {
		cout << ", " << theta * 180 / PI << ") @ " << "First quadrant\n";
	}
	else if (x < 0 && y>0) {
		cout << ", " << 180 + theta * 180 / PI  << ") @ " << "Second quadrant\n";
	}
	else if (x < 0 && y < 0) {
		cout << ", " << theta * 180 / PI + 360 << ") @ " << "Third quadrant\n";
	}
	else if (x > 0 && y < 0) {
		cout << ", " << 360 + theta * 180 / PI  << ") @ " << "Fourth quadrant\n";

	}
	else if (x == 0 && y == 0) {
		cout << ", " << 0 << ") @ " << "Origin\n";
	}
	else if (x == 0 && y>0) {
		cout << ", " << 90 << ") @ " << "Y axis\n";
	}
	else if (x == 0 && y < 0) {
		cout << ", " << 270 << ") @ " << "Y axis\n";
	}
	else if (y == 0 && x < 0) {
		cout << ", " << 180 << ") @ " << "X axis\n";
	}
	else {
		cout << ", " << 0 << ") @ " << "X axis\n";
	}
	return 0;
}
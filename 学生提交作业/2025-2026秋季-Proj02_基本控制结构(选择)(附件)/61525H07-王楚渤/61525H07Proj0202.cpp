#include<iostream>
#include<cmath>
using namespace std;
int main() {
	double x, y, r, theta;
	cout << "请分别输入直角坐标系横纵坐标" << endl;
	cin >> x >> y;
	r = sqrt(x * x + y * y);
	if (x < 0) {
		theta = 180 / 3.1415926 * atan(y / x) + 180;
	}
	else if (y > 0) {
		theta = 180 / 3.1415926 * atan(y / x);
	}
	else {
		theta = 180 / 3.1415926 * atan(y / x) + 360;
	}
	cout << "极坐标为" << '(' << r << ',' << theta << ')' << endl;
	return 0;
}

#include <iostream>
#include <cmath>
const double PI = 3.1415926;
using namespace std;

int main() {
	double x, y;
	cout << "请输入直角坐标(x, y)：";
	cin >> x >> y;
	double r = sqrt(x * x + y * y);
	double theta_rad = atan2(y, x);
	double theta = theta_rad * 180 / PI;
	if (theta < 0) {
		theta += 360;
	}

	// 判断位置
	string position;
	if (x == 0 && y == 0) {
		position = "原点";
	}
	else if (x == 0) {
		position = "Y轴";
	}
	else if (y == 0) {
		position = "X轴";
	}
	else if (x > 0 && y > 0) {
		position = "第一象限";
	}
	else if (x < 0 && y > 0) {
		position = "第二象限";
	}
	else if (x < 0 && y < 0) {
		position = "第三象限";
	}
	else {
		position = "第四象限";
	}

	// 输出结果（保留三位小数）
	cout << "极坐标：(" << r << ", " << theta << ") " << position << endl;

	return 0;
}
#include<iostream>
#include<cmath>
#include<iomanip>
#include<string>
using namespace std;
int main(){
	double x, y;
	cout << "请输入直角坐标： ";
	cin >> x >> y;

	double theta, r, pi, degree;
	r = sqrt(x * x + y * y);
	pi = 3.1415926535897;
	string position;

	if (x == 0 && y == 0) {
		theta = 0;
		position = "原点";
	}
	else if (x == 0) {
		position = "y轴";
		if (y > 0) {
			theta = pi / 2;
		}
		else {
			theta = 3 * pi / 2;
		}
	}
	else if (y == 0) {
		position = "x轴";
		if (x > 0) {
			theta = 0;
		}
		else {
			theta = pi;
		}
	}
	else {
		theta = atan2(y, x);
		if (theta < 0) {
			theta += 2 * pi;
		}
		if (x > 0 && y > 0) {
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
	}
	degree = theta * 180 / pi;
	cout << fixed << setprecision(6);
	cout << setw(10)<<"极坐标: (" <<setw(10)<< r << ", " << degree << ")" << endl;
	cout << "位置: " << position << endl;
	return 0;
}
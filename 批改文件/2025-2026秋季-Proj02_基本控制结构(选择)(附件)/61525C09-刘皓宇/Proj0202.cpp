#include<iostream>
#include<cmath>
using namespace std;
const double PI = 3.14159265358979;
int main() {
	double x, y, r, theta;
	cout << "请输入直角坐标x,y:";
	cin >> x >> y;
	r = sqrt(x * x + y * y);
	theta = atan2(x, y) * 180 / PI;		//?  应为：atan2(y, x)
	if (theta < 0)
		theta = theta + 360;
	else theta = theta;			//? 可省
	cout << "对应极坐标为：（" << r << "," << theta << ")"<<endl;
	return 0;
}
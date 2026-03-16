#include <iostream>
#include <cmath>
using namespace std;

int main() {
	double x, y, r, theta, t;
	cout << "输入直角坐标（x,y):" << endl;
	cout << "x:" << endl;
	cin >> x;
	cout << "y:";
	cin >> y;                 //分别输入x,y
	r = sqrt(pow(x, 2) + pow(y, 2));            //计算r		//? 采用 x*x  计算
	theta = atan2(y, x)*180/3.1415926535;
	if (theta < 0)
		theta = theta + 360;
	else
		theta = theta;             //计算theta,并把theta转换为正确格式
	cout << "极坐标为：(" << r << " \n," << theta << ")" << endl;	//? 结果不完整
	return 0;
}
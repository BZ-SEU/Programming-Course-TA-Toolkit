#include<iostream>
#include<cmath>
#include<string>
using namespace std;

int main() {
	double x, y;
	double theta;
	double pi = acos(-1);//得到pi
	cout << "请输入直角坐标（x，y）：" << endl;
	cin >> x >> y;
	double r = sqrt(x * x + y * y);//计算r
	string arr[5];//定义一个空间为5的字符串函数
	int i = 0;
	arr[0] = " @First quadrant";
	arr[1] = " @Second quadrant";
	arr[2] = " @Third quadrant";
	arr[3] = " @Fourth quadrant";
	arr[4] = " @X axis";//分别对应几种情况
	if (x == 0) {  //x为0，不能直接y/x计算的情况
		if (y == 0)
			cout << "极坐标 （0，0）@Origin" << endl;
		if (y > 0)
			cout << "极坐标（" << r << ",90) @Y axis" << endl;
		if (y < 0)
			cout << "极坐标（" << r << ",270) @Y axis" << endl;
	}
	else {//其他各种情况
		if (x > 0 && y > 0)
			i = 0, theta = atan(y / x)*180/pi;
		if (x < 0 && y > 0)
			i = 1, theta = atan(0-x / y)*180/pi + 90;
		if (x < 0 && y < 0)
			i = 2, theta = atan((0-y) / (0-x))*180/pi + 180;
		if (x > 0 && y < 0)
			i = 3, theta = atan(y / x)*180/pi;
		if (x > 0 && y == 0)
			i = 4, theta = 0;
		if (x < 0 && y == 0)
			i = 4, theta = 180;
		cout << "极坐标（" << r << "，" << theta << "）" << arr[i] << endl;

	}
}
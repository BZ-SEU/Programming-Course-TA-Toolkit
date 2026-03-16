//直角坐标转化极坐标
#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;

int main() {
	double x, y,z, r, theta;
	cout << "直角坐标横坐标x的值： " << "直角坐标纵坐标y的值： ";
	cin >> x >> y;
	z=(x * x )+( y * y);
	r = sqrt(z);
	theta = atan(y / x)*180/3.1415926;		//？ 可能有除0 错误
	if (theta < 0)theta += 360;
	else theta = theta;		//？  可省略
	if (r == 0)cout << "点在零点上";			
	else{
		cout << "对应极坐标为：" << "(" << r << "," << theta << ")";
		if (theta == 0 || theta == 180)cout << "点在x轴上";
		else if (theta == 90 || theta == 270)cout << "点在y轴上";
		else if (theta < 90 && theta>0)cout << "点在第一象限";
		else if (theta < 180 && theta>90)cout << "点在第二象限";
		else if (theta < 270 && theta>180)cout << "点在第三象限";
		else cout << "点在第四象限";
	}
	return 0;
}
#include<iostream>
#include<cmath>
using namespace std;
double Pi = 3.1415926;
int main()
{
	double a = 0, b = 0, r = 0, t = 0;
	cout << "请输入x坐标：";
	cin >>a ;
	cout << "请输入y坐标：";
	cin >> b;
	r = sqrt (a * a + b * b);
	t = atan2( b, a)*180/Pi;
	if (t < 0) 
		t = t + 360;
	if (a == 0 || b == 0||(a ==0&&b==0))
		cout <<"("<<r <<","<< t <<")" << ((a == 0&&b!=0) ? "@Y axis" : (b==0&&a!=0)?"@X axis":"@Origin") << endl;
	else if (a > 0)
		cout <<"("<<r<<","<< t<<")" << (b > 0 ? "@First quadrant" : "@Fourth  quadrant") << endl;
	else if (a< 0)
		cout << "("<<r<<"," <<t<<")" << (b< 0 ? "@Third quadrant" : "@Second quadrant") << endl;
	return 0;
}
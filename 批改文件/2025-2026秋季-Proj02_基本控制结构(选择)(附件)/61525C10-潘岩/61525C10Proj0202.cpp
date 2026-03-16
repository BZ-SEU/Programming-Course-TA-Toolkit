#include<iostream>
#include<cmath>
using namespace std;
const double PI = acos(-1.0);
int main()
{
	double x, y;
	cout << "请输入直角坐标:";
	cin >> x >> y;//输入x,y
	double r = sqrt(x * x + y * y);
	double o = atan2(y, x);
	double t = o * 180 / PI;//弧度转角度
	if (t < 0) t += 360;
	cout << r << " " << t << endl;
	//输出象限位置有何意义 纯纯判断 难道根据极坐标看不出来吗
	//只是让你们熟悉一下判断语句的使用，可以根据角度判断象限位置，也可以根据x,y判断象限位置
	double f = t / 90;
	int m = floor(f);
	if (r == 0)
	{
		cout << "原点" << endl;
		return 0;
	}
	string s1[4] = { "x正","x负","y正","y负" };
	string s2[4] = { "第一象限","第二象限","第三象限","第四象限" };
	if (f == m)
		cout << s1[m] << endl;
	else
		cout << s2[m] << endl;
	return 0;
}
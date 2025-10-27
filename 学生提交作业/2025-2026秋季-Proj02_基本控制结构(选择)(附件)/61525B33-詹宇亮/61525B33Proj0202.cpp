//将直角坐标变为极坐标
#include<iostream>
#include<cmath>//核心数学函数
using namespace std;
int main()
{
	double x, y, r, theta;//定义变量
	const double pi = 3.1415926;//确定重要常量数值
	cout << "请依次输入直角坐标(x,y)中x,y:";
	cin >> x >> y;
	r = sqrt((x * x + y * y));
	if (x == 0 and y == 0)
		theta = 0;
	else
	{
		if (x == 0 and y > 0)
			theta = pi / 2;
		else if (x == 0 and y < 0)
			theta = 3 * pi / 2;
		else if (x > 0 and y >= 0)
			theta = atan((y / x));
		else if (x < 0)
			theta = pi + atan((y / x));
		else
			theta = 2 * pi + atan((y / x));
	}
	//先用弧度便于描述，分情况依次讨论，确保角度范围与题目要求一致
	theta = theta / pi * 180;
	//转为角度以符合题目要求
	cout << "极坐标为:" << "(" << r << "," << theta << ")" << endl;

	//定量输出点在坐标系内位置
	if (x == 0 and y == 0)
		cout << "该点位于原点" << endl;
	else if (x == 0 and y > 0)
		cout << "该点位于y轴正半轴" << endl;
	else if (x == 0 and y < 0)
		cout << "该点位于y轴负半轴" << endl;
	else if (x > 0 and y == 0)
		cout << "该点位于x轴正半轴" << endl;
	else if (x < 0 and y == 0)
		cout << "该点位于x轴负半轴" << endl;
	else if (x > 0 and y > 0)
		cout << "该点位于第一象限" << endl;
	else if (x < 0 and y > 0)
		cout << "该点位于第二象限" << endl;
	else if (x < 0 and y < 0)
		cout << "该点位于第三象限" << endl;
	else
		cout << "该点位于第四象限" << endl;
	//定性输出点在坐标系内位置
	return 0;
}
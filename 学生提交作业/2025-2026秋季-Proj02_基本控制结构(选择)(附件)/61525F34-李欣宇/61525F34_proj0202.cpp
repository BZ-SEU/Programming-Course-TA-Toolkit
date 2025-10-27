#include <iostream>
#include <cmath>
using namespace std;

/*
直角坐标到极坐标的转换，并给出该点在极坐标系和直角坐标系中的位置信息。
要求：
	a) 极角（0 <= theta < 360°）；
	b) 考虑直角坐标系中的点包括：I,II,III,IV 象限、X轴、Y轴、原点等7种情况

*/
int main()
{
	// 创建直角坐标，并输入
	double xAxis, yAxis;
	cout << "Please enter the position: " << endl;
	cin >> xAxis >> yAxis;

	// 计算转化为极坐标后的长和角
	double r, theta;
	r = sqrt(xAxis * xAxis + yAxis * yAxis);
	theta = (atan2(yAxis, xAxis) / acos(-1)) * 180;
	if (theta < 0)
	{
		theta += 360;
	}

	// 输出坐标的转化信息
	cout << "直角坐标：(" << xAxis << ", " << yAxis << ") -> 极坐标: (" << r << ", " << theta << ")\t";

	// 输出直角坐标信息
	if (xAxis == 0 && yAxis == 0)
	{
		cout << "@ Origin" << endl;
	}
	else if (xAxis == 0 && yAxis != 0)
	{
		cout << "@ Y Axis" << endl;
	}
	else if (xAxis != 0 && yAxis == 0)
	{
		cout << "@ X Axis" << endl;
	}
	else if (xAxis > 0 && yAxis > 0)
	{
		cout << "@ First quadrant" << endl;
	}
	else if (xAxis < 0 && yAxis > 0)
	{
		cout << "@ Second quadrant" << endl;
	}
	else if (xAxis < 0 && yAxis < 0)
	{
		cout << "@ Third quadrant" << endl;
	}
	else if (xAxis > 0 && yAxis < 0)
	{
		cout << "@ Fourth quadrant" << endl;
	}

	return 0;
}
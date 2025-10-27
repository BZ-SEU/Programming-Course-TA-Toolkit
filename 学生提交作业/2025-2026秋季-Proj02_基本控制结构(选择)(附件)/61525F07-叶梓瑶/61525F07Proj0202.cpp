//直角坐标到极坐标的转换
//并给出该点在直角坐标系中的位置信息
#include<iostream>
#include<iomanip>
#include<cmath>
#include<string>
using namespace std;
const double PI = 3.14159;
int main()
{
	cout << "请输入该点的直角坐标(横，纵):";
	double x, y, r, theta;
	cin >> x >> y;
	r = sqrt(x * x + y * y);
	string loc;
	
	//讨论x轴、y轴和原点的情况
	//当x==0，即在y轴时
	if ( !x )
	{
		loc = " Y axis";
		theta = (y > 0) ? 90 : 270;
		if (y == 0)
		{
			theta = 0;
			loc = " Origin";
		}
	}
	
	else
		theta = atan(y / x)*180/PI;
	//当x!=0
	//当y==0，即在x轴时
	
	if ( x &&!y )
	{
		loc = " X axis";
		theta = (x > 0) ? 0 : 180;
	}
	
	//分类讨论四个象限的情况
	else if (x && y)
	{
		switch (1 * (x > 0 && y > 0) + 2 * (x < 0 && y > 0) + 3 * (x < 0 && y < 0) + 4 * (x > 0 && y < 0))
		{
		case 1:
			loc = " First quadrant";
			break;
		case 2:
			loc = " Second quadrant";
			theta += 180;
			break;
		case 3:
			loc = " Third quadrant";
			theta += 180;
			break;
		case 4:
			loc = " Fourth quadrant";
			theta += 360;
			break;
		}
	}
	//输出坐标
	cout << "直角坐标 ( " << x << " , " << y << ")";
	cout << "--->" << std::fixed << std::setprecision(5) << " 极坐标 ( " << r << " , " << theta << ")";
	cout << "  @" << loc << endl;
		
	return 0;
}
//输入球的半径，分别计算球的表面积、体积和质量
#include <iostream> 
using namespace std;
const float density = 7.8;
const float PI = 3.1415926;
int main()
{
	float r = 0, s = 0, v = 0, m = 0;//定义4个实型
	cout << "Input r:";
	cin >> r;//输入球的半径
	cout << "Radius r:" << r << endl;//输出半径
	s = 4 * PI * r * r;//计算表面积
	cout << "Ball surface area:" << s << endl;//输出表面积
	v = 4.0 / 3.0 * PI * r * r * r;//计算体积
	cout << "Ball volume:" << v << endl;//输出体积
	m = v * density;//计算密度
	cout << "Ball mass:" << m << endl;//输出密度
	return 0;
}
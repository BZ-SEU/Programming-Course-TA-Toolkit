//求球的表面积、体积和质量
#include<iostream>
using namespace std;
const float PI = 3.1415926f;
const float ROU = 7.8f;
int main()
{
	float r, s, v, m;
	cout << "Input r:";
	cin >> r;
	s = 4 * PI * r * r;
	v = 4 * PI * r * r * r / 3;
	m = ROU * v;
	cout << "Radius r:" << r << endl;
	cout << "Ball surface area:" << s << endl;
	cout << "Ball volume:" << v << endl;
	cout << "Ball mass:" << m << endl;
	return 0;
}
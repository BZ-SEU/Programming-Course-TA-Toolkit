#include<iostream>
using namespace std;
const float PI = 3.1415926f,  p = 7.8;
int main()
{
	float r, s, v, m;
	cout << "Enter r:";
	cin >> r;
	s = 4 * PI * r * r;
	v = 4 * PI * r * r * r / 3;
	m = v * p;
	cout << "Radius r:" << r;
	cout << "Ball surface area:" << s;
	cout << "Ball volume:" << v; // 多加一些换行符，使得输出更美观
	cout << "Ball mass:" << m <<endl;
	return 0;
}
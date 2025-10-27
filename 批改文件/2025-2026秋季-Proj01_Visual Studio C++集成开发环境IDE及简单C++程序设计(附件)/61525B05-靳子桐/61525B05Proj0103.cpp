//输入球的半径，分别计算球的表面积、体积和质量，假设球的密度为7.8.
#include <iostream>
using namespace std;
const float D = 7.8f;
const float PI = 3.14f;
int main()
{
	float r, s, V, M;
	cout << "Radius r:";
	cin >> r;
	s = 4 * PI * r * r;
	V = 4 * PI * r * r * r / 3; // 这种方式规避了整数除法的问题，非常好
	M = D * V;
	cout << "Ball surface area:" << s << endl;
	cout << "Ball voulume:" << V << endl;
	cout << "Ball mass:" << M << endl;
	return 0;

}
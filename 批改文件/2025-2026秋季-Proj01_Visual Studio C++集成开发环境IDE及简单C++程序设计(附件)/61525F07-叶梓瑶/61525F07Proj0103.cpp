//Input the radius of the sphere, and then calculate the surface area, volume and mass.
#include<iostream>
using namespace std;
const float PI = 3.1415926f;
int main()
{	float r, S, V, m;
	cout << "Please input the radius:";
	cin >> r;
	//input the radius
	S = 4 * PI * r * r;
	V = 4 * PI * r * r * r / 3;
	m = V * 7.8;			//？ :float字面常量加f，避免类型转换warning
	//calculate respectively
	cout << "Ball surface:" << S << endl;
	cout << "Ball volume:" << V << endl;
	cout << "Ball mass:" << m << endl;
	return 0;
}
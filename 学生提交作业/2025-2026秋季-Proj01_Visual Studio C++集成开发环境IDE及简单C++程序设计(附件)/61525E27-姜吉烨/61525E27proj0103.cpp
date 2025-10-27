//算球的表面积，体积和质量
#include<iostream>
#include<cmath>
using namespace std;
int main() {
	const double PI = acos(-1);
	const double g = 7.9;
	double r, SurfaceArea, volume, mass;
	cout << "请输入球的半径：";
	cin >> r;
	SurfaceArea = 4 * PI * r * r;
	volume = (4 / 3.0) * PI * r * r * r;
	mass = g * volume;
	cout << "Radius r:" << r << endl;
	cout << "Ball Surface Area:" << SurfaceArea << endl;
	cout << "Ball volume:" << volume << endl;
	cout << "Ball mass:" << mass << endl;
	return 0;
}
#include <iostream>
using namespace std;
int main() {
	float Radius, SurfaceArea, Volume, Mass;
	float Density=7.8;			//！ float字面常量加f，避免warning
	cout << "radius";
	cin >> Radius;
	//scanf_s("radius:%f", &Radius);		//! 删去无效语句，
	SurfaceArea = 4 * 3.14 * Radius * Radius;
	Volume = 4 * 3.14 * Radius * Radius * Radius / 3;
	Mass = Volume * Density;
	printf("Radius r:%f\n", Radius);		//! 采用C++流，处理I/O
	printf("Ball surface area:%f\n", SurfaceArea);
	printf("Ball volume:%f\n", Volume);
	printf("Ball mass:%f\n", Mass);
	return 0;
}
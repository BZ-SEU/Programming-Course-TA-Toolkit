#include <iostream>
using namespace std;
int main() {
	float Radius, SurfaceArea, Volume, Mass;
	float Density=7.8;
	cout << "radius";
	cin >> Radius;
	//scanf_s("radius:%f", &Radius);
	SurfaceArea = 4 * 3.14 * Radius * Radius;
	Volume = 4 * 3.14 * Radius * Radius * Radius / 3;
	Mass = Volume * Density;
	printf("Radius r:%f\n", Radius);
	printf("Ball surface area:%f\n", SurfaceArea);
	printf("Ball volume:%f\n", Volume);
	printf("Ball mass:%f\n", Mass);
	return 0;
}
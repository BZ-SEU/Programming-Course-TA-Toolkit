#include <iostream>
using namespace std;

int main()
{
	int radius, surfaceArea, volume, mass;
	cout << "ÊäÈë°ë¾¶radius:";
	cin >> radius;
	surfaceArea = 4 * 3.14 * radius * radius;
	volume = (4.0 / 3.0) * 3.14 * radius * radius * radius;
	mass = 7.8 * volume;
	cout << "Radius r:" << radius << "Ball surface area : " << surfaceArea << "Ball volume:" << volume << "Ball mass;" << mass << endl;
	return0
}

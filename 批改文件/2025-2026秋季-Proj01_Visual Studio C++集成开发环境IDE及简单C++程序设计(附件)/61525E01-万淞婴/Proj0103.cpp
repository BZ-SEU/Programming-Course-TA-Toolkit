#include<iostream>
#include<cmath>
using namespace std;
constexpr float PI = 3.1415926f;

int main()
{
	int r;
	cout << "ÊäÈë°ë¾¶r£º";
	cin >>r;
	float area, volume, mass;
	area=4 * PI * r * r;
	volume=4 * PI * r * r * r / 3;
	mass=7.8 * volume;		//! 7.8f
	cout << "Radius r:" << r << endl;
	cout << "Ball Surface area:" << area << endl;
	cout << "Ball volume:" << volume << endl;
	cout << "Ball mass:" << mass << endl;
	return 0;

}
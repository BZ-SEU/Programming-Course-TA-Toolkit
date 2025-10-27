#include<iostream>
using namespace std;

int main()
{
	double r, area, volumn, mass;
	cout << "Enter r:";
	cin >> r;
	area = 4 * 3.14159 * r * r;
	volumn = 3.14159 * r * r * r * 4 / 3;
	mass = volumn * 7.8;
	cout << "Radius r:" << r << "  ;Ball surface area:" << area << "  ;Ball volumn:" << volumn << "  ;Ball mass:" << mass << endl;
	return 0;
}
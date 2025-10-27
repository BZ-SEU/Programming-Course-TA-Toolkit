#include <iostream>
#include <cmath>
using namespace std;

int main() {
	const double Pi = 3.1415926;
	const double Rho = 7.8;
	double radius;

	cout << "Input Radius r:";
	cin >> radius;

	double surface_area = 4 * Pi * radius * radius;
	double volume = 4.0 / 3.0 * Pi * radius * radius * radius; // 规避了整数除法的问题，非常好
	double mass = Rho * volume;

	cout << "Radius r:" << radius << endl;
	cout << "Ball surface area:" << surface_area << endl;
	cout << "Ball volume:" << volume << endl;
	cout << "Ball mass:" << mass << endl;

	return 0;
}
#include<iostream>
using namespace std;
int main() {
	float radius, density;
	const float PI = 3.1415926;		//! float字母常量应3.1415926f，或定义类型为double
	cout << "请输入半径和密度:" <<  endl;
	cin >> radius >> density;		//! 密度用常量即可
	float surface = 4 * PI * radius * radius;
	float volume = 4.0 / 3.0 *PI* radius * radius * radius;
	float mass = volume * density;
	cout << "Radius r:" << radius << endl;
	cout << "Ball surface area:" << surface << endl;
	cout << "Ball volume:" << volume << endl;
	cout << "Ball mass:" << mass << endl;
	return 0;
}

#include<iostream>
using namespace std;
int main() {
	const float PI = 3.1416;			// 改为：3.1416f, 或定义double 
	float radius, density;
	cout << "请输入球的半径和密度：" << endl;
	cin >> radius >> density;
	float volume = 4.0 / 3.0 * PI * radius * radius * radius;
	float mass = volume * density;
	float surface = 4 * PI * radius * radius;
	cout << "Radius r:" << radius << endl;
	cout << "Ball volume:" << volume << endl;
	cout << "Ball mass:" << mass << endl;
	cout << "Ball surface:" << surface << endl;
	return 0;
}
/*
输入球的半径，分别计算球的表面积、体积和质量，假设球的密度为 7.8, 输出计算结果，包括：球半径、表面积、体积及重量。
要求：
1） 球的半径从键盘输入，输入时有合适的提示信息；
2） 输出结果格式为：
	Radius r: ×××
	Ball surface area: ×××
	Ball volume: ×××
	Ball mass:×××

*/

#include "iostream"
using namespace std;

int main() {
	// 定义常量π
	const double PAI = 3.14159;
	const double DENSE = 7.8;
	// 初始化半径，表面积，体积和质量
	double radius, area, volume, mass;

	// 输入球的半径
	cout << "请输入球的半径：" << endl;
	cin >> radius;

	// 计算球的表面积、体积和质量
	area = 4 * PAI * radius * radius;
	volume = (4.0 / 3.0) * PAI* radius* radius* radius;
	mass = DENSE * volume;

	// 输出计算结果
	cout << "Radius r : " << radius << endl;
	cout << "Ball surface area : " << area << endl;
	cout << "Ball volume : " << volume << endl;
	cout << "Ball mass : " << mass << endl;

	return 0;
}
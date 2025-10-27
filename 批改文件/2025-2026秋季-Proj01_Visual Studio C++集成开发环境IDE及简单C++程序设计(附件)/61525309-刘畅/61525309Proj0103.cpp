#include <iostream>
using namespace std;

int main()
{
	int radius, surfaceArea, volume, mass; // int表示的是整数，需要计算的可能是小数，应该用float或者double
	cout << "输入半径radius:";
	cin >> radius;
	surfaceArea = 4 * 3.14 * radius * radius;
	volume = (4.0 / 3.0) * 3.14 * radius * radius * radius; // 因为你定义了volume是int类型，所以这里的计算结果会被强制转换成整数，导致精度丢失
	mass = 7.8 * volume;
	cout << "Radius r:" << radius << " Ball surface area : " << surfaceArea << " Ball volume:" << volume << " Ball mass:" << mass << endl; // 你应该会发现输出的都是整数
	cout << "Radius r:" << radius << endl;
	cout << " Ball surface area : " << surfaceArea << endl;
	cout << " Ball volume:" << volume << endl;
	cout << " Ball mass:" << mass << endl; // 这样分开输出会更清晰
	return 0;
}

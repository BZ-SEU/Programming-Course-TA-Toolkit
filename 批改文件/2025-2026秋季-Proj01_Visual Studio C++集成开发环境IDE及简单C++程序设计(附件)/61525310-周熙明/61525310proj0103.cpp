#include<iostream>
using namespace std;

int main() {
	int r, rho, pi, a, v, m; // 这些变量大部分都是小数，你用int类型存储不合适，应该用float或者double
		rho = 7.8; // 虽然你定义了rho是小数，但由于你定义的是int类型，所以这里会被强制转换成整数7
	pi = 3.14;
	
	cout << "输入半径r：";
	cin >> r;

	a = 4 * pi * r * r;
	v = a * r / 3; // 当你/3时，3也是整数，所以这里会进行整数除法，结果会被强制转换成整数，应该用/3.0
	m = v * rho;
	cout << "Radius r:" << r; // 这里缺少换行符，输出会连在一起，可以用endl或者'\n'
	cout << "Ball surface area:" << a;
	cout << "Ball volume:" << v;
	cout << "Ball mass:" << m;
	return 0;
}
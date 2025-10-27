#include <iostream>

using namespace std;
int main() {
	double r, Area, Pi{3.1415926535897932384626}, Volume, Mass, Density{7.8};//为啥我pi都这么精确了输出结果还是保留了4~5位小数啊?
	cout << "请输入球的半径喵: ";
	cin >> r;
	cout << "收到,计算中喵 " << '\n';
		Area = 4 * Pi * r * r;
		Volume = 4.0 / 3.0 * Pi * r * r * r;
		Mass = Volume * Density;
		cout << "Radius r: " << r << '\n';
		cout << "Ball Surface Area: "<< Area << '\n';
		cout << "Ball Volume: "<< '\t' << Volume << '\n';
		cout << "Ball Mass: " << '\t' << Mass << '\n';
	cout << "计算完了喵 ";
}

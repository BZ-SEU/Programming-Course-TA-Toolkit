#include <iostream>
#include <iomanip>  // 需要包含这个头文件提升输出精度

using namespace std;
int main() {
	double r, Area, Pi{3.1415926535897932384626}, Volume, Mass, Density{7.8};//为啥我pi都这么精确了输出结果还是保留了4~5位小数啊?
	cout << "请输入球的半径喵: ";
	cin >> r;
	cout << "收到,计算中喵 " << '\n';  // 因为你的代码计算很快，一般不需要写这个，如果以后你写很复杂计算很慢的代码可以加这一行
		Area = 4 * Pi * r * r;
		Volume = 4.0 / 3.0 * Pi * r * r * r;
		Mass = Volume * Density;
		cout << "Radius r: " << r << '\n';
		cout << "Ball Surface Area: "<< Area << '\n';
		cout << "Ball Volume: "<< '\t' << Volume << '\n';
		cout << "Ball Mass: " << '\t' << Mass << '\n';
	cout << "计算完了喵 ";

	// 关于你提到的输出精度问题，可以使用下面的方法来设置输出的精度
	cout << fixed << setprecision(10);
	cout << "Radius r: " << r << endl;  // 设置输出为固定小数点格式，且保留10位小数，默认值就是你说的留了4~5位小数
	cout << "Ball Surface Area: "<< Area << endl;
	cout << "Ball Volume: " << Volume << endl;
	cout << "Ball Mass: " << Mass << endl;

	return 0; // 这个不要忘了写
}

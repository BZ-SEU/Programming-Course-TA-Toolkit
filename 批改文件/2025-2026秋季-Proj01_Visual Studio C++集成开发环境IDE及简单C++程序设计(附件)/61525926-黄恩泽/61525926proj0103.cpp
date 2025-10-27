#include <iostream>
using namespace std;
const float PI = 3.1415926535f;
const float q = 7.8f;

int main() {
	int r, s, v, m; // 这些数据很多都可以是小数，如果你定义位int类型，可能会丢失精度，可以考虑用float或者double类型
	cout << "输入r:";
	cin >> r;
	s = 4 * PI * r * r;
	v = 4 * PI * r * r * r / 3; // 这里的除法如果r是int类型，3也是int类型，那么结果也是int类型，可能会丢失精度，可以把3改成3.0
	m = v * q;
	cout << "Radius r :" << r << "Ball surface area:" << s << "Ball volume:" << v << "Ball mass:" << m << endl;
	// 多加几个换行符，让输出更美观，比如 endl
	cout << "Radius r :" << r << endl;
	cout << "Ball surface area:" << s << endl;
	cout << "Ball volume:" << v << endl;
	cout << "Ball mass:" << m << endl;
	return 0;
}
#include <iostream>
using namespace std;
const float PI = 3.1415926535f;
const float q = 7.8f;

int main() {
	int r, s, v, m;
	cout << "ÊäÈër:";
	cin >> r;
	s = 4 * PI * r * r;
	v = 4 * PI * r * r * r / 3;
	m = v * q;
	cout << "Radius r :" << r << "Ball surface area:" << s << "Ball volume:" << v << "Ball mass:" << m << endl;
	return 0;
}
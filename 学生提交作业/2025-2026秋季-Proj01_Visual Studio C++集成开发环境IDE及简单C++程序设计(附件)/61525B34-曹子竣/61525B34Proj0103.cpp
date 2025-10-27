#include<iostream>
namespace std;

int main() {
	double r, s, v, m;
	cout << "ÇòµÄ°ë¾¶ÊÇ£º";
	cin >> r;
	s = 4 * 3.14 * r * r;
	v = 4 * 3.14 * r * r * r / 3;
	m = 7.8 * v;
	cout << "Radius r:" << r << endl;
	cout << "Ball surface area:" << s << endl;
	cout << "Ball volume:" << v << endl;
	cout << "Ball mass:" << m << endl;
	return 0;
}
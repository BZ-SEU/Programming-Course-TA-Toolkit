#include<iostream>
using namespace std;

int main() {
	int r, rho, pi, a, v, m;
		rho = 7.8;
	pi = 3.14;
	
	cout << "ÊäÈë°ë¾¶r£º";
	cin >> r;

	a = 4 * pi * r * r;
	v = a * r / 3;
	m = v * rho;
	cout << "Radius r:" << r;
	cout << "Ball surface area:" << a;
	cout << "Ball volume:" << v;
	cout << "Ball mass:" << m;
	return 0;
}
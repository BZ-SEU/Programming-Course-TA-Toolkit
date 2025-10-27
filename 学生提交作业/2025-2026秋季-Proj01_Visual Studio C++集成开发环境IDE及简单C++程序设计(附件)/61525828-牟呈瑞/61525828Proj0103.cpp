#include<iostream>
using namespace std;
const float PI = 3.14;
int main()
{
	float s, r, v, m;
		cout << "Enter r";
		cin >> r;
		v = 4 / 3 * PI * r * r * r;
		s = 4 * PI * r * r;
		m = v * 7.8;
		cout << "Radius r:" << r << endl;
		cout << "Ball surface area:" << s << endl;
		cout << "Ball volume:" << v << endl;
		cout << "Ball mass:" << m << endl;
		return 0;
}
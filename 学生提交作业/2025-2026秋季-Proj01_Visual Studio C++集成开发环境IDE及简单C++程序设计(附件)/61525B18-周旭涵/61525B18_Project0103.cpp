#include<iostream>
using namespace std;

int main()
{
	float r = 0;
	cout << "ÇëÊäÈë°ë¾¶r " << endl;
	cin >> r;
	double PI = 3.14159;
	double s, v, w;
	s = PI * 4 * r * r;
	v = 4 * PI * r * r * r / 3;
	w = 7.8 * v;
	cout << "Radius r: " << r << endl;
	cout << "Ball surface area: " << s<< endl;
	cout << "Ball volume: " << v << endl;
	cout << "Ball mass: " << w<< endl;

	system("pause");
	return 0;
}
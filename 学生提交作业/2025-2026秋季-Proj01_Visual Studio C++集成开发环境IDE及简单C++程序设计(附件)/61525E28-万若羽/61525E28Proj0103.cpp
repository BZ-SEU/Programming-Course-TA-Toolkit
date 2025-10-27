#include<iostream>
#include<cmath>
using namespace std;
int main() {
	const float pi = 3.14;
	const float density = 7.8;
	float r, s, v, m;
	cout<< "ÊäÈëÔ²µÄ°ë¾¶:";
	cin >> r;
	s = pi * 4 * r * r;
    v = 4 * pi * r * r * r / 3;
	m = density * v;
	cout << "Radius r;" << r << endl;
	cout << "Ball surface area;" << s << endl;
	cout << "Ball volume;" << v<< endl;
	cout << "ball mass;" << m << endl;
	return 0;


}
#include <iostream>
using namespace std;

int main()
{
	float r,s,v,m;
	cout << "ÊäÈë°ë¾¶r£º"; // ÔõÃ´ÖÐÓ¢ÎÄ»ìÔÓ
	cin >> r;
	s = 4 * 3.14 * r * r;
	v = 3.14 * r * r * r * 4 / 3;
	m = 7.8 * v;
	cout << "Radius r:" << r<<endl;
	cout << "Ball surface area:" <<s<< endl;
	cout << "Ball volume:" << v<<endl;
	cout << "Ball mass:" << m << endl;
	return 0;
}
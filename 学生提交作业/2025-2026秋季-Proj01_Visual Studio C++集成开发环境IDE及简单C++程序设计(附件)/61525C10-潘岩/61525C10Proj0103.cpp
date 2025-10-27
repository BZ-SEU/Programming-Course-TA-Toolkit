#include <iostream>
using namespace std;
const double Pi = 3.14159;
int main() 
{
	double r{0};
	cout << "ÇëÊäÈëÔ²µÄ°ë¾¶:" ;
	cin >> r;
	double s{ 0 }, v{ 0 }, m{ 0 };
	s = 4 * Pi * r * r;
	v = 4.0 / 3.0 * Pi * r * r * r;
	m = 7.8 * v;
	cout << "Radius r:" << r << endl;
	cout << "Ball surface area:" << s << endl;
	cout << "Ball volume:" << v << endl;
	cout << "Ball mass:" << m << endl;
	return 0;
}
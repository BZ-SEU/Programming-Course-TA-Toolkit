#include<iostream>
namespace std; // it should be 'using namespace std;'

int main() {
	double r, s, v, m;
	cout << "��İ뾶�ǣ�?";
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
// i can't fine the coding format, so i write English. For the next time, please use UTF-8.
//用二分法求解方程的根
#include<iostream>
#include<cmath>
using namespace std;

int main() {
	double a, b, c, d;
	cout << "给出一元三次方程的各项系数" << endl;
	cin >> a >> b >> c >> d;
	int i;
	for (i = -10; i <= 9; i++) {
		double l = i * 1.0, r = (i + 1) * 1.0;
		double j = (a * l * l * l + b * l * l + c * l + d) * 1.0, k = (a * r * r * r + b * r * r + c * r + d) * 1.0;
		if (j == 0) {
			cout << l << " ";
		}
		if (i == 9 && k == 0) {
			cout << r << " ";
		}
		if (j * k < 0) {
			while (1) {
				double x = (l + r) / 2.0;
				double m = a * x * x * x + b * x * x + c * x + d;
				if (m == 0) {
					cout << x << " ";
				}
				else if (m * j < 0) {
					r = x;
					k = m;
				}
				else if (m * k < 0) {
					l = x;
					j = m;
				}
				double err = fabs(m);
				if (err < 1e-10) {
					cout << x << " ";
					break;
				}
			}
		}
	}
}
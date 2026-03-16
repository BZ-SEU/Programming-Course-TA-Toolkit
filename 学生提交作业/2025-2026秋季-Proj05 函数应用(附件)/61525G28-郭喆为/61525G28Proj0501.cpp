#include<iostream>
#include<cmath>
#include<iomanip>
#include<algorithm>
using namespace std;
void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2) {
	double x1 = 0, x2 = 0;
	double x1_new = 0, x2_new = 0;
	double error = 1;
	double eps = 1e-6;
	int count = 0;
	do {
		x1_new = (b1 - a12 * x2) / a11;
		x2_new = (b2 - a21 * x1) / a22;
		error = fabs(x1_new - x1) >= fabs(x2_new - x2) ? fabs(x1_new - x1): fabs(x2_new - x2);
		x1 = x1_new;
		x2 = x2_new;
		count++;
		if (count > 100000) { cout << "нч╫Б" << endl; break; }
	} while (error >= eps);
	if (count <= 100000) { cout <<"x1=" << x1 << "  x2=" << x2; }
}
int main() {
	double a11, a12, b1, a21, a22, b2;
	cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;
	Jacobi(a11, a12, b1, a21, a22, b2);
}
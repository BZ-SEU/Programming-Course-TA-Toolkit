#include <iostream>
#include <cmath>
using namespace std;

void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2) {
    double x1 = 0.0, x2 = 0.0;
    const double eps = 1e-6;
    double x1_new, x2_new;
    double error;
    do {
        x1_new = (b1 - a12 * x2) / a11;
        x2_new = (b2 - a21 * x1) / a22;

        error = max(fabs(x1_new - x1), fabs(x2_new - x2));

        x1 = x1_new;
        x2 = x2_new;

    } while (error >= eps);
    cout << "x1=" << x1 << " x2=" << x2 << endl;
}

int main() {
    double a11, a12, b1, a21, a22, b2;
    cout << "请依次输入a11x1+a12x2=b1  a21x1+a22x2=b2中的a11 a12 b1 a21 a22 b2：";
    cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;
    Jacobi(a11, a12, b1, a21, a22, b2);
    return 0;
}
#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

double f(double x) {
    return 1.0 / x;
}

int integral_trapez(double a, double b, double eps, double& result) {
    if (a <= 0 || b <= 0) {
        result = 0;
        return 0;
    }

    bool reverse = false;
    if (b < a) {
        swap(a, b);
        reverse = true;
    }

    int n = 1;
    double h = (b - a) / n;
    double sum = 0.5 * (f(a) + f(b)) * h;
    double prev_sum = sum;

    while (true) {
        n *= 2;
        h = (b - a) / n;
        sum = 0.5 * (f(a) + f(b));

        for (int i = 1; i < n; i++) {
            double x = a + i * h;
            sum += f(x);
        }
        sum *= h;

        if (fabs(sum - prev_sum) < eps) {
            break;
        }
        prev_sum = sum;
    }

    if (reverse) {
        result = -sum;
    }
    else {
        result = sum;
    }
    return n;
}

int main() {
    double a = 1;
    double b[] = { 3, 0, 10.65, 0.25, 10000, 1, -1 };
    int len = sizeof(b) / sizeof(b[0]);
    cout << fixed << setprecision(4);

    for (int i = 0; i < len; i++) {
        double result;
        int n = integral_trapez(a, b[i], 1e-3, result);
        cout << "[" << a << ", " << b[i] << "]\t";

        if (a <= 0 || b[i] <= 0) {
            cout << "积分值：无解\t分割数：-";
        }
        else {
            cout << "积分值：" << result << "\t分割数：" << n;
        }
        cout << endl;
    }
    return 0;
}
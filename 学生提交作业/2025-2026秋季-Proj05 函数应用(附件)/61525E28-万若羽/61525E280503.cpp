#include <iostream>
#include <cmath>
using namespace std;

double f(double x) {return 1.0 / x;}
int integral_trapez_recur(double a, double b, double eps, double preSum, int n, double& result) {
    double h = (b - a) / n;
    double sum = 0;
    for (int i = 0; i < n; ++i) {
        double x0 = a + i * h;
        double x1 = x0 + h;
        sum += (f(x0) + f(x1)) * h / 2.0;
    }
    if (fabs(sum - preSum) <= eps || n > 1000000) {
        result = sum;
        return n;
    }
    return integral_trapez_recur(a, b, eps, sum, n * 2, result);
}
int integral_trapez(double a, double b, double eps, double& result) {
    if (a <= 0 || b <= 0) {
        result = 0;
        return 0;
    }
    bool is = (0 < b && b < a);
    if (is) {
        double t = a;
        a = b;
        b = t;
    }
    int n = 1;
    double h = (b - a) / n;
    double firstSum = (f(a) + f(b)) * h / 2.0;
    n = integral_trapez_recur(a, b, eps, firstSum, n * 2, result);
    if (is) {
        result = -result;
    }
    return n;
}

int main() {
    double a = 1.0;
    double Arr[] = { 3.0, 0.0, 10.65, 0.25, 10000.0, 1.0, -1.0 };
    double eps = 1e-3;
    for (int i = 0; i < 7; ++i) {
        double b = Arr[i];
        double res;
        int n = integral_trapez(a, b, eps, res);
        cout << "[" << a << ", " << b << "]\t";
        if (a <= 0 || b <= 0) {
            cout << "积分值：无解";
        }
        else {
            cout << "积分值：" << res << "\t分割数：" << n;
        }
        cout << endl;
    }
    return 0;
}

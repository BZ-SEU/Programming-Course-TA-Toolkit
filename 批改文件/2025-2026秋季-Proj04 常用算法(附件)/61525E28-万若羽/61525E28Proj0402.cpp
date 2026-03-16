#include <iostream>
#include <cmath>
#include <iomanip> // 笔误注意。

using namespace std;

int main() {
    double a, b, c, d;
    cout << "请输入一元三次方程的系数a,b,c,d:" << endl;
    cin >> a >> b >> c >> d;

    int rootcount = 0;
    double roots[3] = { 0.0, 0.0, 0.0 };

    for (double i = -10; i <= 10; ++i) {
        double left = i;
        double right = i + 1;
        double fleft = a * pow(left, 3) + b * pow(left, 2) + c * left + d;
        double fright = a * pow(right, 3) + b * pow(right, 2) + c * right + d;
        if (fabs(fleft) < 1e-6) {
            if (rootcount < 3) {
                roots[rootcount++] = left;
            }
            continue;
        }
        if (fleft * fright < 0) {
            double mid, fmid;
            while (fabs(right - left) > 1e-7) {
                mid = (left + right) / 2;
                fmid = a * pow(mid, 3) + b * pow(mid, 2) + c * mid + d;
                if (fabs(fmid) < 1e-6) {
                    break;
                }
                if (fleft * fmid < 0) {
                    right = mid;
                }
                else {
                    left = mid;
                }
            }
            if (rootcount < 3) {
                roots[rootcount++] = (left + right) / 2;
            }
        }
        if (rootcount == 3) {
            break;
        }
    }
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2 - i; ++j) {
            if (roots[j] > roots[j + 1]) {
                double temp = roots[j];
                roots[j] = roots[j + 1];
                roots[j + 1] = temp;
            }
        }
    }
    cout << fixed << setprecision(5);
    cout << roots[0] << " " << roots[1] << " " << roots[2] << endl;

    return 0;
}

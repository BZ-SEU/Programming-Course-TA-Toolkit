#include <iostream>
#include <cmath>
#include <iomanip>
#include <vector>
#include <algorithm>

using namespace std;

// 一元三次方程：f(x) = ax? + bx? + cx + d
double f(double a, double b, double c, double d, double x) {
    return a * x * x * x + b * x * x + c * x + d; // 避免pow精度问题
}

// 二分法求根（确保区间内有根）
double bisection(double a, double b, double c, double d, double left, double right) {
    const double eps = 1e-8; // 精度控制
    double mid;
    while (right - left > eps) {
        mid = (left + right) / 2;
        double f_mid = f(a, b, c, d, mid);
        if (fabs(f_mid) < eps) return mid; // 中点为根
        if (f(a, b, c, d, left) * f_mid < 0) {
            right = mid; // 根在左半区间
        }
        else {
            left = mid;  // 根在右半区间
        }
    }
    return (left + right) / 2;
}

int main() {
    double a, b, c, d;
    cout << "请输入一元三次方程系数 a, b, c, d (ax?+bx?+cx+d=0)：";
    cin >> a >> b >> c >> d;

    // 处理a=0的情况（降为二次方程，此处简化处理，只考虑a≠0）
    if (fabs(a) < 1e-8) {
        cerr << "错误：a不能为0（请输入三次方程）" << endl;
        return 1;
    }

    vector<double> roots;
    const double step = 0.5; // 更小的步长，避免漏根
    const double range = 20.0; // 扩大扫描范围

    // 扫描区间[-range, range]，寻找根的大致位置
    for (double x = -range; x <= range; x += step) {
        double x2 = x + step;
        double fx = f(a, b, c, d, x);
        double fx2 = f(a, b, c, d, x2);

        // 情况1：区间端点有根
        if (fabs(fx) < 1e-8) {
            roots.push_back(x);
            continue;
        }
        // 情况2：区间内有根（符号相反）
        if (fx * fx2 < 0) {
            double root = bisection(a, b, c, d, x, x2);
            roots.push_back(root);
        }
    }

    // 去重（避免同一根被多次检测）
    sort(roots.begin(), roots.end());
    auto last = unique(roots.begin(), roots.end(), [](double a, double b) {
        return fabs(a - b) < 1e-6;
        });
    roots.erase(last, roots.end());

    // 输出结果
    if (roots.size() != 3) {
        cout << "提示：在[-" << range << "," << range << "]内找到" << roots.size() << "个实根" << endl;
    }
    cout << fixed << setprecision(6);
    for (double r : roots) {
        cout << r << " ";
    }
    cout << endl;

    return 0;
}
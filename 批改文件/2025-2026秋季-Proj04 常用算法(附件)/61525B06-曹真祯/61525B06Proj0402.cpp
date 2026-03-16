#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

int main() {
    double a, b, c, d;
    cin >> a >> b >> c >> d;

    double roots[3];
    int root_count = 0;
    const double precision = 1e-6;

    // 以步长1遍历区间[-10, 10]
    for (int i = -10; i < 10 && root_count < 3; i++) {
        double x1 = i, x2 = i + 1;

        // 计算x1和x2处的函数值
        double y1 = a * x1 * x1 * x1 + b * x1 * x1 + c * x1 + d;
        double y2 = a * x2 * x2 * x2 + b * x2 * x2 + c * x2 + d;

        // 检查区间端点x1是否为根
        if (fabs(y1) < precision) {
            // 检查是否已存在该根
            bool exists = false;
            for (int j = 0; j < root_count; j++) {      //？ 无需查找，
                if (fabs(roots[j] - x1) < precision) {
                    exists = true;
                    break;
                }
            }
            if (!exists) {
                roots[root_count++] = x1;
            }
            continue;
        }

        // 检查区间内是否有根（函数值异号）
        if (y1 * y2 < 0) {
            // 开始二分法
            double left = x1, right = x2;
            double f_left = y1;  // 左端点函数值

            // 二分法迭代
            while (right - left > precision) {
                double mid = (left + right) / 2;
                // 计算中点函数值
                double f_mid = a * mid * mid * mid + b * mid * mid + c * mid + d;

                // 如果中点值已经满足精度要求，直接返回
                if (fabs(f_mid) < precision) {
                    left = mid;
                    right = mid;
                    break;
                }

                // 根据符号确定新的区间
                if (f_left * f_mid < 0) {
                    right = mid;
                }
                else {
                    left = mid;
                    f_left = f_mid;  // 更新左端点函数值
                }
            }

            double root = (left + right) / 2;
            roots[root_count++] = root;
        }
    }

    // 检查右端点x=10是否为根
    if (root_count < 3) {
        double y10 = a * 10 * 10 * 10 + b * 10 * 10 + c * 10 + d;
        if (fabs(y10) < precision) {
            bool exists = false;
            for (int j = 0; j < root_count; j++) {
                if (fabs(roots[j] - 10) < precision) {
                    exists = true;
                    break;
                }
            }
            if (!exists) {
                roots[root_count++] = 10;
            }
        }
    }

    // 对根进行排序
    for (int i = 0; i < root_count - 1; i++) {      //? 本题搜索过程保证了根的有效性，无需排序
        for (int j = 0; j < root_count - 1 - i; j++) {
            if (roots[j] > roots[j + 1]) {
                double temp = roots[j];
                roots[j] = roots[j + 1];
                roots[j + 1] = temp;
            }
        }
    }

    // 输出结果
    cout << setprecision(6);
    for (int i = 0; i < root_count; i++) {
        if (i > 0) cout << " ";
        cout << roots[i];
    }
    cout << endl;

    return 0;
}
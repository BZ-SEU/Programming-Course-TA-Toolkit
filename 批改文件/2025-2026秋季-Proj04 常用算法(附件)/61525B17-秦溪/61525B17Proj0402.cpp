#include <iostream>
#include <cmath>
#include <vector>
#include <algorithm>

using namespace std;

// 计算三次方程的值：f(x) = ax³ + bx² + cx + d
double f(double a, double b, double c, double d, double x) {
    return a * pow(x, 3) + b * pow(x, 2) + c * x + d;
}

// 二分法求解单个根，区间为[left, right]，精度1e-6
double binarySearch(double a, double b, double c, double d, double left, double right) {
    // a) 处理端点为根的情况
    double f_left = f(a, b, c, d, left);
    if (fabs(f_left) < 1e-6) return left;
    double f_right = f(a, b, c, d, right);
    if (fabs(f_right) < 1e-6) return right;

    // 二分迭代（确保精度）
    for (int iter = 0; iter < 100; ++iter) { // 固定迭代次数，避免死循环
        double mid = (left + right) / 2;
        double f_mid = f(a, b, c, d, mid);
        if (fabs(f_mid) < 1e-6) return mid;
        if (f_left * f_mid < 0) {
            right = mid;
            f_right = f_mid;
        }
        else {
            left = mid;
            f_left = f_mid;
        }
    }
    return (left + right) / 2;
}

int main() {
    double a, b, c, d;
    cout << "请输入方程系数a, b, c, d（例如：1 -6 11 -6）：";
    cin >> a >> b >> c >> d;

    vector<double> roots;
    // 修正：步长1遍历[-10, 10]的所有整数点，包含右边界10
    for (int x = -10; x <= 10; ++x) {
        double left = x;
        double right = x + 1;
        // 避免越界（右边界不超过10）
        if (right > 10) right = 10;

        double f_left = f(a, b, c, d, left);
        double f_right = f(a, b, c, d, right);

        // 情况1：端点是根
        if (fabs(f_left) < 1e-6) {
            roots.push_back(left);
        }
        // 情况2：区间内有根（函数值异号）
        else if (f_left * f_right < 0) {
            double root = binarySearch(a, b, c, d, left, right);
            roots.push_back(root);
        }
    }

    // 去重（避免端点根重复）
    sort(roots.begin(), roots.end());       //! 自左搜索，获得的根无需排序
    auto last = unique(roots.begin(), roots.end(),
        [](double a, double b) { return fabs(a - b) < 1e-6; });
    roots.erase(last, roots.end());

    // 输出结果（确保3个根）
    if (roots.size() == 3) {
        cout << "方程的三个实根（由小到大）：";
        for (double r : roots) {
            printf("%.6f ", r); // 保留6位小数，避免输出过长            //! 不要采用c的输出语句printf
        }
    }
    else {
        cout << "未找到3个实根，请检查系数是否符合“三个不同实根且根差≥1”的条件";
    }
    cout << endl;

    return 0;
}

/*
3) 注释说明：
a) 正确性-端点情况处理：
   在遍历区间时，先判断当前整数点（如x=-10、-9...10）的函数值，若为根则直接记录；
   二分法内部也会先判断区间端点是否为根，双重保障避免遗漏端点处的根。

b) 效率优化方法：
   原方法“步长1遍历”的优化方向：
   1. 先通过导数f’(x)=3ax²+2bx+c找到函数的极值点，缩小根的搜索范围（三次函数最多2个极值点，根分布在极值点两侧）；
   2. 对疑似有根的区间，先用大步长快速定位，再用小步长精确查找；
   3. 结合牛顿迭代法：在二分法得到初步近似值后，用牛顿迭代法加速收敛（需保证迭代初始值在根的邻域内）。
*/
#include <iostream>
#include <cmath>
using namespace std;

double f(double x)
{
    return 1.0 / x;
}
int integral_trapez(double a, double b, double eps, double &r)
{
    int fl = 1;
    if (b < a)
        swap(a, b), fl = -1;
    int n = 1;
    double h = b - a;
    double s = (f(a) + f(b)) * h * 0.5;
    double p = s + 2;
    while (fabs(s - p) > eps)
    {
        p = s;
        double q = 0;
        double dh = h / n;
        for (int i = 1; i < n; i += 2)
            q += f(a + i * dh);
        s = 0.5 * s + q * dh;
        n *= 2;
        if (n > 10000000)
            break;
    }
    r = fl * s;
    return n;
}

int main()
{
    double a = 1;
    double b[7] = {3, 0, 10.65, 0.25, 10000, 1, -1};
    for (int i = 0; i < 7; i++)
    {
        double x = b[i], r;
        int k = integral_trapez(a, x, 1e-3, r);
        if (x <= 0 || a <= 0)
        {
            cout << "[" << a << ", " << x << "] 积分值: 无解\n";
            continue;
        }
        cout << "[" << a << ", " << x << "] 积分值: " << r << "  分割数: " << k << "\n";
    }
}
// 要改变参数值
// 学了一种叫simpson分割法，哪里变化快就算哪里，恩恩，还有拟合二次曲线算出更精确的面积，（如果梯形和拟合曲线算出来的面积误差除以15超过eps就继续分割）
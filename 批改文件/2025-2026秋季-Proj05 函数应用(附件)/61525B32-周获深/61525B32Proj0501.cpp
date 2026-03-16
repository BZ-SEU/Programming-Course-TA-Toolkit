#include <iostream>
#include <cmath>
#define eps 1e-6
void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2);
int main()
{
    using namespace std;
    double a11, a12, a21, a22, b1, b2;
    cout << "请输入前三个数" << endl; // 为什么不一次性输入六个数呢？
    cin >> a11 >> a12 >> b1;
    cout << "请输入后三个数" << endl;
    cin >> a21 >> a22 >> b2;
    Jacobi(a11, a12, b1, a21, a22, b2);
    return 0;
}
void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2)
{
    double x1 = 0, x2 = 0, last_x1 = -1, last_x2 = -1;
    int cnt = 0, fl = 1;
    while (fabs(x1 - last_x1) >= eps || fabs(x2 - last_x2) >= eps)
    {
        cnt++;
        if (cnt > 1000000)
        {
            fl = 0;
            break;
        }
        last_x1 = x1;
        last_x2 = x2;
        x1 = 1.0 / a11 * (b1 - a11 * last_x1 - a12 * last_x2 + a11 * last_x1);
        x2 = 1.0 / a22 * (b2 - a21 * last_x1 - a22 * last_x2 + a22 * last_x2);
    }
    if (fl)
        std::cout << "x1:" << x1 << "  x2:" << x2 << std::endl;
    else
        std::cout << "有限算力内找不到精确的x，参考值为" << "x1:" << x1 << "  x2:" << x2 << std::endl;
}
//(a 可以写double类型函数返回x值
//(b 可以解决异常情况
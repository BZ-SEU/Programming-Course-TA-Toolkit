#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;
double rnd(double a, double b) {
    //wok随机数都是整数，所以上下都乘个1.0才能得到小数，不然就是0or1
    return a + (b - a) * (rand()*1.0 / RAND_MAX*1.0);
}
double f(double x) {
    //这个是真不会
    return atan(x) + exp(x);
}
double Solve(double eps) {
    double up = 0, down = -1;
    double root = rnd(down, up);
    while (fabs(f(root)) > eps) {
        root = rnd(down, up);
    }
    return root;
}

int main() {
    srand((unsigned int)(time(0)));
    double x = Solve(1e-4); // 调用解方程函数
    cout << "The solution to the equation is: " << x << endl;
    return 0;
}
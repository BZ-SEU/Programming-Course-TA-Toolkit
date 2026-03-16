#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
using namespace std;
double a, b, c, d;
double f(double x) {
    return ((a * x + b) * x + c) * x + d;   // 一元三次方程
}
const double EPS= 1e-6;
double g(double l, double r) {        // f(l)*f(r)<=0
    double fl = f(l), f2 = f(r);
    while (r - l > l) {
        double m = (l + r) / 2, fm = f(m);
        if (fl * fm <= 0) { 
            r = m; 
            f2 = fm;
        }
        else {
            l = m;
            fl = fm; 
        }
    }
    return (l + r) / 2;
}
int main() {
    cin >> a >> b >> c >> d;
    vector<double> roots;//动态数组提高效率 // 并非
    for (int i = -10; i < 10; ++i) {
        double l = i, r = i + 1;//步长为一
        double fl = f(l), fr = f(r);
        if (fabs(fl) < EPS) {              
            roots.push_back(l);
            continue;
        } // 根恰在端点
        if (fl * fr < 0)                    
            roots.push_back(g(l, r));// 区间内有根
    }
    sort(roots.begin(), roots.end());//从小到大排序
    for (size_t i = 0; i < roots.size(); ++i)
        cout << (i ? " " : "") << roots[i];
    cout << endl;
    return 0;
}

// 注释中解答呢？
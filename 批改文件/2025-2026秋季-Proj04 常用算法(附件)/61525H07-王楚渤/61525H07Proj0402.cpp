#include <iostream>
#include <fstream>
#include <cmath>
using namespace std;
int a, b, c, d;
const double epsilon = 1e-6;
double f(double x) {
    return a * pow(x, 3) + b * pow(x, 2) + c * x + d;
}
double bisection(double l, double r) {
    if (fabs(f(l)) <= epsilon) return l;
    if (fabs(f(r)) <= epsilon) return r;
    if (f(l) * f(r) > 0) return -11;
    double m;
    while (fabs(f((l+r)/2)) > epsilon) {
        m = (l + r) / 2;
        if (fabs(f(m)) <= epsilon) return m;
        if (f(l) * f(m) < 0) {
            r = m;
        }
        else {
            l = m;
        }
    }
    return (l + r) / 2;
}
int main() {
    ifstream ifile("my_in_file.txt");
    ofstream ofile("my_out_file.txt");
    if (!ifile) {
        cout << "文件打开失败" << endl;
        return 1;
    }
    ifile >> a >> b >> c >> d;
    double previous_root = -11;
    int k = 0;
    for (int i = -10; i <= 9; ++i) {
        double root = bisection(i, i + 1);
        if (k >= 3) break;//我采用了剪枝的方式提高了效率，当已经有足够根时便跳出循环 非常好
        if (root != -11&&root!=previous_root) {
            k++;
            ofile << root << " ";
            ofile.flush();
        }
        previous_root = root;//防止根位于区间端点而重复输出根,可是似乎会滤掉重根
        
    }
    ifile.close();
    ofile.close();
    return 0;
}

#include <iostream>
using namespace std;
double calculate(double h, double r, int i, double& high) {
    double prev_total = calculate(h, r, i - 1, high);// 递归计算前i-1次的总路程和反弹高度
    double current_total = prev_total + 2 * high;// 递归计算前i-1次的总路程和反弹高度
    high *= r;
    return current_total;
}

int main() {
    double h, r, high;
    int t;
    cout << "请输入小球初始高度、反弹率、反弹次数：" << endl;
    cin >> h >> r >> t;

    double total = calculate(h, r, t, high);

    cout << "总路程：" << total << endl;
    cout << "第" << t << "次反弹高度：" << high << endl;

    return 0;
}

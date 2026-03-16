#include <iostream>
using namespace std;
double calculate(double h, double r, int t, double& high) {
    double total = h;  // 初始下落高度
    high = h * r;      // 第1次反弹高度
    for (int i = 1; i <= t; i++) {
        total += 2 * high;
        high *= r;          // 更新下一次的反弹高度
    }
    return total;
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
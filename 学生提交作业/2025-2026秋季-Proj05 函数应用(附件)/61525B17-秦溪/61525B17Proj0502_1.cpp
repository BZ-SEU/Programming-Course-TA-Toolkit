#include <iostream>
#include <iomanip>
using namespace std;

double high(double h, double r, int i) {
    double current_h = h * r;
    for (int k = 2; k <= i; k++) {
        current_h *= r;
    }
    return current_h;
}

int main() {
    double init_h, rate;
    int times;
    cout << "请输入初始高度、反弹率、反弹次数：" << endl;
    cin >> init_h >> rate >> times;

    cout << setw(6) << "次数" << setw(10) << "总路程" << setw(10) << "反弹高度" << endl;
    double total_distance = init_h;
    for (int i = 1; i <= times; i++) {
        double bounce_h = high(init_h, rate, i);
        if (i < times) {
            total_distance += bounce_h * 2;
        }
        cout << setw(6) << i << setw(10) << total_distance << setw(10) << bounce_h << endl;
    }
    return 0;
}
//第i次反弹高度是第i-1次反弹高度*反弹率
//逻辑直观，运用上一步计算结果进行下一步计算，减少算力消耗需求，更好
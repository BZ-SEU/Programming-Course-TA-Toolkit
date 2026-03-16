#include <iostream>
#include <iomanip>
using namespace std;

double high(double h, double r, int i) {
    if (i == 1) {
        return h * r;
    }
    return high(h, r, i - 1) * r;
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

//第i次反弹高度=第i-1次反弹高度*反弹率，重复此操作直到得到与第一次反弹高度有关的表示第i次反弹高度的式子
//反直觉，每次都要从头算
#include <iostream>
#include <iomanip>
using namespace std;
// 1. 递归方式计算第i次反弹高度
double high_r(double h, double r, int i) {
    // 递归终止条件：第1次反弹高度是h*r
    if (i == 1) {
        return h * r;
    }
    // 递归关系：第i次反弹高度 = 第i-1次反弹高度 * r
    return high_r(h, r, i - 1) * r;
}

// 2. 递推方式计算第i次反弹高度
double high_i(double h, double r, int i) {
    double height = h;
    // 循环i次，每次乘以反弹率r（第1次反弹是h*r）
    for (int k = 1; k <= i; k++) {
        height *= r;
    }
    return height;
}

int main() {
    double initial_h, rate;
    int times;
    cout << "请输入初始高度、反弹率、反弹次数：";
    cin >> initial_h >> rate >> times;

    cout << endl << setw(4) << "次数" << setw(10) << "总路程" << setw(10) << "反弹高度" << endl;
    double total_distance = 0;
    double current_h = initial_h;

    for (int i = 1; i <= times; i++) {
        // 第1次落地：路程是初始高度
        if (i == 1) {
            total_distance = current_h;
        }
        else {
            // 第i次落地：路程是 上一次反弹高度*2（弹起+落下）
            total_distance += 2 * current_h;
        }
        // 计算本次反弹高度（递推/递归均可，这里用递推）
        current_h = high_i(initial_h, rate, i);
        cout << setw(4) << i << setw(10) << total_distance << setw(10) << current_h << endl;
    }

    /*
     a) 算法设计思路：
     - 递推算法：从第1次反弹开始，每次利用前一次的反弹高度乘以反弹率，逐步计算到第i次。
       （如high_i中，循环i次，每次更新高度）
     - 递归算法：将“第i次反弹高度”分解为“第i-1次反弹高度 * 反弹率”，直到i=1时返回初始高度*反弹率。
       （如high_r中，实现）

     b) 算法优劣对比：
     递推算法更好。
     */

    return 0;
}
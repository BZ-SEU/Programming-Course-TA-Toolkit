//递推
#include <iostream>
#include <iomanip>
using namespace std;

double high(double h, double r, int i) // 递推法求第i次反弹高度
{
    double current_h = h;
    for (int count = 1; count <= i; count++) {
        current_h *= r;
    }
    return current_h;
}

int main() {
    double h, r;
    int n;
    cout << "请输入小球初始高度、反弹率、反弹的次数：";
    cin >> h >> r >> n;

    cout << "次数\t总路程\t反弹高度" << endl;

    double total_dis = 0;
    double current_h = h;

    for (int i = 1; i <= n; i++) {
        if (i == 1) {
            total_dis = h;  //第一次只下落
        }
        else {
            total_dis += 2 * current_h;  
        }

        current_h = high(h, r, i);  // 计算第i次反弹高度

        cout << i << "\t" << setw(7) << total_dis << "\t" << current_h << endl;
    }
    return 0;
}
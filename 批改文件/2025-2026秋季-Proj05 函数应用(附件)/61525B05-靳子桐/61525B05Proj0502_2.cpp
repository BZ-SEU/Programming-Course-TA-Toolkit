//递归
#include <iostream>
#include <iomanip>
using namespace std;

double high(double h, double r, int i) {  // 递归法求第i次反弹高度
    if (i == 0) {
        return h;  // 第0次就是初始高度
    }
    else {
        return r * high(h, r, i - 1);
    }
}

int main() {
    double h, r;
    int n;
    cout << "请输入小球初始高度、反弹率、反弹的次数：";
    cin >> h >> r >> n;

    cout << "次数\t总路程\t反弹高度" << endl;

    double total_dis = 0;

    for (int i = 1; i <= n; i++) {
        if (i == 1) {
            total_dis = h;
        }
        else {
            total_dis += 2 * high(h, r, i - 1);
        }

        double current_height = high(h, r, i);

        cout << i << "\t" << setw(7) << total_dis << "\t" << current_height << endl;
    }

    return 0;
}

//我认为递推法更好，两者都没有很复杂的程序，但是递推法更加直观，而且函数调用较少
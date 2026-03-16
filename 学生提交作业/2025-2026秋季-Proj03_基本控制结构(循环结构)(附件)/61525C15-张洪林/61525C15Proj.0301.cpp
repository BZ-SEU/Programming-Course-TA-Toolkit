#include <iostream>
#include <iomanip>
using namespace std;
int main() {
    int fz1 = 2, fm1 = 1; // 第1项的分子和分母
    int fz2 = 3, fm2 = 2; // 第2项的分子和分母
    double sum = fz1 * 1.0 / fm1 + fz2 * 1.0 / fm2;
    // 输出前两项
    cout<<fixed<< setprecision(5) << fz1 * 1.0 / fm1 << "  " << sum<<"  ";
    int count = 2;

    int fz, fm;
    for (int i = 3; i <= 18; i++) {
        // 计算当前项的分子和分母（分子是前一项分子分母之和，分母是前一项的分子）
        fz = fz2 + fm2;
        fm = fz2;
        double val = fz * 1.0 / fm;
        sum += val;
        cout<< setprecision(5) << sum<<"  ";
        count++;
        // 每6个换行
        if (count % 6 == 0) {
            cout << endl;
        }
        // 更新前两项，为下一次循环做准备
        fz1 = fz2;
        fm1 = fm2;
        fz2 = fz;
        fm2 = fm;
    }
    cout << "前18项之和为：" << sum << endl;
    return 0;
}
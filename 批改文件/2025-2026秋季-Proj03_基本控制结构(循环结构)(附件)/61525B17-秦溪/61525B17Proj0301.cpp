#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    int num1 = 2, den1 = 1;  // 第一项：2/1
    int num2 = 3, den2 = 2;  // 第二项：3/2
    int count = 2;           // 已输出2项

    // 输出前两项
    cout << fixed << setprecision(5) << (double)num1 / den1 << "  "
        << (double)num2 / den2 << "  ";

    for (int i = 3; i <= 18; i++) {
        int currentNum = num2 + den2;
        int currentDen = num2;
        double currentVal = (double)currentNum / currentDen;

        // 每行第6个元素换行
        if (count % 6 == 5) {
            cout << fixed << setprecision(5) << currentVal << endl;
        }
        else {
            cout << fixed << setprecision(5) << currentVal << "  ";
        }
        count++;

        // 更新变量
        num1 = num2;
        den1 = den2;
        num2 = currentNum;
        den2 = currentDen;
    }

    return 0;
}

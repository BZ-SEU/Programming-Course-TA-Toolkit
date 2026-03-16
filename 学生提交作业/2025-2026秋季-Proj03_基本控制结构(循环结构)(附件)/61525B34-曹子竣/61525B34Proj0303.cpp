#include <iostream>
using namespace std;

int main() {
    int num;
    int count = 0;
    // 初始化
    int min = 0;
    int min2 = 0;
    cout << "输入小数有好康的，但是你先别康" << endl;//发出提醒。
    while (1) {
        cout << "Enter an integer<=0, use 1 to stop:";
        cin >> num;
        cout << endl;

        if (num == 1) {
            break; // 输入1时终止输入
        }
        else if (num <= 0) {
            count++; // 统计非正整数的个数
            // 更新最小数和第二小数
            if (num <=min) {
              min2 = min;
            min = num;
            }
            else if (num < min2 && num !=min) {
                min2 = num;
            }
        }
        // 正数（非1）不做处理，继续循环
    }

    // 输出统计结果
    if (count == 0) {
        cout << "No non-positive numbers were entered." << endl;
    }
    else {
        cout << count << " non-positive number(s) were entered." << endl;
        cout << "The smallest number is " << min << endl;
        if (count >= 2) {
            cout << "The second smallest number is " << min2 << endl;
        }
        else {
            cout << "No second smallest number." << endl;
        }
    }

    return 0;
}
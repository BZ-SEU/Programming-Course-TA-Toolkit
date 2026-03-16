#include <iostream>
using namespace std;
int main() {
    int num;
    int count = 0;
    int min1 = 1000000, min2 = 1000000;  
    while (1) {
        cout << "请输入一个≤0的整数，输入1结束：";
        cin >> num;

        if (num == 1) {
            break;  
        }
        if (num <= 0) {
            count++;
            if (num < min1) {
                min2 = min1;
                min1 = num;
            }
            else if (num < min2 && num != min1) {
                min2 = num;
            }
        }
    }
    if (count == 0) {
        cout << "未输入任何非正整数。" << endl;
    }
    else {
        cout << "共输入了" << count << "个非正整数。" << endl;
        cout << "最小的数是：" << min1 << endl;
        if (count >= 2) {           //?  多个相同的数据呢？
            cout << "第二小的数是：" << min2 << endl;
        }
    }

    return 0;
}

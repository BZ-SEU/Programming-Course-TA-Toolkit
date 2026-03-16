#include <iostream>
using namespace std;

int main() {
    int count = 0;
    int min1 = 0, min2 = 0;
    int num;

    while (true) {
        cout << "Enter an integer <= 0, use 1 to stop: ";
        cin >> num;

        if (num == 1) {
            break;  // 输入1，立即终止循环
        }
        if (num <= 0) {
            count++;
            if (count == 1) {
                min1 = num;
                min2 = num;
            }
            else {
                if (num < min1) {
                    min2 = min1;
                    min1 = num;
                }
                else if (num < min2 && num != min1) {
                    min2 = num;
                }
            }
        }
    }

    if (count == 0) {
        cout << "No non-positive numbers were entered." << endl;
    }
    else {
        cout << count << " non-positive numbers were entered." << endl;
        cout << "The smallest number is " << min1 << endl;
        if (count >= 2) {
            cout << "The second smallest number is " << min2 << endl;   //? 若所有的非正数等相同呢？
        }
    }

    return 0;
}
/*
// count：统计非正整数的个数，初始为0
// min1：存储最小的数，初始设为一个较大值（如INT_MAX）
// min2：存储第二小的数，初始设为一个较大值（如INT_MAX）
num//：临时存储每次输入的整数

开始
初始化 count = 0
初始化 min1 = 最大整数
初始化 min2 = 最大整数
循环：
输入整数 num
如果 num == 1：
跳出循环
否则：
count = count + 1
如果 num < min1：
    min2 = min1
    min1 = num
    否则 如果 num < min2 且 num != min1：
    min2 = num
    输出统计结果：
    如果 count == 0：
    输出 "No non-positive numbers were entered."
    否则：
    输出 count + " non-positive numbers were entered."
    输出 "The smallest number is " + min1
    如果 count >= 2：
    输出 "The second smallest number is " + min2
    结束*/
        
#include <iostream>
using namespace std;

// 拆分数字
void split(int num, int freq[]) {
    for (int i = 0; i < 10; ++i) {
        freq[i] = 0;
    }
    // 逐位拆分数字
    while (num > 0) {
        int digit = num % 10;
        freq[digit]++;
        num /= 10;
    }
}

int main() {
    int num;
    // 输入验证
    while (true) {
        cout << "请输入一个大于0的整数，位数不限：" << endl;
        cin >> num;
        if (num > 0) {
            break;
        }
        cout << "请输入正数，而非0或负数：" << endl;
    }

    int freq[10];
    split(num, freq); // 统计频次

    // 输出频次统计
    cout << "频次统计结果：" << endl;
    for (int i = 0; i < 10; ++i) {
        if (freq[i] > 0) {
            cout << i << "\t" << freq[i] << endl;
        }
    }
    // 收集出现过的数字
    int digits[10]; // 最多10个不同数字（0-9）
    int digitCount = 0;
    for (int i = 0; i < 10; ++i) {
        if (freq[i] > 0) {
            digits[digitCount++] = i;
        }
    }

    // 手动实现降序排序
    // 冒泡排序）
    for (int i = 0; i < digitCount - 1; ++i) {
        for (int j = 0; j < digitCount - 1 - i; ++j) {
            if (digits[j] < digits[j + 1]) {
                // 手动交换
                int temp = digits[j];
                digits[j] = digits[j + 1];
                digits[j + 1] = temp;
            }
        }
    }
     // 输出最大数
    cout << "组合后的最大数为：";
    for (int i = 0; i < digitCount; ++i) {
        cout << digits[i];
    }
    cout << endl;

    return 0;
}

// 在代码中以注释的方式说明呢？
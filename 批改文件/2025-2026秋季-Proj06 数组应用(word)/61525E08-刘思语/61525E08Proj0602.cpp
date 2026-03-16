#include <iostream>
using namespace std;
int split(int num, int freq[]) {
    for (int i = 0; i < 10; ++i) freq[i] = 0;
    while (num > 0) {
        int d = num % 10;
        freq[d]++;//出现过的数和其在数组中的位置对应，保证生成最大且没有重复数字的数
        num /= 10;
    }
    for (int i = 0; i < 10; ++i)
        if (freq[i]!=0) {
            cout << i << '\t' << freq[i] << '\n';
        }
    int maxNum = 0;
    for (int i = 9; i >= 0; --i) {
        if (freq[i]!=0) {          // 只要出现过就取一次
            maxNum = maxNum * 10 + i;
        }
    }
    return maxNum;
}

int main() {
    int num;
    cout << "请输入一个大于 0 的整数，位数不限：\n";
    cin >> num;
    while (num <= 0) {
        cout << "请输入正数，而非0或负数：\n";
        cin >> num;
    }
    int freq[10];
    cout << "频度统计结果：\n";
    int maxNum = split(num, freq);
    cout << "组合后生成最大数：" << maxNum << '\n';
    return 0;
}
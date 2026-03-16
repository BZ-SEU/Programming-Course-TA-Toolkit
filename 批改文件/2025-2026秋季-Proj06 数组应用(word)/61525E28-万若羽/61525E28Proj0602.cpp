#include <iostream>
#include <cmath>
using namespace std;
void split(int num, int freq[]) {
    for (int i = 0; i < 10; i++) {
        freq[i] = 0;
    }
    while (num > 0) {
        int digit = num % 10; 
        freq[digit]++;   
        num = num / 10;  
    }
}
int getValidNum() {
    int num;
    while (true) {
        cout << "请输入一个大于0的整数，位数不限：";
        cin >> num;
        if (num > 0) {
            break; 
        }
        else {
            cout << "请输入正数，而非0或负数：" << endl;
        }
    }
    return num;
}
int main() {
    int num = getValidNum();
    int freq[10]; 
    split(num, freq);
    cout << "频率统计结果：" << endl;
    for (int i = 0; i < 10; i++) {
        if (freq[i] > 0) { 
            cout << i << "\t" << freq[i] << endl;
        }
    }
    //设计思路：
    // 1. 要生成最大数，需从9到0逆序遍历数字（高位放大数）；
    // 2. 每个数字只要出现过（频率≥1），仅取一次（去重），依次拼接；
    // 3. 通过数位乘10累加的方式，将数字组合成整数。

    int maxNum = 0;
    for (int i = 9; i >= 0; i--) {
        if (freq[i] > 0) {
            maxNum = maxNum * 10 + i;
        }
    }
    cout << "组合后的最大数为：" << maxNum << endl;
    return 0;
}
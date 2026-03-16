#include<iostream>
#include<iomanip>
using namespace std;

void split(int num, int freq[]) {
    for (int i = 0; i < 10; i++) {
        freq[i] = 0;
    }
    while (num > 0) {
        int j = num % 10;
        freq[j]++;
        num /= 10;
    }
}

int combine(int freq[]) {
    int maxnum = 0;
    for (int j = 9; j >= 0; j--) {              /*设计思路：1.从大到小组合数字，循环从9至0；2.每个数字最多出现一次；
                                                3.某数字出现频度为0则不参与组合最大数；4.依次添加到组合数的最末位 */
        if (freq[j] > 0) {
            maxnum = maxnum * 10 + j;
        }
    }
    return maxnum;
}

int main() {
    int num = 0;
    int freq[10];

    cout << "请输入一个大于0的整数，位数不限：" << endl;

    while (true) {
        cin >> num;
        if (num <= 0) {
            cout << "请输入正数，而非0或负数：" << endl;
            continue;
        }
        break;
    }

    cout << "频度统计结果：" << endl;
    split(num, freq);
    for (int i = 0; i < 10; i++) {
        if (freq[i] > 0) {
            cout << left << setw(4) << i << setw(4) << freq[i] << endl;
        }
    }
    cout << "组合后的最大数为：" << combine(freq) << endl;
}
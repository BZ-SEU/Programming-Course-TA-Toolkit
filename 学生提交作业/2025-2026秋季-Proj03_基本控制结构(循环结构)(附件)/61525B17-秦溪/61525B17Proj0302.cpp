#include <iostream>
#include <cctype>
using namespace std;

int main() {
    cout << "输入一个字母" << endl;
    char ch;
    cin >> ch;
    //实现大小写字母转换：使用toupper函数将输入字母统一转为大写
    ch = toupper(ch);
    int n = ch - 'A' + 1;  //计算中间行字母对应的层数

    //上半部分：字母从A递增到目标字母
    for (int i = 0; i < n; i++) {
        //输出空格，实现左对齐的金字塔结构
        for (int j = 0; j < n - i - 1; j++) {
            cout << " ";
        }
        //输出当前字母，数量为i+1个
        char currentCh = 'A' + i;
        for (int k = 0; k < i + 1; k++) {
            cout << currentCh << " ";
        }
        cout << endl;
    }

    //下半部分：字母从目标字母的前一个递减到A
    for (int i = n - 2; i >= 0; i--) {
        // 输出空格，与上半部分对称
        for (int j = 0; j < n - i - 1; j++) {
            cout << " ";
        }
        // 输出当前字母，数量为i+1个
        char currentCh = 'A' + i;
        for (int k = 0; k < i + 1; k++) {
            cout << currentCh << " ";
        }
        cout << endl;
    }

    return 0;
}
// 通过C标准库函数toupper，将输入的字母（如d）转换为大写（如D），实现大小写兼容。
// 上半部分循环中，字母由'A'开始，每次循环i递增，字母也随之递增（'A' + i）；下半部分循环中，i从n-2递减到0，字母也随之从目标字母的前一个递减到'A'，通过控制循环的行数和每行的空格、字母数量，实现对称的金字塔图形结构。

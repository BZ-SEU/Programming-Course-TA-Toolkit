#include <iostream>
#include <cctype>
using namespace std;

int main() {
    char Char;
    cout << "请输入一个字母（大、小写均可）：";
    cin >> Char;

    // 1）实现大小写字母的转换：使用<cctype>头文件中的toupper函数，将输入的字母统一转换为大写
    char upperChar = toupper(Char);
    // 计算图形的层数，比如输入 'D'，则层数为 'D' - 'A' + 1 = 4 层（加上对称的下半部分，总共 2*4 - 1 = 7 行）
    int n = upperChar - 'A' + 1;

    // 打印上半部分（包括中间行），字母依次递增（A, B, C, D）
    for (int i = 0; i < n; i++) {
        // 2）实现各行间字母的依次增加：通过 'A' + i 来得到当前行要打印的字母，i 从 0 递增到 n - 1，字母从 A 递增到输入的大写字母
        char currentChar = 'A' + i;
        // 打印每行前面的空格，使图形居中
        for (int j = 0; j < n - i - 1; j++) {   //? 前导空格
            cout << " ";
        }
        // 打印当前行的字母，数量为 2*i + 1 个
        for (int j = 0; j < 2 * i + 1; j++) {
            cout << currentChar << " ";
        }
        cout << endl;
    }

    // 打印下半部分，字母依次递减（C, B, A）
    for (int i = n - 2; i >= 0; i--) {
        // 2）实现各行间字母的依次递减：通过 'A' + i 来得到当前行要打印的字母，i 从 n - 2 递减到 0，字母从输入大写字母的前一个递减到 A
        char currentChar = 'A' + i;
        // 打印每行前面的空格
        for (int j = 0; j < n - i - 1; j++) {   //? 前导空格
            cout << " ";
        }
        // 打印当前行的字母，数量为 2*i + 1 个
        for (int j = 0; j < 2 * i + 1; j++) {
            cout << currentChar << " ";
        }
        cout << endl;
    }

    return 0;
}
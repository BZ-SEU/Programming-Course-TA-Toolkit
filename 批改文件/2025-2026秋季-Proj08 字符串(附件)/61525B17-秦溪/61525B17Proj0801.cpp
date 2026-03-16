#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <fstream>
using namespace std;

// 交换两个C风格字符串
void swapStr(char* a, char* b) {
    char temp[21]; // 题目规定字符串长度≤20
    strcpy(temp, a);
    strcpy(a, b);
    strcpy(b, temp);
}

// 自定义字符串比较（长度优先，再字典序）
int compareStr(const char* a, const char* b) {
    int lenA = strlen(a);
    int lenB = strlen(b);
    if (lenA != lenB) {
        return lenA - lenB; // 长度小的在前
    }
    else {
        return strcmp(a, b); // 字典序比较
    }
}

// 对三个字符串排序
void sortThreeStr(char* str1, char* str2, char* str3) {
    // 冒泡排序思想，确保str1≤str2≤str3
    if (compareStr(str1, str2) > 0) swapStr(str1, str2);
    if (compareStr(str1, str3) > 0) swapStr(str1, str3);
    if (compareStr(str2, str3) > 0) swapStr(str2, str3);
}

int main() {
    ifstream fin("strdata.in");
    ofstream fout("StrSortRes_cstr.out");
    if (!fin || !fout) {
        cerr << "文件打开失败！" << endl;
        return 1;
    }

    char str1[21], str2[21], str3[21];
    while (fin >> str1 >> str2 >> str3) {
        // 保存原始字符串
        char ori1[21], ori2[21], ori3[21];
        strcpy(ori1, str1);
        strcpy(ori2, str2);
        strcpy(ori3, str3);

        // 排序
        sortThreeStr(str1, str2, str3);

        // 输出到屏幕
        cout << "原始字符串：" << ori1 << " " << ori2 << " " << ori3 << endl;
        cout << "排序后：" << str1 << " " << str2 << " " << str3 << endl << endl;

        // 写入文件
        fout << "原始字符串：" << ori1 << " " << ori2 << " " << ori3 << endl;
        fout << "排序后：" << str1 << " " << str2 << " " << str3 << endl << endl;
    }

    fin.close();
    fout.close();
    return 0;
}

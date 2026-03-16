#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

// 交换两个C风格字符串
void swapStr(char* a, char* b) {
    char temp[21]; // 每个字符串长度不超过20
    strcpy(temp, a);
    strcpy(a, b);
    strcpy(b, temp);
}

// 对三个C风格字符串按规则排序
void sort(char* str1, char* str2, char* str3) {
    char* arr[3] = { str1, str2, str3 };
    // 冒泡排序实现升序：先长度，再字典序
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2 - i; ++j) {
            int len1 = strlen(arr[j]);
            int len2 = strlen(arr[j + 1]);
            if (len1 > len2 || (len1 == len2 && strcmp(arr[j], arr[j + 1]) > 0)) {
                swapStr(arr[j], arr[j + 1]);
            }
        }
    }
}

int main() {
    ifstream inFile("strdata.in");
        ofstream outFile("StrSortRes_mix.out");

    if (!inFile.is_open() || !outFile.is_open()) {
        cerr << "文件打开失败！" << endl;
        return 1;
    }
    char str1[21], str2[21], str3[21];
    while (inFile >> str1 >> str2 >> str3) {
        // 保存原始字符串
        char orig1[21], orig2[21], orig3[21];
        strcpy(orig1, str1);
        strcpy(orig2, str2);
        strcpy(orig3, str3);
        sort(str1, str2, str3);
        // 控制台输出
        cout << "原始字符串：" << orig1 << " " << orig2 << " " << orig3 << endl;
        cout << "排序结果：" << str1 << " " << str2 << " " << str3 << endl << endl;
        // 文件输出（C++风格）
        outFile << "原始字符串：" << orig1 << " " << orig2 << " " << orig3 << endl;
        outFile << "排序结果：" << str1 << " " << str2 << " " << str3 << endl << endl;
    }
    // 关闭文件流
    inFile.close();
    outFile.close();
    
}
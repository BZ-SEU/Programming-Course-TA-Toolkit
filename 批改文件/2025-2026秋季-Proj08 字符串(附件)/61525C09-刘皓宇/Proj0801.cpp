#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

// 字符串比较函数，按照题目要求的规则
int compareStrings(const char* str1, const char* str2) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);

    if (len1 != len2) {
        return len1 - len2;  // 长度不同，返回长度差
    }

    return strcmp(str1, str2);  // 长度相同，按字典序比较
}

// 排序函数
void sortStrings(char str1[], char str2[], char str3[]) {
    // 使用简单的比较交换方法排序
    if (compareStrings(str1, str2) > 0) {
        char temp[21];
        strcpy(temp, str1);
        strcpy(str1, str2);
        strcpy(str2, temp);
    }

    if (compareStrings(str1, str3) > 0) {
        char temp[21];
        strcpy(temp, str1);
        strcpy(str1, str3);
        strcpy(str3, temp);
    }

    if (compareStrings(str2, str3) > 0) {
        char temp[21];
        strcpy(temp, str2);
        strcpy(str2, str3);
        strcpy(str3, temp);
    }
}

int main() {
    ifstream inFile("strdata.in");
    ofstream outFile("StrSortRes_cstr.out");

    if (!inFile || !outFile) {
        cout << "文件打开失败！" << endl;
        return 1;
    }

    char str1[21], str2[21], str3[21];
    char original1[21], original2[21], original3[21];

    while (inFile >> str1 >> str2 >> str3) {
        // 保存原始字符串
        strcpy(original1, str1);
        strcpy(original2, str2);
        strcpy(original3, str3);

        // 排序
        sortStrings(str1, str2, str3);

        // 输出到屏幕
        cout << "原始字符串: " << original1 << " " << original2 << " " << original3 << endl;
        cout << "排序结果: " << str1 << " " << str2 << " " << str3 << endl << endl;

        // 输出到文件
        outFile << "原始字符串: " << original1 << " " << original2 << " " << original3 << endl;
        outFile << "排序结果: " << str1 << " " << str2 << " " << str3 << endl << endl;
    }

    inFile.close();
    outFile.close();
    cout << "排序完成！结果已保存到 StrSortRes_cstr.out" << endl;

    return 0;
}
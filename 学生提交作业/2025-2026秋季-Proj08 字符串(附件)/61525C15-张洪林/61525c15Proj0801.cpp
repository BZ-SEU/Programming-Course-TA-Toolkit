#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;
// 比较两个字符串：先比长度，再比字典序
bool compare(const char* a, const char* b) {
    int lenA = strlen(a);
    int lenB = strlen(b);
    if (lenA != lenB) {
        return lenA < lenB;
    }
    else {
        return strcmp(a, b) < 0;
    }
}
// 对三个字符串排序（从小到大）
void sortThreeStrings(char* str1, char* str2, char* str3) {
    char temp[21];
    if (!compare(str1, str2)) {
        strcpy(temp, str1);
        strcpy(str1, str2);
        strcpy(str2, temp);
    }
    if (!compare(str1, str3)) {
        strcpy(temp, str1);
        strcpy(str1, str3);
        strcpy(str3, temp);
    }
    if (!compare(str2, str3)) {
        strcpy(temp, str2);
        strcpy(str2, str3);
        strcpy(str3, temp);
    }
}
int main() {
    ifstream inFile("strdata.in");
    ofstream outFile("StrSortRes_cstr.out");
    if (!inFile || !outFile) {
        cerr << "文件打开失败！" << endl;
        return 1;
    }
    char s1[21], s2[21], s3[21];
    while (inFile >> s1 >> s2 >> s3) {
        char orig1[21], orig2[21], orig3[21];
        strcpy(orig1, s1);
        strcpy(orig2, s2);
        strcpy(orig3, s3);
        sortThreeStrings(s1, s2, s3);
        cout << "原始字符串：" << orig1 << " " << orig2 << " " << orig3 << endl;
        cout << "排序结果：" << s1 << " " << s2 << " " << s3 << endl << endl;
        outFile << "原始字符串：" << orig1 << " " << orig2 << " " << orig3 << endl;
        outFile << "排序结果：" << s1 << " " << s2 << " " << s3 << endl << endl;
    }

    inFile.close();
    outFile.close();
    return 0;
}
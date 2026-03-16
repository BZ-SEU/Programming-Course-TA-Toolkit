#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<cstring>
#include<fstream>
using namespace std;

void swapStr(char a[], char b[]) {
    char temp[30];
    strcpy(temp, a);
    strcpy(a, b);
    strcpy(b, temp);
}
void sort(char str1[], char str2[], char str3[]) {
    //备份
    char s1[30], s2[30], s3[30];
    strcpy(s1, str1);
    strcpy(s2, str2);
    strcpy(s3, str3);
    // 确保s1是最小的字符串
    int len1, len2;
    len1 = strlen(s1);
    len2 = strlen(s2);
    if ((len1 > len2) || (len1 == len2 && strcmp(s1, s2) > 0)) {
        swapStr(s1, s2);
    }
    len1 = strlen(s1);
    len2 = strlen(s3);
    if ((len1 > len2) || (len1 == len2 && strcmp(s1, s3) > 0)) {
        swapStr(s1, s3);
    }
    len1 = strlen(s2);
    len2 = strlen(s3);
    if ((len1 > len2) || (len1 == len2 && strcmp(s2, s3) > 0)) {
        swapStr(s2, s3);
    }
    strcpy(str1, s1);
    strcpy(str2, s2);
    strcpy(str3, s3);
}

int main() {
    ifstream inFile("C:\\第八次作业\\Proj08-assets\\strdata.in");
    ofstream outFile("C:\\第八次作业\\Proj08-assets\\StrSortRes_cstr.out");

    if (!inFile.is_open()) {
        cout << "错误：无法打开输入文件" << endl;
        return 1;
    }

    if (!outFile.is_open()) {
        cout << "错误：无法打开输出文件" << endl;
        inFile.close();
        return 1;
    }
    for (int i = 1; i < 5; i++) {
        char str1[100], str2[100], str3[100];

        // 初始化数组
        memset(str1, 0, sizeof(str1));
        memset(str2, 0, sizeof(str2));
        memset(str3, 0, sizeof(str3));
        inFile >> str1 >> str2 >> str3;
        if (strlen(str1) == 0 && strlen(str2) == 0 && strlen(str3) == 0) {
            break;  
        }
        // 调用排序函数
       sort(str1, str2, str3);

        cout << str1 << ", " << str2 << ", " << str3 << endl;

        // 写入文件
        outFile << str1 << " " << str2 << " " << str3 << endl;
    }

    inFile.close();
    outFile.close();

 

    return 0;
}
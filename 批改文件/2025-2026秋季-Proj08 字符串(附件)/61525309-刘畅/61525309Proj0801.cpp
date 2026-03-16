#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include <fstream>
#include <cstring>
using namespace std;
void sort(char str1[], char str2[], char str3[]);
int main()
{
	ifstream inFile;        //? 应给出文件名，ifstream inFile("strdata.in");
    ofstream outFile;       //? ofstream outFile("strout.txt");
	if (!inFile) 
	{
		cout << "打开失败" << endl;
	}
	int n;//定义数据组数
	inFile >> n; 
    for(int i=0;i<n;i++)
    {
        char str1[21], str2[21], str3[21];
        char t1[21], t2[21], t3[21];
        inFile >> str1 >> str2 >> str3;
        strcpy_s(t1, sizeof(t1), str1);
        strcpy_s(t2, sizeof(t2), str2);
        strcpy_s(t3, sizeof(t3), str3);
        sort(str1, str2, str3);
        cout << str1 << " " << str2 << " " << str3 << endl;
        outFile<< str1 << " " << str2 << " " << str3 << endl;
    }
	inFile.close();
	outFile.close();
    return 0;
}
void sort(char str1[], char str2[], char str3[])
{
	char temp[21];  // 临时数组
	int a = strlen(str1), b = strlen(str2), c = strlen(str3);
    if (a > b) {
        strcpy_s(temp, sizeof(temp), str1);
        strcpy_s(str1, 21, str2);
        strcpy_s(str2, 21, temp);           //？ a,b 交换
    }
    else if (a == b && strcmp(str1, str2) > 0) {
        strcpy_s(temp, sizeof(temp), str1);
        strcpy_s(str1, 21, str2);
        strcpy_s(str2, 21, temp);
    }

    // 比较str1和str3
    if (a > c) {
        strcpy_s(temp, sizeof(temp), str1);
        strcpy_s(str1, 21, str3);
        strcpy_s(str3, 21, temp);
    }
    else if (a == c && strcmp(str1, str3) > 0) {
        strcpy_s(temp, sizeof(temp), str1);
        strcpy_s(str1, 21, str3);
        strcpy_s(str3, 21, temp);
    }

    // 比较str2和str3
    if (b > c) {
        strcpy_s(temp, sizeof(temp), str2);
        strcpy_s(str2, 21, str3);
        strcpy_s(str3, 21, temp);
    }
    else if (b == c && strcmp(str2, str3) > 0) {
        strcpy_s(temp, sizeof(temp), str2);
        strcpy_s(str2, 21, str3);
        strcpy_s(str3, 21, temp);
    }
}
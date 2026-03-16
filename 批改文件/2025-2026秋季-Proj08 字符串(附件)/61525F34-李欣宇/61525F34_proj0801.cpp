#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

/*
	函数 sort
	功能 实现对三个字符串的排序
	参数
		str1 字符串1
		str2 字符串2
		str3 字符串3
*/
void sort(char str1[], char str2[], char str3[]);

/*
	函数 compare
	功能 实现对两个字符串的比较
	参数
		str1 字符串1
		str2 字符串2
	返回值
		1 str1 > str2
		0 str1 = str2
		-1 str1 < str2
*/
int compare(char str1[], char str2[]);

/*
	函数 strswap
	功能 实现两个字符串的交换
	参数
		str1 字符串1
		str2 字符串2
*/
void strswap(char str1[], char str2[]);

int main()
{
	ifstream ifile("strdata.in");
	ofstream ofile("StrSortRes_cstr.out");
	if (!ifile)
	{
		cout << "strdata.in 文件读取失败" << endl;
		return 1;
	}

	// 读入字符串组数
	int count;
	ifile >> count;

	while (count--)
	{
		// 依次读取每一行字符串数据并输出排序前和排序后的字符串
		char str1[20], str2[20], str3[20];
		ifile >> str1 >> str2 >> str3;
		cout << "待排序的字符串：\n\t" << str1 << " " << str2 << " " << str3 << endl;
		ofile << "待排序的字符串：\n\t" << str1 << " " << str2 << " " << str3 << endl;
		sort(str1, str2, str3);
		cout << "排序后的字符串：\n\t" << str1 << " " << str2 << " " << str3 << endl;
		ofile << "排序后的字符串：\n\t" << str1 << " " << str2 << " " << str3 << endl;
	}

	return 0;
}

void sort(char str1[], char str2[], char str3[])
{
	if (compare(str1, str2) > 0) {
		strswap(str1, str2);
	}

	if (compare(str1, str3) > 0) {
		strswap(str1, str3);
	}

	if (compare(str2, str3) > 0) {
		strswap(str2, str3);
	}
}

int compare(char str1[], char str2[])
{
	int len1 = strlen(str1), len2 = strlen(str2);

	if (len1 > len2) return 1;
	else if (len1 < len2) return -1;
	else return strcmp(str1, str2);
}

void strswap(char str1[], char str2[])
{
	char temp[20];
	strcpy(temp, str1);
	strcpy(str1, str2);
	strcpy(str2, temp);
}
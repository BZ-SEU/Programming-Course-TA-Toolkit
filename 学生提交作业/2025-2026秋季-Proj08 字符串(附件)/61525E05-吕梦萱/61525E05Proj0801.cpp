//字符串排序
#include<iostream>
#include<cstring>
using namespace std;
#define _CRT_SECURE_NO_WARNINGS 
#include<fstream>

void change(char str1[], char str2[]) {
	char str[21];
	for (int i = 0; i < 21; i++) {
		str[i] = str1[i];
		str1[i] = str2[i];
		str2[i] = str[i];
	}
}

bool compare(char str1[], char str2[]) {
	int len1 = 0, len2 = 0;
	while (str1[len1] != '\0') {
		len1++;
	}
	while (str2[len2] != '\0') {
		len2++;
	}
	if (len1 > len2) {
		return true;
	}
	else if (len1 < len2) {
		return false;
	}
	else {
		for (int i = 0; i < len1; i++) {
			if (str1[i] > str2[i]) {
				return true;
			}
			else if (str1[i] < str2[i]) {
				return false;
			}
		}
	}
	return false;
}

void sort(char str1[], char str2[], char str3[]) {
	if (compare(str1, str2)) {
		change(str1, str2);
	}
	if (compare(str2, str3)) {
		change(str2, str3);
	}
	if (compare(str1, str2)) {
		change(str1, str2);
	}
}

int main() {
	int n, nown = 0;
	char str1[21], str2[21], str3[21];
	ifstream ifile("strdata.in.txt");
	ofstream ofile("StrSortRes_cstr.out.txt");
	if (!ifile) {
		cout << "文件打开失败\n";
	}
	if (!ofile) {
		cout << "文件打开失败\n";
	}
	ifile >> n;
	while (ifile >> str1 >> str2 >> str3) {
		if (nown == 0) {
			ofile << "原始字符串：" << endl;
		}
		ofile << str1 <<'\t'<< str2 <<'\t' << str3 << endl;
		nown++;
	}
	nown = 0;
	ifile.clear();
	ifile.seekg(0);
	ifile >> n;
	while (ifile >> str1 >> str2 >> str3) {
		sort(str1, str2, str3);
		if (nown == 0) {
			ofile << "排序后字符串：" << endl;
		}
		ofile << str1 << '\t' << str2 << '\t' << str3 << endl;
		nown++;
	}
	ifile.close();
	ofile.close();
}

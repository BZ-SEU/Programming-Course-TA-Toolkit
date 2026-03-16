#define _CRT_SECURE_NO_WARNINGS 
#include<iostream>
#include<cstring>
#include<fstream>
using namespace std;
void my_sort(char* str1, char* str2, char* str3) {
	int a = strlen(str1), b = strlen(str2), c = strlen(str3);
	char* temp = new char[21]; int t;
	//长度排序
	if (a > b) {
		strcpy(temp, str1); strcpy(str1, str2); strcpy(str2, temp);
		t = a; a = b, b = t;
	}
	if (b > c) {
		strcpy(temp, str2); strcpy(str2, str3); strcpy(str3, temp);
		t = c; c = b; b = t;
	}
	if (a > b) {
		strcpy(temp, str1); strcpy(str1, str2); strcpy(str2, temp);
		t = a; a = b, b = t;
	}
	//字典排序
	if (a == b) {
		if (strcmp(str1, str2) > 0) {
			strcpy(temp, str1); strcpy(str1, str2); strcpy(str2, temp);
		}
	}
	if (c == b) {
		if (strcmp(str2, str3) > 0) {
			strcpy(temp, str2); strcpy(str2, str3); strcpy(str3, temp);
			t = c; c = b; b = t;
		}
	}
	if (a == b) {
		if (strcmp(str1, str2) > 0) {
			strcpy(temp, str1); strcpy(str1, str2); strcpy(str2, temp);
		}
	}
}
int main() {
	ifstream ifile("strdata.in");
	ofstream jfile("StrSortRes_cstr.out");
	char str1[21], str2[21], str3[21];
	char* one=new char[21], * two = new char[21], * three = new char[21];
	int i;
	if ((!ifile) || (!jfile)) {
		cout << "文件打开失败";
		return 1;
	}
	ifile >> i;
	for (; i; i--) {
		ifile >> str1 >> str2 >> str3;
		cout  << "   " << str1 << "   " << str2 << "   " << str3 << endl;
		strncpy(one, str1, 21); strncpy(two, str2, 21); strncpy(three, str3, 21);
		my_sort(one, two, three);
		cout  << "   " << one << "   " << two << "   " << three << endl;
		jfile << "   " << one << "   " << two << "   " << three << endl;
	}
	ifile.close();
	jfile.close();
	delete[] one; delete[] two; delete[] three;
}
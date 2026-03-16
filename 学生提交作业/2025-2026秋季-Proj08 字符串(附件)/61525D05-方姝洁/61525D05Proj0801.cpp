#define _CRT_SECURE_NO_WARNINGS 

#include<iostream>
#include<cstring>
#include<fstream>
using namespace std;

void compare(char* pstr1, char* pstr2) {
	int len1 = strlen(pstr1);
	int len2 = strlen(pstr2);
	if (len1 > len2) {
		char t[21];
		strcpy(t,pstr1);
		strcpy(pstr1, pstr2);
		strcpy(pstr2, t);
	}
	if (len1 == len2) {
		if (strcmp(pstr1, pstr2) > 0) {
			char s[21];
			strcpy(s, pstr1);
			strcpy(pstr1, pstr2);
			strcpy(pstr2, s);
		}
	}
}//比较两个str

void sort(char* pstr1, char* pstr2,char *pstr3) {
	compare(pstr1, pstr2);
	compare(pstr1, pstr3);
	compare(pstr2, pstr3);
}//三个字符串升序排列

int main() {
	ifstream ifile("strdata.in");
	ofstream ofile("StrSortRes_cstr.out");
	if (!ifile) {
		cout << "文件打开失败！" << endl;
		return 1;
	}
	int n;
	ifile >> n;
	char pstr1[21],  pstr2[21],  pstr3[21];
	
	cout << "排序前：" << endl;
	for (int i = 0; i < n; ++i) {
		ifile >> pstr1 >> pstr2 >> pstr3;
		cout << pstr1 <<"  "<<  pstr2 <<"  " << pstr3 << endl;
		sort(pstr1, pstr2, pstr3);
		ofile << pstr1 <<"  " << pstr2 <<"  " << pstr3 << endl;
	}
	ifile.close();
	ifstream ifile2("StrSortRes_cstr.out");
	cout << "排序后" << endl;
	for (int i = 0; i < n; ++i) {
		ifile2 >> pstr1>> pstr2 >> pstr3;
		cout << pstr1 <<"  "<< pstr2<<"  " << pstr3 << endl;
	}
}
#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<fstream>
#include<cstring>
using namespace std;

bool length(const char* a, const char* b);
void sort(char* a, char* b, char* c);
void print(const char* a, const char* b, const char* c) {
	cout << a << " " << b << " " << c << endl;
}
int main() {
	ifstream infile("strdata.in");
	ofstream outfile("StrSortRes_cstr.out");
	if (!infile.is_open() || !outfile.is_open()) {
		cout << "无法打开文件！" << endl;
		return 1;
	}
	char a0[21], b0[21], c0[21];
	char a1[21], b1[21], c1[21];
	for (int i = 0; i < 4; i++) {
		infile >> a0 >> b0 >> c0;
		strcpy(a1, a0);
		strcpy(b1, b0);
		strcpy(c1, c0);
		sort(a0, b0, c0);
		cout << "原始: ";
		print(a1, b1, c1);
		cout << "排序后: ";
		print(a0, b0, c0);
		cout << endl;
		outfile << a0 << " " << b0<< " " << c0 << endl;
	}
	infile.close();
	outfile.close();
	cout << "排序完成，结果已保存至 StrSortRes_cstr.out" << endl;

	return 0;
}

bool length(const char* a, const char* b) {
	int lena = strlen(a);
	int lenb = strlen(b);
	if (lena != lenb) {
		return lena < lenb;
	}
	else return strcmp(a, b) < 0;
}
void sort(char* a, char* b, char* c) {
	char temp[21];
	if (!length(a, b)) { // 如果 str1 > str2，则交换
		strcpy(temp, a);
		strcpy(a, b);
		strcpy(b, temp);
	}
	if (!length(b, c)) { // 如果 str2 > str3，则交换
		strcpy(temp, b);
		strcpy(b, c);
		strcpy(c, temp);
		// 交换后需要重新检查 str1 和 str2
		if (!length(a, b)) {
			strcpy(temp, a);
			strcpy(a, b);
			strcpy(b, temp);
		}
	}
}

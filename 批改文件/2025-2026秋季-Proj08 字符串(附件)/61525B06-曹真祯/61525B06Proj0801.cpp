#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include<fstream>
#include<cstring>

using namespace std;

bool Compare(const char str1[], const char str2[]) {

	int len1 = strlen(str1); 
	int len2 = strlen(str2);  

	if (len1 != len2) {
		return len1 <= len2;
	}
	else {
		return strcmp(str1, str2) <= 0;
	}

}

void Swap(char str1[],char str2[]) {
	char temp[21];
	strcpy(temp, str1);
	strcpy(str1, str2);
	strcpy(str2, temp);
}

void sort(char str1[], char str2[], char str3[]) {
	if (!Compare(str1, str2)) {
		Swap(str1, str2);
	}
	if (!Compare(str1, str3)) {
		Swap(str1, str3);
	}
	if (!Compare(str2, str3)) {
		Swap(str2, str3);
	}
}

int main() {

	ifstream infile("strdata.in");
	if (!infile.is_open()) {
		cout << "无法打开输入文件 strdata.in" << endl;
		return 1;
	}

	ofstream outfile("StrSortRes_cstr.out");
	if (!outfile.is_open()) {
		cout << "无法打开输出文件 StrSortRes_cstr.out" << endl;
		infile.close();
		return 1;
	}

	char str1[21], str2[21], str3[21];

	int num;
	infile >> num;

	while (infile >> str1 >> str2 >> str3) {

		cout << "原始字符串:" << str1 << " " << str2 << " " << str3 << endl;

		sort(str1, str2, str3);

		cout << "排序结果:" << str1 << " " << str2 << " " << str3 << endl << endl;

		outfile << str1 << " " << str2 << " " << str3 << endl;
	}


	infile.close();
	outfile.close();

	cout << "排序结果已保存到 StrSortRes_cstr.out" << endl;

	return 0;
}
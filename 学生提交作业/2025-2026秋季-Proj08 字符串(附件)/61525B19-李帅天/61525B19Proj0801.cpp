#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<cstring>
#include<fstream>

using namespace std;

void swap(char* a, char* b) {
	char temp[20]{ 0 };
	strcpy(temp, a);
	strcpy(a, b);
	strcpy(b, temp);
}

int compare(char* a, char* b) {
	if (strlen(a) != strlen(b))
		return strlen(a) - strlen(b);
	return strcmp(a, b);
}

void sort(char* a, char* b, char* c) {
	if (compare(a, b) > 0)
		swap(a, b);
	if (compare(a, c) > 0)
		swap(a, c);
	if (compare(b, c) > 0)
		swap(b, c);
}

int main() {
	int num{ 0 };
	char str1[20]{ 0 }, str2[20]{ 0 }, str3[20]{ 0 };
	ifstream ifile("strdata.in");
	ofstream ofile("StrSortRes_cstr.out");
	while (!ifile) {
		cout << "File open Error!";
		return 1;
	}
	ifile >> num;
	for (int i = 0; i < num; i++) {
		ifile >> str1 >> str2 >> str3;
		cout << "原始字符串" <<'\t'<< str1 << '\t' << str2 << '\t' << str3 << endl;
		ofile << "原始字符串" << '\t'<<str1 << '\t' << str2 << '\t' << str3 << endl;
		sort(str1, str2, str3);
		cout << "排序结果" <<'\t'<< str1 << '\t' << str2 << '\t' << str3 << endl;
		ofile << "排序结果" <<'\t'<< str1 << '\t' << str2 << '\t' << str3 << endl;
	}
	ifile.close();
	ofile.close();
}
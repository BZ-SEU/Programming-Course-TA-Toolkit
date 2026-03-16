#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<cstring>
#include<fstream>
using namespace std;

void sort(char str1[], char str2[], char str3[]) {
	char* strs[3] = { str1, str2, str3 };
	for (int i = 0; i < 2; i++) {
		for (int j = 0; j < 2 - i; j++) {
			int len1 = strlen(strs[j]);
			int len2 = strlen(strs[j + 1]);

			if (len1 > len2) {
				char* temp = strs[j];
				strs[j] = strs[j + 1];
				strs[j + 1] = temp;
			}
			else if (len1 == len2) {
				if (strcmp(strs[j], strs[j + 1]) > 0) {
					char* temp = strs[j];
					strs[j] = strs[j + 1];
					strs[j + 1] = temp;
				}
			}
		}
	}
	char temp1[21], temp2[21], temp3[21];
	strcpy(temp1, strs[0]);
	strcpy(temp2, strs[1]);
	strcpy(temp3, strs[2]);

	strcpy(str1, temp1);
	strcpy(str2, temp2);
	strcpy(str3, temp3);
}

int main() {
	ifstream infile("strdata.in");
	ofstream outfile("StrSortRes_cstr.out");

	if (!infile.is_open()) {
		cout << "无法打开输入文件" << endl;
		return 1;
	}

	char str1[21], str2[21], str3[21];
	while (infile >> str1 >> str2 >> str3) {
		cout << "原始字符串：" << str1 << " " << str2 << " " << str3 << endl;
		outfile << "原始字符串：" << str1 << " " << str2 << " " << str3 << endl;

		char orig1[21], orig2[21], orig3[21];
		strcpy(orig1, str1);
		strcpy(orig2, str2);
		strcpy(orig3, str3);

		sort(str1, str2, str3);

		cout << "排序结果: " << str1 << " " << str2 << " " << str3 << endl;
		outfile << "排序结果: " << str1 << " " << str2 << " " << str3 << endl;
		cout << endl;
		outfile << endl;

		strcpy(str1, orig1);
		strcpy(str2, orig2);
		strcpy(str3, orig3);
	}
	infile.close();
	outfile.close();

	return 0;
}
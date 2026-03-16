#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<fstream>
#include<cstring>
using namespace std;
void swap(char str1[21], char str2[21]) {
	char t[21];
	strcpy(t, str1);
	strcpy(str1, str2);
	strcpy(str2, t);
}
void Sort(char str[3][21],char res[3][21]) {
	for (int i = 0; i < 2; i++) {
		if (strlen(str[i]) > strlen(str[i+1])) {
			swap(str[i], str[i + 1]);
		}
	}
	for (int i = 0; i < 3; i++) {
		for (int j = i + 1; j < 3; j++) {
			if (strcmp(str[i], str[j]) > 0) {
				swap(str[i], str[j]);
			}
		}
	}
	for (int j = 0; j < 3; j++) {
		strcpy(res[j], str[j]);
	}
	
}

int main() {
	//¶ÁÎÄ¼þ
	ifstream ifile;
	ifile.open("strdata.in");
	if (!ifile) {
		cout << "file open error!\n";
		return 1;
	}
	int n;
    ifile >> n;
	char x[3][21];
	char result[3][21];
	ofstream ofile;
	ofile.open("StrSortRes_cstr.out");
	for (int i = 0; i < n; i++) {
		ifile >> x[0] >> x[1] >> x[2];
		Sort(x,result);
		for (int j = 0; j < 3; j++) {
			cout << result[j] << "\t";
			ofile << result[j] << "\t";
		}
		cout << endl;
		ofile << endl;
	}
	ifile.close();
	ofile.close();
	return 0;
}
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

void sort(char* p1, char* p2, char* p3);


int main() {
	ifstream ifile("strdata.in");
	ofstream ofile("StrSortRes_cstr.out");
	if (!ifile) {
		cout << "无法打开文件！";
		return 1;
	}
	int n;
	ifile >> n;             //存储组数
	char p1[20], p2[20], p3[20];
	for (int i = 1; i <= 4; i++) {
		ifile >> p1 >> p2 >> p3;
		sort(p1, p2, p3);
		cout << p1 << "      " << p2 << "      " << p3 << endl;
		ofile << p1 << "      " << p2 << "      " << p3 << endl;
	}
	ifile.close();
	ofile.close();

	return 0;
}

void sort(char* p1, char* p2, char* p3) {
	
	//比较p1,p2,大的做p1
	if (strlen(p1) < strlen(p2)) {
		char* ptr = p1;		//？交换错误 
		strcpy(p1, p2);
		strcpy(p2, ptr);
	}
	else {
		if (strlen(p1) == strlen(p2)) {
			for (int j = 0; j < strlen(p1); j++) {
				if (*(p1 + j) == *(p2 + j))
					continue;
				else {
					if (*(p1 + j) > *(p2 + j))
						break;
					else {
						char* ptr = p1;
						strcpy(p1, p2);
						strcpy(p2, ptr);
					}
				}
			}
		}
	}
	//比较p2,p3，大的做p2
	if (strlen(p2) < strlen(p3)) {
		char* ptr = p2;
		strcpy(p2, p3);
		strcpy(p3, ptr);
	}
	else {
		if (strlen(p2) == strlen(p3)) {
			for (int j = 0; j < strlen(p2); j++) {
				if (*(p2 + j) == *(p3 + j))
					continue;
				else {
					if (*(p2 + j) > *(p3 + j))
						break;
					else {
						char* ptr = p2;
						strcpy(p2, p3);
						strcpy(p3, ptr);
					}
				}
			}
		}
	}
	//再比较p1,p2,大的做p1
	if (strlen(p1) < strlen(p2)) {
		char* ptr = p1;
		strcpy(p1, p2);
		strcpy(p2, ptr);
	}
	else {
		if (strlen(p1) == strlen(p2)) {
			for (int j = 0; j < strlen(p1); j++) {
				if (*(p1 + j) == *(p2 + j))
					continue;
				else {
					if (*(p1 + j) > *(p2 + j))
						break;
					else {
						char* ptr = p1;
						strcpy(p1, p2);
						strcpy(p2, ptr);
					}
				}
			}
		}
	}
}

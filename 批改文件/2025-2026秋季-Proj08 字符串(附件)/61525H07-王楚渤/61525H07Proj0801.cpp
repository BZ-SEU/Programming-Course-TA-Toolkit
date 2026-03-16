#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<cstring>
#include<fstream>
#include<iomanip>
using namespace std;
void sort(char* str1, char* str2, char* str3,char* &max,char* &middle,char* &min) {
	int x, y, z;
	int arr[3] = { 0,0,0 };
	char* arr1[3] = { str1,str2,str3 };
	const char* str = "aaaaaaaaaaa";
	x = strlen(str1) * 100 + strcmp(str1, str2) + strcmp(str1, str3);
	y = strlen(str2) * 100 + strcmp(str2, str3) + strcmp(str2, str1);
	z = strlen(str3) * 100 + strcmp(str3, str1) + strcmp(str3, str2);
	if (x > y) arr[0]++;
	else arr[1]++;
	if (y > z) arr[1]++;
	else arr[2]++;
	if (x > z) arr[0]++;
	else arr[2]++;
	for (int i = 0;i <= 2;i++) {
		switch (arr[i]) {
		case 2: strcpy(max,arr1[i]);break;
		case 1:strcpy(middle,arr1[i]);break;
		case 0:strcpy(min,arr1[i]);break;
		}
	}
}
int main() {
	char* str_arr[3];
	str_arr[0] = new char[20];
	str_arr[1] = new char[20];
	str_arr[2] = new char[20];
	ifstream ifile("strdata.in");
	ofstream ofile("SrtSortRes_cstr.out");
	if (!ifile) {
		cout << "文件打开失败";
		return 1;
	}
	int a;
	ifile >> a;
	int j = 0;
	while (1) {
		if (ifile.eof()) break;
		for (int i = 0;i <= 2;i++) {
			ifile >> str_arr[i];
			cout << setw(12) << str_arr[i];
		}
		cout << endl;
		char* max=nullptr,*middle= nullptr, *min= nullptr;
		max = new char[20];
		middle = new char[20];
		min = new char[20];
		sort(str_arr[0], str_arr[1], str_arr[2], max, middle, min);
		cout << setw(12) << min << setw(12) << middle << setw(12) << max << endl;
        ofile << setw(12) << min << setw(12) << middle << setw(12) << max << endl;
		memset(str_arr[0], 0, 20);
		memset(str_arr[1], 0, 20);
		memset(str_arr[2], 0, 20);
		delete[] max;
		delete[] middle;
		delete[] min;
	}	
	delete str_arr[0];
	delete str_arr[1];
	delete str_arr[2];
}
#define _CRT_SECURE_NO_WARNINGS  
#include<iostream>
#include<cstring>
#include<fstream>
using namespace std;
void myswap(char* str1, char* str2)
{
	char temp[20];
	strcpy(temp, str1);
	strcpy(str1, str2);
	strcpy(str2, temp);
}
bool compare(const char* str1,const char* str2)
{
	int len1 = strlen(str1), len2 = strlen(str2);
	if (len1 != len2) return len1 > len2;
	int i = 0;
	while (str1[i] == str2[i] && i<len1) i++;
	return str1[i] > str2[i];
}
void sort(char* str1, char* str2, char* str3)
{
	//cin >> str1 >> str2 >> str3;
	int len1 = strlen(str1), len2 = strlen(str2), len3 = strlen(str3);
	if (compare(str1, str2)) myswap(str1, str2);
	if (compare(str1, str3)) myswap(str1, str3);
	if (compare(str2, str3)) myswap(str2, str3);
}
int main()
{
	ifstream ifile;
	ofstream ofile;
	ifile.open("strdata.in");
	ofile.open("StrSortRes_cstr.out");
	if (!ifile) {
		cout << "reading error!" << endl;
		return 1;
	}
	int n;
	ifile >> n;
	for (int i = 0; i < n; i++)
	{
		char str1[20], str2[20], str3[20];
		ifile >> str1 >> str2 >> str3;
		sort(str1, str2, str3);
		cout << str1 << " " << str2 << " " << str3 << endl;
		ofile << str1 << " " << str2 << " " << str3 << endl;
	}
	ifile.close();
	return 0;
}
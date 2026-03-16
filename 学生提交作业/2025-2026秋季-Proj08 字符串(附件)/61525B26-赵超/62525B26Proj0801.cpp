#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
using namespace std;

int compare(const char s1[], const char s2[])
{
	int len1 = strlen(s1);
	int len2 = strlen(s2);
	if (len1 != len2)
	{
		return len1 - len2;
	}
	else
	{
		return strcmp(s1, s2);
	}
}

void swap(char str1[], char str2[])
{
	char temp[21];
	strcpy(temp, str1);
	strcpy(str1, str2);
	strcpy(str2, temp);
}

void sort(char str1[],char str2[],char str3[])
{
	if (compare(str1, str2) > 0) 
		swap(str1, str2);
	if (compare(str1, str3) > 0) 
		swap(str1, str3);
	if (compare(str2, str3) > 0) 
		swap(str2, str3);
}


int main()
{
	ifstream ifile("D:\\strdata.in");
	ofstream ofile("StrSortRes_cstr.out");
	if (!ifile||!ofile)
	{
		cout << "file open error!";
		return 1;
	}
	int num = 0;
	char str1[21], str2[21], str3[21];
	ifile >> num;
	cout << "排序结果：";
	ofile << "排序结果：";
	for (int i = 0; i < num; i++)
	{
		ifile >> str1 >> str2 >> str3;
		sort(str1, str2, str3);
		cout<< endl << str1 << '\t' << str2 << '\t' << str3 << '\t';
		ofile << endl << str1 << '\t' << str2 << '\t' << str3 << '\t';
	}
	ifile.close();
	ofile.close();
}

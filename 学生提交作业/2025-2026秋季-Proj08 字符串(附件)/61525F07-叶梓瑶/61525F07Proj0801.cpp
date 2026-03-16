//采用“C 风格字符串”，实现三个字符串 str1,str2,str3“从小到大”排序

#define _CRT_SECURE_NO_WARNINGS//注意#define 后有空格
#include<iostream>
#include<fstream>
#include<string>
using namespace std;

//自定义函数cmp,用于实现两个字符串的大小比较
void cmp(char* str1, char* str2)
{
	if (strlen(str1) < strlen(str2));
	else if (strlen(str1) > strlen(str2))
	{
		char temp[20];
		strcpy(temp, str1);
		strcpy(str1, str2);
		strcpy(str2, temp);
	}
	else
	{
		int judge = strcmp(str1, str2);
		if (judge > 0) {
			char temp[20];
			strcpy(temp, str1);
			strcpy(str1, str2);
			strcpy(str2, temp);
		}
		else if (judge < 0);
	}

}
//实现三个字符串 str1,str2,str3“从小到大”排序。排序规则为，首先
//按字符串长度，长度长的字符串较大，长度相同时，按常规字符串比较规则
void sort(char* str1, char* str2, char* str3)
{
	cmp(str1, str2);
	cmp(str1, str3);
	cmp(str2, str3);
	cout << "排序结果：" << endl;
	cout << str1 << "  <  " << str2 << "  <  " << str3 << endl;
}


int main() {
	int i;
	char str1[20], str2[20], str3[20];
	ifstream ifile("E:\\Users\\27671\\OneDrive\\文档\\A C++_Code\\61525F07Proj08\\Proj08-assets\\strdata.in");
	if (!ifile) {
		cout << "文件打开失败\n";
		return 1;
	}


	ofstream ofile("E:\\Users\\27671\\OneDrive\\文档\\A C++_Code\\61525F07Proj08\\Proj08-assets\\StrSortRes_cstr.out.txt");
	ifile >> i;
	for (int j = 0; j < i; j++)
	{
		ifile >> str1 >> str2 >> str3;
		cout << "待比较的字符串：" << endl;
		ofile << "待比较的字符串：" << endl;
		cout << str1 << '\t' << str2 << '\t' << str3 << endl;
		ofile << str1 << '\t' << str2 << '\t' << str3 << endl;

		sort(str1, str2, str3);

		ofile << "排序结果：" << endl;
		ofile << str1 << "  <  " << str2 << "  <  " << str3 << endl;
		cout << endl;
		ofile << endl;
	}
	ifile.close();
	ofile.close();
	return 0;
}
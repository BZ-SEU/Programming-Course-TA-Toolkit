#include<cstring>
#include<iostream>
#include<fstream>
using namespace std;
void sort(char *word[])
{
	for (int i = 0; i < 3-1; i++)
	{
		for (int j = 0; j < 3 - i - 1; j++)
		{
			if (strlen(word[j]) > strlen(word[j + 1]) || strcmp(word[j], word[j + 1]) > 0)		//？ condition
			{
				char* temp = word[j];
				word[j] = word[j + 1];
				word[j + 1] = temp;
			}
		}
	}
}
int main()
{
	ifstream ifile("strdata.in");
	ofstream ofile("StrSortRes_cstr.out");
	if (!ifile)
	{
		cout << "找不到数据文件" << endl;
		return 1;
	}
	int n;
	ifile >> n;
	char str1[20];
	char str2[20];
	char str3[20];
	for (int i = 0; i < n; i++)
	{
		ifile >> str1 >> str2 >> str3;
		char* word[3] = { str1,str2,str3 };
		sort(word);
		for (int j = 0; j < 3; j++)
		{
			ofile << word[j] << '\t';
			//cout << word[j] << '\t';
		}
		ofile << '\n';
		//cout << '\n';
	}

	system("pause");
	return 0;
}
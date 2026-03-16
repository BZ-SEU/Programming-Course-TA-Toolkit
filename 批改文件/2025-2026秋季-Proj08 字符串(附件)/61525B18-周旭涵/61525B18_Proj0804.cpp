#include<iostream>
#include<string>
#include<fstream>

using namespace std;

void change(string wordsource[], string wordresult[], const int* key, int keynum, int num)
{
	int k = 0;
	for (int j = 0; j < num; j++)
	{
		wordresult[j] = wordsource[j];
		for (int i = 0; i < wordsource[j].length(); i++)
		{
			if (wordsource[j][i] <= 57 && wordsource[j][i] >= 48)//数字
			{
				char temp = wordsource[j][i] + key[k];
				if (temp > 57)
					wordresult[j][i] = 48 + temp - 57 - 1;
				else if (temp < 48)
					wordresult[j][i] = 57 + temp - 48 + 1;
				else
					wordresult[j][i] = temp;
				k++;
			}
			else if (wordsource[j][i] <= 90 && wordsource[j][i] >= 65)//大写字母
			{
				char temp = wordsource[j][i] + key[k];
				if (temp > 90)
					wordresult[j][i] = 65 + temp - 90 - 1;
				else if (temp < 48)
					wordresult[j][i] = 90 + temp - 65 + 1;
				else
					wordresult[j][i] = temp;
				k++;
			}
			else if (wordsource[j][i] <= 122 && wordsource[j][i] >= 97)//小写字母
			{
				char temp = wordsource[j][i] + key[k];
				if (temp > 122)
					wordresult[j][i] = 97 + temp - 122 - 1;
				else if (temp < 48)
					wordresult[j][i] = 122 + temp - 97 + 1;
				else
					wordresult[j][i] = temp;
				k++;
			}
			if (k >= keynum)
			{
				k -= keynum;
			}
		}
		
	}
}
//分类讨论多分几种情况：数字，字母，其他。再分为小超，大超和没超。

void TransEncrypt(string wordsource[], string wordresult[], int num)
{
	for (int j = 0; j < num; j++)
	{
		string current_line = "  ";
		for (int i = 0; i < wordsource[j].length(); i++)
		{
			if (wordsource[j][i] <= '9' && wordsource[j][i] >= '0' || wordsource[j][i] <= 'z' && wordsource[j][i] >= 'a' || wordsource[j][i] <= 'Z' && wordsource[j][i] >= 'A')
			{
				unsigned int n = wordsource[j][i];
				current_line += (char)(n / 100 + '0');
				current_line += (char)(n / 10 % 10 + '0');
				current_line += (char)(n % 10 + '0');
			}
			else
			{
				current_line += wordsource[j][i];
			}
		}
		wordresult[j] = current_line;
	}
}

int main()
{
	ifstream ifile("plaintext.in");
	ofstream ofile("cilhertext.out");
	int key[] = { 5,9,8,-4,3,2 };
	if (!ifile)
	{
		cout << "无文件输入，请检查后重试。" << endl;
		return 1;
	}
	string word_source[3];		//？ 代码通用性不足
	int count = 0;
	while (count < 3 && getline(ifile, word_source[count])) {
		count++;
	}
	string word_result[3];
	string word_final_result[3];
	change(word_source, word_result, key, 6, 3);
	TransEncrypt(word_result, word_final_result, 3);
	for (int i = 0; i < 3; i++)
	{
		cout << "原始明文："<<'\t'<<word_source[i] << endl;
		cout << "加密结果：" << '\t' << word_final_result[i] << endl;
		ofile << "原始明文：" << '\t' << word_source[i] << endl;
		ofile << "加密结果：" << '\t' << word_final_result[i] << endl;
	}
	system("pause");
	return 0;
}
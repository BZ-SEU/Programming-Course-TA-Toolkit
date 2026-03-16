#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
using namespace std;

void CaesarEncrypt(string& pdestext, const string& psourtext, const int* key, int keynum)
{
	int len = psourtext.length();
	pdestext = psourtext;
	for (int i = 0; i < len; i++)
	{
		int count = i % keynum;
		char original = psourtext[i];
		
		if (original >= '0' && original <= '9')
		{
			pdestext[i] = psourtext[i] + key[count];
			while (pdestext[i] > '9')
			{
				pdestext[i] -= 10;  // Êý×ÖÑ­»·
			}
			while (pdestext[i] < '0')
			{
				pdestext[i] += 10;
			}
		}
		else if (original >= 'A' && original <= 'Z')
		{
			pdestext[i] = psourtext[i] + key[count];
			while (pdestext[i] > 'Z')
			{
				pdestext[i] -= 26;  // ´óÐ´×ÖÄ¸Ñ­»·
			}
			while (pdestext[i] < 'A')
			{
				pdestext[i] += 26;
			}
		}
		else if (original >= 'a' && original <= 'z')
		{
			pdestext[i] = psourtext[i] + key[count];
			while (pdestext[i] > 'z')
			{
				pdestext[i] -= 26;  // Ð¡Ð´×ÖÄ¸Ñ­»·
			}
			while (pdestext[i] < 'a')
			{
				pdestext[i] += 26;
			}
		}
		else
		{
			pdestext[i] = psourtext[i];
		}
	}
}

void TransEncrypt(string& pdestext, string& psourtext)
{
	int len = psourtext.length();
	pdestext.resize(len * 3);
	for (int i = 0; i < len; i++)
	{
		char temp = psourtext[i];
		if (temp < 47 || (temp > 57 && temp < 65) || (temp > 90 && temp < 97) || temp>122)
			continue;
		else
		{
			char digit3 = (temp / 100) + '0';
			char digit2 = ((temp / 10) % 10) + '0';
			char digit1 = (temp % 10) + '0';
			pdestext += digit3;
			pdestext += digit2;
			pdestext += digit1;
		}
	}
}

int main()
{
	ifstream ifile("D:\\plaintext.in");
	ofstream ofile("ciphertext.out");
	if (!ifile || !ofile)
	{
		cout << "open file error!";
		return 1;
	}
	int count = 0;
	const int key[] = { 5, 9, 8, -4, 3, 2 };
	string str,step1,step2;
	while (getline(ifile, str))
	{
		cout << "Plaintext:" << str << endl;
		CaesarEncrypt(step1, str, key, 6);
		cout << "Step1 ciphertext:" << step1 << endl;
		TransEncrypt(step2, step1);
		cout << "Step2 ciphertext:" << step2 << endl;
		ofile << step2;
	}
	ifile.close();
	ofile.close();
	return 0;
}







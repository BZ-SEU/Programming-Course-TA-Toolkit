#include<iostream>
#include<string>
#include<fstream>
using namespace std;
/**
 * @brief            实现凯撒密码加密算法
 * @param psourtext  待加密字符串
 * @param key        加密密钥
 * @param keynum     密钥个数
 * @param pdestext   密文字符串
**/
string CaesarEncrypt(string psourtext, const int* key, int keynum)		
{
	string pdestext{};
	int cnt = 0;
	int len = psourtext.length();
	for (int i = 0; i < len; i++)
	{
		char ch = psourtext[i];  //循环对每个字符处理
		if (ch >= 'a' && ch <= 'z')  //小写以及大写 采用模运算实现循环
		{
			if ((ch + key[cnt % keynum] - 'a') < 0) pdestext += (ch + key[cnt % keynum] - 'a') + 26 + 'a'; //小于0就加上26变成正数
			else pdestext += (ch + key[cnt % keynum] - 'a') % 26 + 'a'; //大于0就取模
			cnt++;
		}
		else if (ch >= 'A' && ch <= 'Z')
		{
			if ((ch + key[cnt % keynum] - 'A') < 0) pdestext += (ch + key[cnt % keynum] - 'A') + 26 + 'A';
			else pdestext += (ch + key[cnt % keynum] - 'A') % 26 + 'A';
			cnt++;
		}
		else if (ch >= '0' && ch <= '9') //处理数字
		{
			if ((ch + key[cnt % keynum] - '0') < 0) pdestext += (ch + key[cnt % keynum] - '0') + 10 + '0';
			else pdestext += (ch + key[cnt % keynum] - '0') % 10 + '0';
			cnt++;
		}
		else pdestext += ch; //其他不处理
	}
	return pdestext;
}
/**
 * @brief              实现ASCII码转换加密算法
 * @param psourtext    待加密字符串
 * @param pdestest     密文字符串
**/
string TransEncrypt(string psourtext)
{
	string pdestext;
	int len = psourtext.length();
	for (int i = 0; i < len; i++)
	{
		if ((psourtext[i] >= '0' && psourtext[i] <= '9') || (psourtext[i] >= 'a' && psourtext[i] <= 'z') || (psourtext[i] >= 'A' && psourtext[i] <= 'Z'))
		{
			int h = int(psourtext[i]);
			int a = h / 100, b = h / 10 % 10, c = h % 10; //拆分ASC码
			pdestext += '0' + a;   //添加入结果字符串中
			pdestext += '0' + b;
			pdestext += '0' + c;
		}
		else pdestext += psourtext[i];
	}
	return pdestext;
}
int main()
{
	ifstream ifile;
	ofstream ofile;
	ifile.open("plaintext.in");
	if (!ifile) {
		cout << "reading error!";
		return 1;
	}
	ofile.open("ciphertext.out");
	const int key[] = { 5, 9, 8, -4, 3, 2 };
	const int NUM = 6;
	string plaintext;
	getline(ifile, plaintext);
	string result1 = CaesarEncrypt(plaintext, key, NUM); //凯撒密码
	string result2 = TransEncrypt(result1); //第二次加密
	cout << "Plaintext:" << plaintext << endl;
	cout << "Step1 Ciphertext:" << result1 << endl;
	cout << "Step2 Ciphertext:" << result2 << endl;
	ofile << "Plaintext:" << plaintext << endl;
	ofile << "Step1 Ciphertext:" << result1 << endl;
	ofile << "Step2 Ciphertext:" << result2 << endl;
	ifile.close();
	ofile.close();
	return 0;
}
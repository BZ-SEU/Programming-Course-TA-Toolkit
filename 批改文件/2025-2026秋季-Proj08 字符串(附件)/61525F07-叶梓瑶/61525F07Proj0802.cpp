//字符串明文两重加密及测试
#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<cstring>

using namespace std;

/**
 * @brief            实现凯撒密码加密算法
 * @param pdestext   密文字符串
 * @param psourtext  待加密字符串
 * @param key        加密密钥
 * @param keynum     密钥个数
**/
void CaesarEncrypt(char* pdestext, const char* psourtext, const int* key, int keynum)
{
	for (int i = 0; psourtext[i] != '\0'; i++)
	{
		//密钥 key[j]
		int j = i % keynum;
		//密文字符串=明文+密钥
		pdestext[i] = psourtext[i] + key[j];
		//越界处理
		//1.小写字母
		if (psourtext[i] >= 'a' && psourtext[i] <= 'z')
		{
			if (pdestext[i] > 'z')
				pdestext[i] -= 26;
			if (pdestext[i] < 'a')
				pdestext[i] += 26;
		}
		//2.大写字母
		else if (psourtext[i] >= 'A' && psourtext[i] <= 'Z')
		{
			if (pdestext[i] > 'Z')
				pdestext[i] -= 26;
			if (pdestext[i] < 'A')
				pdestext[i] += 26;
		}
		//3.数字
		else if (psourtext[i] >= '0' && psourtext[i] <= '9')
		{
			if (pdestext[i] > '9')
				pdestext[i] -= 10;
			if (pdestext[i] < '0')
				pdestext[i] += 10;
		}
	}
	pdestext[strlen(psourtext)] = '\0';
}

/**
 * @brief              实现ASCII码转换加密算法
 * @param pdestest     密文字符串
 * @param psourtext    待加密字符串
**/
void TransEncrypt(char* pdestext, const char* psourtext)
{
	pdestext[0] = '\0';
	for (int i = 0; psourtext[i] != '\0'; i++)
	{
		char temp[4]{};
		int askii = psourtext[i];
		temp[0] = (askii / 100)+'0';
		temp[1] = (askii % 100) / 10 + '0';
		temp[2] = askii % 10+ '0';
		temp[3] = '\0';
		strcat(pdestext, temp);
	}
}


int main()
{
	const int code[] = { 5, 9, 8, 4, 3, 2 };		//凯撒加密密钥数组
	const char msg[] = "ABuio1987";					//明文字符串
	int keynum = 6;
	char ciphertext1[10];
	char* ciphertext2 = new char[3 * strlen(msg)+1];

	CaesarEncrypt(ciphertext1, msg, code, keynum);
	TransEncrypt(ciphertext2, ciphertext1);

	cout << "Plaintext: ";
	cout << msg << endl;
	cout << "Step1 Ciphertext: ";
	cout << ciphertext1 << endl;
	cout << "Step2 Ciphertext: ";
	cout << ciphertext2 << endl;

	delete[] ciphertext2;
	return 0;
}


	/*
	简答题：两重加密的密文动态数组内存空间大小是如何确定的？
	答：
	ASCII转换加密将每个字符转换为3位十进制数字字符串,
	因此动态数组大小为：3 × 明文字符串长度 + 1（结束符）

	*/

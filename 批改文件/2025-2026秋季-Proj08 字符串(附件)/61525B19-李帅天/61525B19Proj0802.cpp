//字符串明文两重加密及测试
#define _CRT_SECURE_NO_WARNINGS

#include<iostream>      

using namespace std;

/**
 * @brief            实现凯撒密码加密算法
 * @param psourtext  待加密字符串
 * @param key        加密密钥
 * @param keynum     密钥个数
 * @param pdestext   密文字符串
**/
void CaesarEncrypt(char* pdestext, const char* psourtext, const int* key, int keynum)
{
	// Your Code
	strcpy(pdestext, psourtext);
	int i{ 0 };
	for (int j = 0; j < strlen(psourtext); j++) {
		int move = key[i];
		if (pdestext[j] >= 'A' && pdestext[j] <= 'Z') {
			pdestext[j] = 'A' + (pdestext[j] - 'A' + move) % 26;
		}
		else if (pdestext[j] >= 'a' && pdestext[j] <= 'z') {
			pdestext[j] = 'a' + (pdestext[j] - 'a' + move) % 26;
		}
		else if (pdestext[j] >= '0' && pdestext[j] <= '9') {
			pdestext[j] = '0' + (pdestext[j] - '0' + move) % 10;
		}
		i = (i + 1) % keynum;
	}
}

/**
 * @brief              实现ASCII码转换加密算法
 * @param psourtext    待加密字符串
 * @param pdestest     密文字符串
**/
void TransEncrypt(char* pdestext, const char* psourtext)
{
	// Your Code

	int j{ 0 };
	for (int i = 0; i < strlen(psourtext); i++) {
		int ascii = static_cast<unsigned char>(psourtext[i]);
		int hud = ascii / 100, ten = (ascii % 100) / 10, one = ascii % 10;
		pdestext[j++] = '0' + hud;
		pdestext[j++] = '0' + ten;
		pdestext[j++] = '0' + one;
	}
	pdestext[j] = '\0';
}

int main()
{
	const int code[] = { 5, 9, 8, 4, 3, 2 };		//凯撒加密密钥数组
	const char msg[] = "ABuio1987";					//明文字符串

	// Your Code
	cout << "Plaintext: " << msg << endl;
	char* mid = new char[strlen(msg)+1];
	char* pdestext = new char[strlen(msg) * 3+1];
	CaesarEncrypt(mid, msg, code, sizeof(code) / sizeof(int));
	cout << "Step1 Ciphertext: " << mid << endl;
	TransEncrypt(pdestext, mid);
	cout << "Step2 Ciphertext: " << pdestext << endl;
	delete[] mid;
	delete[] pdestext;
	return 0;
}

/*
简答题：两重加密的密文动态数组内存空间大小是如何确定的？
答：1）第一重：根据明文长度（字符个数）确定，因为每个明文第一重加密后还是单个，所以字符个数不变，动态数组内存空间要加一来存储\0；
	2）第二重：根据第一重密文中字符长度（即明文字符长度）确定，由于以ASCII码形式加密，故每个明文对应3位密文，动态数组空间为明文字符长度*3+1（多加的一用来存储\0）。


*/

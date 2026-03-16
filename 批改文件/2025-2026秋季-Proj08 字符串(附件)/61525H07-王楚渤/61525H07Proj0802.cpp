#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<cstring>
#include<fstream>
#include<iomanip>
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
	int size = strlen(psourtext);
	for (int i = 0;i < size;i++) {
		pdestext[i] = psourtext[i] + key[i % keynum];
		if ('a' <= psourtext[i] && 'z' >= psourtext[i]) {
			while (pdestext[i] > 'z') pdestext[i] -= 'z' - 'a' + 1;
			while (pdestext[i] < 'a') pdestext[i] += 'z' - 'a' + 1;
		}
		if ('A' <= psourtext[i] && 'Z' >= psourtext[i]) {
			while (pdestext[i] > 'Z') pdestext[i] -= 'Z' - 'A' + 1;
			while (pdestext[i] < 'A') pdestext[i] += 'Z' - 'A' + 1;
		}
	}
	pdestext[size] = '\0';
}

/**
 * @brief              实现ASCII码转换加密算法
 * @param psourtext    待加密字符串
 * @param pdestest     密文字符串
**/
void TransEncrypt(char* pdestext, const char* psourtext)
{
	int size = strlen(psourtext);
	for (int i = 0;i < size;i++) {
		int a = psourtext[i] % 10;
		int c = psourtext[i] / 100;
		int b = (psourtext[i] / 10) % 10;  
		pdestext[3 * i] = c + '0';
		pdestext[3 * i + 1] = b+'0';
		pdestext[3 * i + 2] = a+'0';
	}
	pdestext[3 * size] = '\0';
}

int main()
{
	const int code[] = { 5, 9, 8, 4, 3, 2 };		//凯撒加密密钥数组
	const char msg[] = "ABuio1987";					//明文字符串
	char *caesar=new char[sizeof(msg)/sizeof(msg[0])];
	CaesarEncrypt(caesar, msg, code, sizeof(code)/sizeof(code[0]));
	char *asc2=new char[3 * sizeof(msg) / sizeof(msg[0])];
	TransEncrypt(asc2, caesar);
	cout << "Plaintext:" << msg << endl;
	cout << "Step1 Ciphertext :" << caesar<<endl;
	cout << "Step2 Ciphertext :" << asc2<<endl;
	delete[]caesar;
	delete[]asc2;
	return 0;
}

/*
简答题：两重加密的密文动态数组内存空间大小是如何确定的？
答：通过strlen和sizeof(arr)/sizeof(arr[0])的方法计算并确定。


*/

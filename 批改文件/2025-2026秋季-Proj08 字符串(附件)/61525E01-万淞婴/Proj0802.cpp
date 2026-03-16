#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<cstring>
using namespace std;
/**
 * @brief            实现凯撒密码加密算法
 * @param psourtext  待加密字符串
 * @param key        加密密钥
 * @param keynum     密钥个数
 * @param pdestext   密文字符串
**/
char single(char c, int key) {
	if (c >= 'A' && c <= 'Z') {
		c = 'A' + (c - 'A' + key) % 26;
	}
	else if (c >= 'a' && c <= 'z') {
		c = 'a' + (c - 'a' + key) % 26;
	}
	else if (c >= '0' && c <= '9') {
		c = '0' + (c - '0' + key) % 10;
	}
	else {
		cout << "error!";
	}
	return c;
}
void CaesarEncrypt(char* pdestext, const char* psourtext, const int* key, int keynum) {
	for (int i = 0; i < strlen(psourtext); i++) {
		pdestext[i] = single(psourtext[i], key[i % keynum]);
	}
	pdestext[strlen(psourtext)] = '\0';
}

/**
 * @brief              实现ASCII码转换加密算法
 * @param psourtext    待加密字符串
 * @param pdestest     密文字符串
**/
void TransEncrypt(char* pdestext, const char* psourtext) {
	for (int i = 0; i < strlen(psourtext); i++) {
		int asc = static_cast<int>(psourtext[i]);
		if (asc < 10) {
			pdestext[i * 3 + 0] = '0';
			pdestext[i * 3 + 1] = '0';
			pdestext[i * 3 + 2] = asc+'0';
		}
		else if (asc >= 10 && asc < 100) {
			pdestext[i * 3 + 0] = '0';
			pdestext[i * 3 + 1] = asc / 10 + '0';
			pdestext[i * 3 + 2] = asc % 10 + '0';
		}
		else {
			pdestext[i * 3 + 0] = asc / 100 + '0';
			pdestext[i * 3 + 1] = (asc - asc / 100 * 100 - asc % 10) / 10 + '0';
			pdestext[i * 3 + 2] = asc % 10 + '0';
		}
		for (int j = 0; j < 3; j++) {
			cout << pdestext[i * 3 + j];
		}
	}
	pdestext[strlen(psourtext) * 3] = '\0';
}

int main() {
	const int code[] = { 5, 9, 8, 4, 3, 2 };		//凯撒加密密钥数组
	const char msg[] = "ABuio1987";	//明文字符串
	char* temppdestext = new char[strlen(msg) + 1];
	char* pdestext = new char[strlen(msg) * 3 + 1];
	CaesarEncrypt(temppdestext, msg, code, sizeof(code) / sizeof(code[0]));
	TransEncrypt(pdestext, temppdestext);
	delete[] temppdestext;
	delete[] pdestext;
	return 0;
}
/*
简答题：两重加密的密文动态数组内存空间大小是如何确定的？
答：
1.和原明文一样，最后有一个结束符
2.一个明文对应三个ascii码，最后有一个结束符
*/
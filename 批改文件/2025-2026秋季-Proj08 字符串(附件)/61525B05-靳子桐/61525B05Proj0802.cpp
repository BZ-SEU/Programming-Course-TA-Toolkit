//字符串明文两重加密及测试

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
void CaesarEncrypt(char* pdestext, const char* psourtext, const int* key, int keynum)
{
	int i = 0;
	while (psourtext[i] != '\0') {
		char ch = psourtext[i];
		int currentKey = key[i % keynum];

		if (ch >= 'A' && ch <= 'Z') {
			ch = ch + currentKey;
			if (ch > 'Z') {
				ch = 'A' + (ch - 'Z' - 1);
			}
		}
		else if (ch >= 'a' && ch <= 'z') {
			ch = ch + currentKey;
			if (ch > 'z') {
				ch = 'a' + (ch - 'z' - 1);
			}
		}
		else if (ch >= '0' && ch <= '9') {
			ch = ch + currentKey;
			if (ch > '9') {
				ch = '0' + (ch - '9' - '1');		//???
			}
		}
		pdestext[i] = ch;
		i++;
	}
	pdestext[i] = '\0';
}

/**
 * @brief              实现ASCII码转换加密算法
 * @param psourtext    待加密字符串
 * @param pdestest     密文字符串
**/
void TransEncrypt(char* pdestext, const char* psourtext)
{
	int pos = 0;
	for (int i = 0; psourtext[i] != '\0'; i++) {
		int ascii = static_cast<int>(psourtext[i]);
		pdestext[pos++] = '0' + (ascii / 100);
		pdestext[pos++] = '0' + ((ascii / 10) % 10);
		pdestext[pos++] = '0' + (ascii % 10);
	}
	pdestext[pos] = '\0';
}

int main()
{
	const int code[] = { 5, 9, 8, 4, 3, 2 };		//凯撒加密密钥数组
	const char msg[] = "ABuio1987";					//明文字符串

	int msglen = strlen(msg);
	int keynum = sizeof(code) / sizeof(code[0]);
	char* step1result = new char[msglen + 1];

	CaesarEncrypt(step1result, msg, code, keynum);
	int step2len = msglen * 3;
	char* step2result = new char[step2len + 1];
	TransEncrypt(step2result, step1result);
	cout << "Plaintext: " << msg << endl;
	cout << "Step1 Ciphertext: " << step1result << endl;
	cout << "Step2 Ciphertext: " << step2result << endl;

	delete[] step1result;
	delete[] step2result;
	return 0;
}

/*
简答题：两重加密的密文动态数组内存空间大小是如何确定的？
答：第一步：凯撒加密每个明文字符都对应一个加密后的字符，一一对应，所以加密后需要的空间与明文长度相同，得到strlen(msg) + 1。
第二步：ascii转换将每个字符转换为3位10进制数字，所需长度位明文长度三倍，得到 strlen(msg) * 3 + 1 。

*/

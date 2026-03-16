//字符串明文两重加密及测试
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
	int n1 = 0;
	while (psourtext[n1] != '\0') {
		n1++;
	}
	for (int i = 0; i < n1; i++) {
		int n = i % keynum;
		if (psourtext[i] >= 'A' && psourtext[i] <= 'Z') {
			pdestext[i] = 'A' + (psourtext[i] - 'A' + key[n]) % 26;
		}
		else if (psourtext[i] >= 'a' && psourtext[i] <= 'z') {
			pdestext[i] = 'a' + (psourtext[i] - 'a' + key[n]) % 26;
		}
		else if(psourtext[i] >= '0' && psourtext[i] <= '9'){
			pdestext[i] = '0' + (psourtext[i] - '0' + key[n]) % 10;
		}
	}
	pdestext[n1] = '\0';
}

/**
 * @brief              实现ASCII码转换加密算法
 * @param psourtext    待加密字符串
 * @param pdestext     密文字符串
**/
void TransEncrypt(char* pdestext, const char* psourtext)
{
	int n = 0;
	while (psourtext[n] != '\0') {
		n++;
	}
	for (int i = 0; i< n; i++) {
		int text = static_cast<int>(psourtext[i]);
		if (text < 100) {
			pdestext[3 * i] = '0';
			pdestext[3 * i + 1] = '0'+text / 10;
			pdestext[3 * i + 2] = '0'+text % 10;
		}
		else {
			pdestext[3 * i] ='0'+ text / 100;
			pdestext[3 * i + 1] ='0'+ (text % 100) / 10;
			pdestext[3 * i + 2] ='0'+ text % 10;
		}
	}
	pdestext[3 * n] = '\0';
}

int main()
{
	const int code[] = { 5, 9, 8, 4, 3, 2 };		//凯撒加密密钥数组
	const char msg[] = "ABuio1987";		//明文字符串

	int keynum = sizeof(code) / sizeof(code[0]);
	int n1 = 0;
	while (msg[n1] != '\0') {
		n1++;
	}
	int midLen = n1+1;
	char* midpdestext = new char[midLen];
	int finalLen = n1 * 3 + 1;
	char* pdestext = new char[finalLen];
	
	CaesarEncrypt(midpdestext, msg, code, keynum);
	TransEncrypt(pdestext, midpdestext);
	cout << "Plaintext:" << msg << endl;
	cout << "Step1 Ciphertext:" << midpdestext << endl;
	cout << "Step2 Ciphertext:" << pdestext;

	delete[] midpdestext;
	delete[] pdestext;
	return 0;
}

/*
简答题：两重加密的密文动态数组内存空间大小是如何确定的？
答：
中间密文的内存空间大小是通过计算明文字符串长度再加'\0'的长度。
最后的密文是明文字符串长度乘3再加'\0'的长度。
*/


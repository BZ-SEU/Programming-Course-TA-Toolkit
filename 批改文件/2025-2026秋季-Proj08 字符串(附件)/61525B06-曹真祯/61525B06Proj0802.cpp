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
	// Your Code
	int len = strlen(psourtext);

	for (int i = 0; i < len; i++) {
		char ch = psourtext[i];
		if (ch >= '0' && ch <= '9') {
			pdestext[i]= (ch - '0' + key[i % keynum]) % 10 + '0';
		}
		else if (ch >= 'a' && ch <= 'z') {
			pdestext[i] = (ch - 'a' + key[i % keynum]) % 26 + 'a';
		}
		else if (ch >= 'A' && ch <= 'Z') {
			pdestext[i] = (ch - 'A' + key[i % keynum]) % 26 + 'A';
		}
		else {
			pdestext[i] = ch;
		}
	}

	pdestext[len] = '\0';

}

/**
 * @brief              实现ASCII码转换加密算法
 * @param psourtext    待加密字符串
 * @param pdestest     密文字符串
**/
void TransEncrypt(char* pdestext, const char* psourtext)
{
	// Your Code
	int len = strlen(psourtext);

	for (int i = 0; i < len; i++) {

		int ascii = (int)psourtext[i];

		int a = ascii / 100;     
		int b = (ascii % 100) / 10; 
		int c = ascii % 10;   

		pdestext[i * 3] = a + '0';     
		pdestext[i * 3 + 1] = b + '0'; 
		pdestext[i * 3 + 2] = c + '0'; 

	}

	pdestext[len * 3] = '\0';

}

int main()
{	
	const int code[] = { 5, 9, 8, 4, 3, 2 };		//凯撒加密密钥数组
	const char msg[] = "ABuio1987";					//明文字符串

	// Your Code
	cout << "Plaintext:" << msg << endl;
	const int keynum = sizeof(code) / sizeof(code[0]);
	int len = strlen(msg);
	char* caesarResult = new char[len + 1];
	CaesarEncrypt(caesarResult, msg, code, keynum);
	cout << "Step1 Ciphertext:" << caesarResult << endl;

	int transLen = strlen(caesarResult) * 3 + 1;  
	char* transResult = new char[transLen];   
	TransEncrypt(transResult, caesarResult);   
	cout << "Step2 Ciphertext:" << transResult << endl; 

	delete[] caesarResult;
	delete[] transResult;

	return 0;
}

/*
简答题：两重加密的密文动态数组内存空间大小是如何确定的？
答：第一重加密：密文长度与明文相同，因此内存空间大小为 strlen(msg) + 1（+1 用于存储字符串结束符 '\0'）。
第二重ASCII转换加密：每个明文字符转换为3位数字，因此内存空间大小为 strlen(第一重密文) * 3 + 1。
*/

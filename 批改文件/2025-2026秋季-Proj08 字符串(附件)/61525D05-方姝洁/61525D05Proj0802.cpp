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
	int i = 0;
	while(psourtext[i]!='\0') {
		char t = psourtext[i] + key[i%keynum];
		if (psourtext[i] >= 'A' && psourtext[i] <= 'Z') {
			if (t > 90) {
				t = t - 26;
			}
		}
		if (psourtext[i] >= 'a' && psourtext[i] <= 'z') {
			if (t > 122) {
				t = t - 26;
			}
		}
		if (psourtext[i] >= '0' && psourtext[i] <= '9') {
			if (t > 57) {
				t = t - 10;
			}
		}
		pdestext[i] = t;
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
	// Your Code
	int j = 0;
	while (psourtext[j] != '\0') {
		int n = int(psourtext[j]);
		pdestext[j * 3] = n / 100+'0';
		pdestext[j * 3+1] = (n / 10)%10+'0';
		pdestext[j * 3+2] = n %10+'0';
		++j;
	}
	pdestext[j * 3] = '\0';
}

int main()
{
	const int code[] = { 5, 9, 8, 4, 3, 2 };		//凯撒加密密钥数组
	const char msg[] = "ABuio1987";					//明文字符串
	int keynum = sizeof(code) / sizeof(code[0]);

	// Your Code
	int size1 = strlen(msg)+1;
	char* pdestext1 = new char[size1];
	CaesarEncrypt(pdestext1, msg, code, keynum);

	int size2 = strlen(pdestext1)*3 + 1;
	char* pdestext2 = new char[size2];
	TransEncrypt(pdestext2, pdestext1);

	cout << "Plaintext: " << msg << endl;
	cout << " Step1 Ciphertext: " << pdestext1 << endl;
	cout << " Step2 Ciphertext: " << pdestext2 << endl;

	delete[]pdestext1;
	delete[]pdestext2;
	return 0;
}

/*
简答题：两重加密的密文动态数组内存空间大小是如何确定的？
答：
分为两个数组，第一个和原数组一一对应，后一个由原数组每位*3再加上最后的\0

*/

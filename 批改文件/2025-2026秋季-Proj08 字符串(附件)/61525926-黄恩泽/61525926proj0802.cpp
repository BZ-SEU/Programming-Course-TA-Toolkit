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
	int n = strlen(psourtext);
	for (int i = 0; i < n; i++) {
		int t = i % keynum;
		if (*(psourtext + i) > 47 and *(psourtext + i) < 58) {
			*(pdestext + i) = (*(psourtext + i) + key[t] - 47) % 10 + 47;                //处理数字
		}
		else {
			if (*(psourtext + i) > 64 and *(psourtext + i) < 91) {
				*(pdestext + i) = (*(psourtext + i) + key[t] - 64) % 26 + 64;             //处理大写字母
			}
			else {
				if (*(psourtext + i) > 96 and *(psourtext + i) < 123) {
					*(pdestext + i) = (*(psourtext + i) + key[t] - 96) % 26 + 96;              //处理小写字母
				}
				else {
					cout << "字符串类型错误！";
					break;
				}
			}
		}

	}
}

/**
 * @brief              实现ASCII码转换加密算法
 * @param psourtext    待加密字符串
 * @param pdestest     密文字符串
**/
void TransEncrypt(char* pdestext, const char* psourtext) {
	for (int i = 0; i < strlen(psourtext); i++) {
		int a = *(psourtext + i);
		*(pdestext + 3 * i + 2) = a % 10 + '0';
		a = a / 10;
		*(pdestext + 3 * i + 1) = a % 10 + '0';
		a = a / 10;
		*(pdestext + 3 * i) = a % 10 + '0';
	}
}
int main() {

	const int code[] = { 5, 9, 8, 4, 3, 2 };		//凯撒加密密钥数组
	const char msg[] = "ABuio1987";					//明文字符串
	int len = sizeof(msg) - 1;
	char* step1 = new char[len + 1];
	char* step2 = new char[3 * len + 1];
	for (int i = 0; i < len + 1; i++)
		*(step1 + i) = 0;
	for (int i = 0; i < 3 * len + 1; i++)
		*(step2 + i) = 0;
	CaesarEncrypt(step1, msg, code, 6);
	TransEncrypt(step2, step1);



	cout << "Plaintext:" << msg << endl;
	cout << "Step1 Ciphertext:" << step1 << endl;
	cout << "Step2 Ciphertext:" << step2 << endl;

	delete[]step1;
	delete[]step2;

	return 0;
}

/*
简答题：两重加密的密文动态数组内存空间大小是如何确定的？
答：step1的长度与铭文字符串相等，对明文字符串取strlen即可；
    step2则由于step1中每个数都转为3位ASCII码（自动在前补0），故长度为3*len+1.


*/

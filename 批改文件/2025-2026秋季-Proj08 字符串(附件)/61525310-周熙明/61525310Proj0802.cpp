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
	int times = strlen(psourtext); int i = 0;
	while (i < times) {
		if (psourtext[i] > 47 && psourtext[i] < 58)
			pdestext[i] = char((psourtext[i] + key[i % keynum] - 48) % 10 + 48);
		else if (psourtext[i] > 64 && psourtext[i] < 91)
			pdestext[i] = char((psourtext[i] + key[i % keynum] - 65) % 26 + 65);
		else if (psourtext[i] > 96 && psourtext[i] < 123)
			pdestext[i] = char((psourtext[i] + key[i % keynum] - 97) % 26 + 97);
		else
			break;
		i++;
	}
	if (i != times) {
		cout << "ERROR!Illigal character!";
		pdestext[i] = '\0';
	}
	else
		pdestext[i] = '\0';
}

/**
 * @brief              实现ASCII码转换加密算法
 * @param psourtext    待加密字符串
 * @param pdestest     密文字符串
**/
void TransEncrypt(char* pdestext, const char* psourtext)
{
	int times = strlen(psourtext); int a, b, c; int i = 0;
	while (i < times) {
		a = (int)psourtext[i] / 100;         pdestext[3 * i] = char(a + 48);
		b = (int)psourtext[i] / 10 - 10 * a; pdestext[3 * i + 1] = char(b + 48);
		c = (int)psourtext[i] % 10;          pdestext[3 * i + 2] = char(c + 48);
		i++;
	}
	pdestext[3 * i] = '\0';
}

int main()
{	
	const int code[] = {5, 9, 8, 4, 3, 2};		//凯撒加密密钥数组
	const char msg[] = "ABuio1987";					//明文字符串
	
	int len = strlen(msg);
	char* himizu1 = new char[len + 1];
	char* himizu2 = new char[len * 3 + 1];
	
	CaesarEncrypt(himizu1, msg, code, 6);
	TransEncrypt(himizu2,himizu1);
	
	cout << "Plaintext: " << msg << endl
		<< "Step1 Ciphertext: " << himizu1 << endl
		<<"Step2 Ciphertext: " << himizu2;
	
	return 0;
}

/*
简答题：两重加密的密文动态数组内存空间大小是如何确定的？
答：
长度查询函数，确定凯撒加密长度，ASCLL转码注意将长度扩大三倍
同时应留下一个空位附\0
*/

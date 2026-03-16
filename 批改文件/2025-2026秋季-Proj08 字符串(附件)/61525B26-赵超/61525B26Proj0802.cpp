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
	// Your Code
	int len = strlen(psourtext);
	for (int i = 0; i < len; i++)
	{
		int count = i % keynum;
		char original = psourtext[i];
		pdestext[i] = psourtext[i] + key[count];
		if (original >= '0' && original <= '9')
		{
			while (pdestext[i] > '9')
			{
				pdestext[i] -= 10;  // 数字循环
			}
		}
		else if (original >= 'A' && original <= 'Z')
		{
			while (pdestext[i] > 'Z')
			{
				pdestext[i] -= 26;  // 大写字母循环
			}
		}
		else if (original >= 'a' && original <= 'z')
		{
			while (pdestext[i] > 'z')
			{
				pdestext[i] -= 26;  // 小写字母循环
			}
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
	for (int i = 0; i < len; i++)
	{
		char temp = psourtext[i];
		pdestext[3 * i + 2] = temp % 10+'\0';		//? '\0' 与 '0' 不同
		temp /= 10;
		pdestext[3 * i + 1] = temp % 10 + '\0';
		temp /= 10;
		pdestext[3 * i] = temp % 10 + '\0';
	}
	pdestext[3 * len] = '\0';
}

int main()
{
	const int code[] = { 5, 9, 8, 4, 3, 2 };		//凯撒加密密钥数组
	const char msg[] = "ABuio1987";					//明文字符串

	// Your Code
	cout << "Plaintext:" << msg << endl;
	int length = strlen(msg);
	char* step1 = new char[length+1];
	char* step2 = new char[3 * length+1];
	CaesarEncrypt(step1, msg, code, 6);
	cout << "Step1 ciphertext:" << step1 << endl;
	TransEncrypt(step2, step1);
	cout << "Step2 ciphertext:" << step2 << endl;
	delete[] step1;
	delete[] step2;
	return 0;
}

/*
简答题：两重加密的密文动态数组内存空间大小是如何确定的？
答：
step1的大小与msg大小相等，加一是\0
step2的大小与3*msg大小相等，加一是\0
*/

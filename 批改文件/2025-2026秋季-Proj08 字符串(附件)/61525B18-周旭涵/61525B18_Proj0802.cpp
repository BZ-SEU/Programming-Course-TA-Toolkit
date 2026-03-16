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
	int k = 0;
	int n = strlen(psourtext);
    for (int i = 0; i < n; i++)
	{
		if (psourtext[i] <= 57 && psourtext[i] >= 48)//数字
		{
			char temp = psourtext[i] + key[k];
			if (temp > 57)
				pdestext[i] = 48 + temp - 57-1;
			else
				pdestext[i] = temp;
		}
		else if (psourtext[i] <= 90 && psourtext[i] >= 65)//大写字母
		{
			char temp = psourtext[i] + key[k];
			if (temp > 90)
				pdestext[i] = 65 + temp - 90-1;
			else
				pdestext[i] = temp;
		}
		else if (psourtext[i] <= 122 && psourtext[i] >= 97)//小写字母
		{
			char temp = psourtext[i] + key[k];
			if (temp > 122)
				pdestext[i] = 97 + temp - 122-1;
			else
				pdestext[i] = temp;
		}
		else
			cout << "出现奇奇怪怪的符号，怎么回事？Look in my eyes!" << endl;
		k++;
		if (k >= keynum)
		{
			k -= keynum;
		}
		pdestext[n] = '\0';
	}
}

/**
 * @brief              实现ASCII码转换加密算法
 * @param psourtext    待加密字符串
 * @param pdestest     密文字符串
**/
void TransEncrypt(char* pdestext, const char* psourtext)
{
	int n = strlen(psourtext);
	for (int i = 0; i < n; i++)
	{
		unsigned int n = psourtext[i];
		pdestext[3*i] = n/100+'0';
		pdestext[3 * i + 1] = n / 10 % 10+'0';
		pdestext[3 * i + 2] = n % 10+'0';
	}
	pdestext[3 * n] = '\0';
}

int main()
{
	const int code[] = { 5, 9, 8, 4, 3, 2 };		//凯撒加密密钥数组
	const char msg[] = "ABuio1987";					//明文字符串
	char* pdestext1 = new char[strlen(msg)+1];
	char* pdestext2 = new char[strlen(msg) * 3+1];
	CaesarEncrypt(pdestext1, msg, code, 6);
	TransEncrypt(pdestext2, pdestext1);
	cout << "Plaintext:" << msg << endl;
	cout << "Step Ciphertext:" << pdestext1 << endl;
	cout << "Step Ciphertext:" << pdestext2 << endl;
	delete[]pdestext1;
	delete[]pdestext2;

	return 0;
}

/*
简答题：两重加密的密文动态数组内存空间大小是如何确定的？
答：


*/

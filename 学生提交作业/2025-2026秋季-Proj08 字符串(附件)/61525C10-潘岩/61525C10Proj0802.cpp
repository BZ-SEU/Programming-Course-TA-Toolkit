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
	int cnt = 0;
	int len = strlen(psourtext);
	for (int i = 0; i < len; i++)
	{
		char ch = psourtext[i];  //循环对每个字符处理
		if (ch >= 'a' && ch <= 'z')  //小写以及大写 采用模运算实现循环
		{
			ch = ((ch + key[cnt % keynum] - 'a') % 26) + 'a';
			pdestext[i] = ch;
			cnt++;
		}
		else if (ch >= 'A' && ch <= 'Z')
		{
			ch = ((ch + key[cnt % keynum] - 'A') % 26) + 'A';
			pdestext[i] = ch;
			cnt++;
		}
		else if (ch >= '0' && ch <= '9') //处理数字
		{
			ch = ((ch + key[cnt % keynum] - '0') % 10) + '0';
			pdestext[i] = ch;
			cnt++;
		}
		else pdestext[i] = ch; //其他不处理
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
	int pos = 0;
	int len = strlen(psourtext);
	for (int i = 0; i < len; i++)
	{
		int h = int(psourtext[i]);
		int a = h / 100, b = h / 10 % 10, c = h % 10; //拆分ASC码
		pdestext[pos++] = '0' + a;   //添加入结果字符串中
		pdestext[pos++] = '0' + b;
		pdestext[pos++] = '0' + c;
	}
	pdestext[pos] = '\0';
}
int main()
{
	const int code[] = { 5, 9, 8, 4, 3, 2 };		//凯撒加密密钥数组
	const char msg[] = "ABuio1987";					//明文字符串
	int len = strlen(msg);
	cout << "Plaintext:" << msg << endl;
	char* result1 = new char[len + 1];  //大小与原字符串一致
	CaesarEncrypt(result1, msg, code, 6);
	cout << "Step1 Ciphertext:" << result1 << endl;
	char* result2 = new char[len * 3 + 1]; //大小为原字符串的三倍
	TransEncrypt(result2, result1);
	cout << "Step2 Ciphertext:" << result2 << endl;

	delete[] result1;
	delete[] result2;
	return 0;
}
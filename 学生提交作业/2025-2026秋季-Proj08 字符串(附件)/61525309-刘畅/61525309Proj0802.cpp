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
    int key1 = 0;
    while (psourtext[i] != '\0') {
        char ch = psourtext[i];
        int shift = key[key1 % keynum];  // 循环使用密钥
        if (isupper(ch)) {  // 大写字母
            pdestext[i] = (ch - 'A' + shift) % 26 + 'A';
        }
        else if (islower(ch)) {  // 小写字母
            pdestext[i] = (ch - 'a' + shift) % 26 + 'a';
        }
        else if (isdigit(ch)) {  // 数字
            pdestext[i] = (ch - '0' + shift) % 10 + '0';
        }
        else {  // 其他字符保持不变
            pdestext[i] = ch;
        }
        i++;
        key1++;  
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
    int i = 0;
    int sum = 0;
    while (psourtext[i] != '\0')
    {
        int digit = (unsigned char)psourtext[i];  // 修正1

        if (digit < 10)
        {
            pdestext[i * 3] = '0';
            pdestext[i * 3 + 1] = '0';
            pdestext[i * 3 + 2] = digit + '0';  // 修正2：加'0'
        }
        else if (digit < 100)
        {
            pdestext[i * 3] = '0';
            pdestext[i * 3 + 1] = (digit / 10) + '0';  // 修正2
            pdestext[i * 3 + 2] = (digit % 10) + '0';  // 修正2
        }
        else
        {
            pdestext[i * 3] = (digit / 100) + '0';  // 修正3
            pdestext[i * 3 + 1] = ((digit / 10) % 10) + '0';  // 修正2
            pdestext[i * 3 + 2] = (digit % 10) + '0';  // 修正2
        }
        i++;
    }
}

int main()
{
	const int code[] = { 5, 9, 8, 4, 3, 2 };		//凯撒加密密钥数组
	const char msg[] = "ABuio1987";					//明文字符串
    cout << "Plaintext" << msg << endl;
	// Your Code
    int m = strlen(msg);
    char* pdestext = new char[m+1]();
    CaesarEncrypt(pdestext, msg, code, 6);
    cout << "Step1 Ciphertext:" << pdestext << endl;
    char* arr = new char[3*strlen(pdestext)+1]();
    TransEncrypt(arr, pdestext);
    cout << "Step2 Ciphertext:" << arr << endl;
    delete[]pdestext;
    delete[]arr;
	return 0;
}

/*
简答题：两重加密的密文动态数组内存空间大小是如何确定的？
答：
明文字符串的长度的三倍即为该长度

*/
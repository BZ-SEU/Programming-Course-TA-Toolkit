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
    int len = strlen(psourtext);
    for (int i = 0; i < len; ++i)
    {
        char ch = psourtext[i];
        int k = key[i % keynum]; // 循环使用密钥

        if (isupper(ch))
        {
            ch = (ch - 'A' + k) % 26;
            if (ch < 0) ch += 26;
            pdestext[i] = ch + 'A';
        }
        else if (islower(ch))
        {
            ch = (ch - 'a' + k) % 26;
            if (ch < 0) ch += 26;
            pdestext[i] = ch + 'a';
        }
        else if (isdigit(ch))
        {
            ch = (ch - '0' + k) % 10;
            if (ch < 0) ch += 10;
            pdestext[i] = ch + '0';
        }
        else
        {
            pdestext[i] = ch; // 其他字符不变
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
    int idx = 0;
    for (int i = 0; psourtext[i] != '\0'; ++i)
    {
        int ascii = (int)(unsigned char)psourtext[i];
        // 转换为3位数字字符串
        pdestext[idx++] = '0' + ascii / 100;
        pdestext[idx++] = '0' + (ascii / 10) % 10;
        pdestext[idx++] = '0' + ascii % 10;
    }
    pdestext[idx] = '\0';
}

int main()
{
	const int code[] = { 5, 9, 8, 4, 3, 2 };		//凯撒加密密钥数组
	const char msg[] = "ABuio1987";					//明文字符串

    // Step 1: 凯撒加密
    int len = strlen(msg);
    char* step1 = new char[len + 1];
    CaesarEncrypt(step1, msg, code, sizeof(code) / sizeof(code[0]));

    // Step 2: ASCII转换加密
    // 每个字符转换为3位数字，所以长度是 len * 3 + 1
    char* step2 = new char[len * 3 + 1];
    TransEncrypt(step2, step1);

    // 输出结果
    cout << "Plaintext: " << msg << endl;
    cout << "Step1 Ciphertext: " << step1 << endl;
    cout << "Step2 Ciphertext: " << step2 << endl;

    // 释放内存
    delete[] step1;
    delete[] step2;


	return 0;
}

/*
简答题：两重加密的密文动态数组内存空间大小是如何确定的？
答：
1. 凯撒加密后的密文长度与原始明文长度相同，因此分配内存大小为：strlen(明文) + 1。
2. ASCII转换加密是将每个字符转换为3位十进制ASCII码字符串，因此最终密文长度为原始长度 * 3 + 1。
3. 动态数组通过new分配，使用完后用delete 释放。

*/

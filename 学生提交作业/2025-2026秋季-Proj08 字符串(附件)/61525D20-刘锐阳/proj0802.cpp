//字符串明文两重加密及测试

#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<cstring>
using namespace std;

/**
 * @brief            实现凯撒密码加密算法
 * @param pdestext   密文字符串
 * @param psourtext  待加密字符串
 * @param key        加密密钥
 * @param keynum     密钥个数
**/
void CaesarEncrypt(char* pdestext, const char* psourtext, const int* key, int keynum)
{
    int len = strlen(psourtext);
    for (int i = 0; i < len; i++) {
        char ch = psourtext[i];
        int offset = key[i % keynum];

        if (ch >= 'A' && ch <= 'Z') {
            pdestext[i] = 'A' + (ch - 'A' + offset) % 26;
        }
        else if (ch >= 'a' && ch <= 'z') {
            pdestext[i] = 'a' + (ch - 'a' + offset) % 26;
        }
        else if (ch >= '0' && ch <= '9') {
            pdestext[i] = '0' + (ch - '0' + offset) % 10;
        }
        else {
            pdestext[i] = ch;
        }
    }
    pdestext[len] = '\0';
}

/**
 * @brief              实现ASCII码转换加密算法
 * @param pdestext     密文字符串
 * @param psourtext    待加密字符串
**/
void TransEncrypt(char* pdestext, const char* psourtext)
{
    int len = strlen(psourtext);
    int pos = 0;

    for (int i = 0; i < len; i++) {
        char ch = psourtext[i];
        int ascii = (int)ch;

        if (ascii < 10) {
            pdestext[pos++] = '0';
            pdestext[pos++] = '0';
            pdestext[pos++] = ascii + '0';
        }
        else if (ascii < 100) {
            pdestext[pos++] = '0';
            pdestext[pos++] = (ascii / 10) + '0';
            pdestext[pos++] = (ascii % 10) + '0';
        }
        else {
            pdestext[pos++] = (ascii / 100) + '0';
            pdestext[pos++] = ((ascii / 10) % 10) + '0';
            pdestext[pos++] = (ascii % 10) + '0';
        }
    }
    pdestext[pos] = '\0';
}

int main()
{
    const int code[] = { 5, 9, 8, 4, 3, 2 };
    const char msg[] = "ABuio1987";
    int keynum = sizeof(code) / sizeof(code[0]);

    cout << "Plaintext: " << msg << endl;

    int msg_len = strlen(msg);
    char* caesar_cipher = new char[msg_len + 1];
    CaesarEncrypt(caesar_cipher, msg, code, keynum);
    cout << "Step1 Ciphertext: " << caesar_cipher << endl;

    char* final_cipher = new char[msg_len * 3 + 1];
    TransEncrypt(final_cipher, caesar_cipher);
    cout << "Step2 Ciphertext: " << final_cipher << endl;

    
    delete[] caesar_cipher;
    delete[] final_cipher;

    return 0;
}

/*
简答题：两重加密的密文动态数组内存空间大小是如何确定的？
答：
对于凯撒密文数组，它的长度是原数组长度+1；
对于二次加密数组，它的长度是原数组长度*3+1
因为凯撒密文中，一个原字符对应一个新字符
而二次加密数组中，每个字符都被改成一个三位数码
*/
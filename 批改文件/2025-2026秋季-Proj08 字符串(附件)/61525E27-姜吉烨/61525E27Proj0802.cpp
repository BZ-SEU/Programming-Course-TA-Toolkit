//字符串明文两重加密及测试
#include<iomanip>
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
        int current_key = key[i % keynum];

        if (ch >= 'A' && ch <= 'Z') {
            pdestext[i] = (ch - 'A' + current_key) % 26 + 'A';
        }
        else if (ch >= 'a' && ch <= 'z') {
            pdestext[i] = (ch - 'a' + current_key) % 26 + 'a';
        }
        else if (ch >= '0' && ch <= '9') {
            pdestext[i] = (ch - '0' + current_key) % 10 + '0';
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
    int pos = 0;

    for (int i = 0; i < len; i++) {
        int ascii_value = (int)psourtext[i];
        int hundreds = ascii_value / 100;
        int tens = (ascii_value % 100) / 10;
        int ones = ascii_value % 10;

        pdestext[pos++] = '0' + hundreds;
        pdestext[pos++] = '0' + tens;
        pdestext[pos++] = '0' + ones;
    }
    pdestext[pos] = '\0';
}

int main()
{	
	const int code[] = { 5, 9, 8, 4, 3, 2 };		
	const char msg[] = "ABuio1987";					
	
	// Your Code
    int msg_len = strlen(msg);
    char* step1_result = new char[msg_len + 1];

    CaesarEncrypt(step1_result, msg, code, sizeof(code) / sizeof(code[0]));

    char* step2_result = new char[msg_len * 3 + 1];

    TransEncrypt(step2_result, step1_result);

    cout << "Plaintext：" << msg << endl;
    cout << "Step1 Ciphertext：" << step1_result << endl;
    cout << "Step2 Ciphertext：" << step2_result << endl;
    delete[] step1_result;
    delete[] step2_result;



	return 0;
}

/*
简答题：两重加密的密文动态数组内存空间大小是如何确定的？
答：
凯撒加密的内存空间大小与明文的相同，+1是为了储存最后字符串的结束符；
ascall码转换加密的空间储存大小是由于明文中的每一个字符都需要转换为三位数的ascall码，所以用了明文长度
的三倍，并且最后一位依旧用来储存字符串的结束符
*/

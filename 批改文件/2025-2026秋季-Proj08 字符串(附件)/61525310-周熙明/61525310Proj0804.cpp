//字符串明文两重加密及测试
#define _CRT_SECURE_NO_WARNINGS 
#include<iostream>      
#include<string>        

using namespace std;

/**
 * @brief            实现凯撒密码加密算法
 * @param psourtext  待加密字符串
 * @param key        加密密钥
 * @param keynum     密钥个数
 * @param pdestext   密文字符串
**/
void CaesarEncrypt(string& pdestext, const string& psourtext, const int* key, int keynum)
{
    int times = psourtext.length(); 
    int i = 0;
    pdestext.clear();  

    while (i < times) {
        if (psourtext[i] > 47 && psourtext[i] < 58)
            pdestext.push_back(char((psourtext[i] + key[i % keynum] - 48) % 10 + 48));
        else if (psourtext[i] > 64 && psourtext[i] < 91)
            pdestext.push_back(char((psourtext[i] + key[i % keynum] - 65) % 26 + 65));
        else if (psourtext[i] > 96 && psourtext[i] < 123)
            pdestext.push_back(char((psourtext[i] + key[i % keynum] - 97) % 26 + 97));
        else
            break;
        i++;
    }
    if (i != times) {
        cout << "ERROR!Illegal character!";
    }
}

/**
 * @brief              实现ASCII码转换加密算法
 * @param psourtext    待加密字符串
 * @param pdestext     密文字符串
**/
void TransEncrypt(string& pdestext, const string& psourtext)
{
    int times = psourtext.length();  
    int a, b, c;
    int i = 0;
    pdestext.clear();  

    while (i < times) {
        a = (int)psourtext[i] / 100;
        pdestext.push_back(char(a + 48));

        b = (int)psourtext[i] / 10 - 10 * a;
        pdestext.push_back(char(b + 48));

        c = (int)psourtext[i] % 10;
        pdestext.push_back(char(c + 48));
        i++;
    }
}

int main()
{
    const int code[] = { 5, 9, 8, -4, 3, 2 };  //凯撒加密密钥数组
    const string msg = "ABuio1987";            //明文字符串

    string himizu1;  
    string himizu2;  

    CaesarEncrypt(himizu1, msg, code, 6);
    TransEncrypt(himizu2, himizu1);

    cout << "Plaintext: " << msg << endl
        << "Step1 Ciphertext: " << himizu1 << endl
        << "Step2 Ciphertext: " << himizu2;

    return 0;
}
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <cstdlib>
using namespace std;

// 凯撒密码加密单个字符
char CaesarEncrypt(char ch, int key) {
    if (isupper(ch)) { // 大写字母
        return (ch - 'A' + key) % 26 + 'A';
    }
    else if (islower(ch)) { // 小写字母
        return (ch - 'a' + key) % 26 + 'a';
    }
    else if (isdigit(ch)) { // 数字
        return (ch - '0' + key) % 10 + '0';
    }
    else { // 非字母数字，直接返回
        return ch;
    }
}

// ASCII转换加密单个字符，返回3位字符串
void TransEncrypt(char ch, char* res) {
    int ascii = (unsigned char)ch;
    sprintf(res, "%03d", ascii); // 格式化输出为3位，不足补0
}

int main() {
    char plaintext[] = "ABuio1987";
    int keys[] = { 5, 8, 4, 3, 2 };
    int keyLen = sizeof(keys) / sizeof(int);
    int plainLen = strlen(plaintext);

    // 第一步：凯撒密码
    char* step1Cipher = new char[plainLen + 1]; // 动态数组存储中间密文
    for (int i = 0; i < plainLen; i++) {
        int key = keys[i % keyLen]; // 循环使用密钥
        step1Cipher[i] = CaesarEncrypt(plaintext[i], key);
    }
    step1Cipher[plainLen] = '\0';

    // 第二步：ASCII转换加密
    int finalLen = 3 * plainLen;
    char* step2Cipher = new char[finalLen + 1]; // 动态数组存储最终密文
    step2Cipher[0] = '\0';
    char temp[4]; // 存储单个字符的3位ASCII串
    for (int i = 0; i < plainLen; i++) {
        TransEncrypt(step1Cipher[i], temp);
        strcat(step2Cipher, temp); // 拼接最终密文
    }

    // 输出结果
    cout << "Plaintext: " << plaintext << endl;
    cout << "Step1 Ciphertext: " << step1Cipher << endl;
    cout << "Step2 Ciphertext: " << step2Cipher << endl;

    // 释放动态内存
    delete[] step1Cipher;
    delete[] step2Cipher;

    /*
    1. 凯撒加密的中间密文数组：长度为明文长度+1（存储结束符'\0'），因为每个明文字符对应一个中间密文字符。
    2. ASCII转换的最终密文数组：长度为3*明文长度+1，因为每个中间密文字符转为3位ASCII字符串，需额外存储结束符。
    */
    return 0;
}

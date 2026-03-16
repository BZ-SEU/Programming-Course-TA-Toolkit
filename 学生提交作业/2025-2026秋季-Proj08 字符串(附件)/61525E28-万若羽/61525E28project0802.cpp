#define _CRT_SECURE_NO_WARNINGS
#include <cstdio>
#include <cstring>
#include <cstdlib>

// 凯撒密码加密函数
// 参数：明文、明文长度、密钥数组、密钥长度
char* CaesarEncrypt(const char* plaintext, int len, const int* keys, int keyLen) {
    // 动态分配中间密文空间，长度为len+1（含结束符）
    char* step1Cipher = (char*)malloc((len + 1) * sizeof(char));
    if (step1Cipher == NULL) {
        printf("内存分配失败！\n");
        exit(1);
    }

    for (int i = 0; i < len; i++) {
        char c = plaintext[i];
        int key = keys[i % keyLen]; // 循环使用密钥数组

        // 大写字母处理
        if (c >= 'A' && c <= 'Z') {
            c = (c - 'A' + key) % 26;
            if (c < 0) c += 26; // 处理密钥为负的情况
            c += 'A';
        }
        // 小写字母处理
        else if (c >= 'a' && c <= 'z') {
            c = (c - 'a' + key) % 26;
            if (c < 0) c += 26;
            c += 'a';
        }
        // 数字处理
        else if (c >= '0' && c <= '9') {
            c = (c - '0' + key) % 10;
            if (c < 0) c += 10;
            c += '0';
        }
        // 非字母数字保持不变
        step1Cipher[i] = c;
    }
    step1Cipher[len] = '\0'; // 字符串结束符
    return step1Cipher;
}

// ASCII码转换加密函数
// 参数：凯撒加密后的中间密文、密文长度
char* TransEncrypt(const char* step1Cipher, int len) {
    /*
    双重加密的密文动态数组内存空间大小确定方式：
    每个字符的ASCII码转换为3位十进制字符串（不足补0），因此总长度为 3*len（存储数字） + 1（结束符）。
    例如明文长度为n，转换后需要3n个字符存数字，再加1个'\0'，故分配3*len +1 字节。
    */
    int resultLen = 3 * len;
    char* step2Cipher = (char*)malloc((resultLen + 1) * sizeof(char));
    if (step2Cipher == NULL) {
        printf("内存分配失败！\n");
        exit(1);
    }

    int index = 0;
    for (int i = 0; i < len; i++) {
        int ascii = (unsigned char)step1Cipher[i]; // 避免ASCII为负的情况
        sprintf(step2Cipher + index, "%03d", ascii); // 格式化输出3位，不足补0
        index += 3;
    }
    step2Cipher[resultLen] = '\0';
    return step2Cipher;
}

int main() {
    // 题目指定的明文和密钥
    const char* plaintext = "ABuio1987";
    const int keys[] = { 5, 9, 8, 4, 3, 2 };
    int keyLen = sizeof(keys) / sizeof(keys[0]);
    int plainLen = strlen(plaintext);

    // 第一步：凯撒密码加密
    char* step1Cipher = CaesarEncrypt(plaintext, plainLen, keys, keyLen);
    // 第二步：ASCII转换加密
    char* step2Cipher = TransEncrypt(step1Cipher, plainLen);

    // 按题目格式输出结果
    printf("Plaintext: %s\n", plaintext);
    printf("Step1 Ciphertext: %s\n", step1Cipher);
    printf("Step2 Ciphertext: %s\n", step2Cipher);

    // 释放动态分配的内存
    free(step1Cipher);
    free(step2Cipher);
    step1Cipher = NULL;
    step2Cipher = NULL;

    return 0;
}
#include <iostream>
#include <cstring>
#include <cstdlib>

using namespace std;

// 凯撒密码加密单个字符
char CaesarEncrypt(char ch, int key) {
    if (isupper(ch)) {
        // 大写字母
        return 'A' + (ch - 'A' + key + 26) % 26;
    }
    else if (islower(ch)) {
        // 小写字母
        return 'a' + (ch - 'a' + key + 26) % 26;
    }
    else if (isdigit(ch)) {
        // 数字
        return '0' + (ch - '0' + key + 10) % 10;
    }
    return ch;  // 非字母数字保持不变
}

// ASCII转换加密
void TransEncrypt(char ch, char* result) {
    int ascii = (int)ch;
    // 转换为三位数字字符串，不足前面补0
    sprintf(result, "%03d", ascii);
}

int main() {
    char plaintext[] = "ABuio1987";
    int key[] = { 5, 9, 8, 4, 3, 2 };
    int keyLength = 6;

    cout << "Plaintext: " << plaintext << endl;

    // 第一步：凯撒密码加密
    char step1Cipher[100] = { 0 };  // 中间密文
    char step2Cipher[400] = { 0 };  // 最终密文

    int len = strlen(plaintext);

    // 凯撒加密
    for (int i = 0; i < len; i++) {
        int currentKey = key[i % keyLength];
        step1Cipher[i] = CaesarEncrypt(plaintext[i], currentKey);
    }
    step1Cipher[len] = '\0';
    cout << "Step1 Ciphertext: " << step1Cipher << endl;

    // 第二步：ASCII转换加密
    for (int i = 0; i < len; i++) {
        char asciiStr[4];
        TransEncrypt(step1Cipher[i], asciiStr);
        strcat(step2Cipher, asciiStr);
    }
    cout << "Step2 Ciphertext: " << step2Cipher << endl;

    /* 回答动态数组内存空间确定方式：
     对于凯撒加密步骤，需要存储每个加密后的字符，所以分配的长度是明文字符串长度+1
     对于ASCII转换加密步骤，每个字符转换为3位数字，所以需要分配的空间是：
     明文字符串长度 × 3 + 1

     */

    return 0;
}
#include<iostream>
#include<cstring>

using namespace std;

//判断是否为字母
bool isAlpha(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

//判断是否为大写字母
bool isUpperAlpha(char ch) {
    return (ch >= 'A' && ch <= 'Z');
}

//判断是否为数字
bool isNum(char ch) {
    return (ch >= '0' && ch <= '9');
}

//将整数转为3位补零数字字符串
void intTo3DigitStr(int num, char* str) {
    // 初始化缓冲区为"000\0"，保证前导零补全
    str[0] = '0';
    str[1] = '0';
    str[2] = '0';
    str[3] = '\0';

    //手动提取百位、十位、个位并转换为字符
    int hundreds = num / 100;
    int tens = (num % 100) / 10;
    int units = num % 10;

    if (hundreds > 0) str[0] = hundreds + '0';
    if (tens > 0 || hundreds > 0) str[1] = tens + '0';
    str[2] = units + '0';
}

/**
 * @brief            实现凯撒密码加密算法
 * @param psourtext  待加密字符串
 * @param key        加密密钥
 * @param keynum     密钥个数
 * @param pdestext   密文字符串
**/
void CaesarEncrypt(char* pdestext, const char* psourtext, const int* key, int keynum)
{
    if (pdestext == nullptr || psourtext == nullptr || key == nullptr || keynum <= 0) {
        return; //防空指针和无效参数
    }

    int i = 0;
    //遍历明文字符串，直到结束符'\0'
    while (psourtext[i] != '\0') {
        char ch = psourtext[i];
        int currentKey = key[i % keynum]; // 循环使用密钥

        //处理字母
        if (isAlpha(ch)) {
            char base = isUpperAlpha(ch) ? 'A' : 'a';
            // 处理密钥为负数或超出26的情况，保证加密结果合法
            pdestext[i] = (ch - base + currentKey % 26 + 26) % 26 + base;
        }
        //处理数字
        else if (isNum(ch)) {
            // 处理密钥为负数或超出10的情况，保证加密结果合法
            pdestext[i] = (ch - '0' + currentKey % 10 + 10) % 10 + '0';
        }
        //非字母数字字符保持不变
        else {
            pdestext[i] = ch;
        }
        i++;
    }
    pdestext[i] = '\0'; //给密文字符串添加结束符
}

/**
 * @brief              实现ASCII码转换加密算法
 * @param psourtext    待加密字符串（凯撒加密后的密文）
 * @param pdestest     密文字符串（最终两重加密结果）
**/
void TransEncrypt(char* pdestext, const char* psourtext)
{
    if (pdestext == nullptr || psourtext == nullptr) {
        return; // 防空指针
    }

    int srcIndex = 0;  //待加密字符串索引
    int destIndex = 0; //最终密文字符串索引
    char temp[4] = { 0 }; //存储3位补零数字字符串（3位+结束符）

    //遍历凯撒加密后的密文字符串
    while (psourtext[srcIndex] != '\0') {
        //获取当前字符的ASCII值（转为unsigned int避免负数异常）
        unsigned int asciiValue = static_cast<unsigned int>(psourtext[srcIndex]);
        //转为3位补零数字字符串
        intTo3DigitStr(static_cast<int>(asciiValue), temp);
        //复制到最终密文缓冲区，每个字符对应3位数字
        for (int j = 0; j < 3; j++) {
            pdestext[destIndex++] = temp[j];
        }
        srcIndex++;
    }
    pdestext[destIndex] = '\0';//给最终密文字符串添加结束符
}

int main()
{
    const int code[] = { 5, 9, 8, 4, 3, 2 };//凯撒加密密钥数组
    const char msg[] = "ABuio1987";//明文字符串

    //步骤1：计算密钥个数和明文字符串长度
    int keynum = sizeof(code) / sizeof(code[0]);
    int msgLen = strlen(msg);

    //步骤2：定义缓冲区存储凯撒加密后的密文（与明文长度一致）
    char caesarCipher[100] = { 0 }; // 初始化避免垃圾值，大小足够容纳msg
    CaesarEncrypt(caesarCipher, msg, code, keynum);

    //步骤3：定义缓冲区存储最终两重加密密文（每个字符对应3位数字，+1存结束符）
    char finalCipher[300] = { 0 }; // 100*3=300，满足msgLen*3的需求
    TransEncrypt(finalCipher, caesarCipher);

    //步骤4：输出测试结果
    cout << "Plaintext：" << msg << endl;
    cout << "Step1 Ciphertext：" << caesarCipher << endl;
    cout << "Step2 Ciphertext：" << finalCipher << endl;

    return 0;
}

/*
简答题：两重加密的密文动态数组内存空间大小是如何确定的？
答：
1.  第一重凯撒加密为「一对一」字符加密，加密后的密文长度与明文字符串长度完全一致，无字符数量增减；
2.  第二重ASCII码转换加密为「一对三」字符转换，即凯撒加密后的每个字符，都会被转换为3位补零的数字字符串（对应其ASCII值）；
3.  动态数组需容纳所有转换后的数字字符，同时预留1个字节存储C语言字符串结束符'\0'，因此内存空间大小确定为：
    明文字符串长度（=凯撒加密后密文长度）× 3 + 1；
4.  若采用动态内存分配（如new/malloc），可先通过strlen获取明文字符串长度，再按上述公式计算所需空间，既保证足够存储密文，又不会造成内存浪费和缓冲区溢出。
*/
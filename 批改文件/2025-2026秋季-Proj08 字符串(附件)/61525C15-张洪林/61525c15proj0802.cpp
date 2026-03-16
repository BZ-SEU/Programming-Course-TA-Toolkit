//字符串明文两重加密及测试
#include<iostream>      
#include<cstring>  // 用于 strlen 函数（基础语法常用）
using namespace std;

/**
 * @brief            实现凯撒密码加密算法
 * @param psourtext  待加密字符串
 * @param key        加密密钥数组
 * @param keynum     密钥个数
 * @param pdestext   密文字符串（存储中间密文）
**/
void CaesarEncrypt(char* pdestext, const char* psourtext, const int* key, int keynum)
{
    // 遍历明文字符串，逐个加密
    for (int i = 0; psourtext[i] != '\0'; i++)
    {
        char c = psourtext[i];
        // 1. 确定当前使用的密钥（循环使用密钥数组）
        int currentKey = key[i % keynum];  // i%keynum 实现密钥循环

        // 2. 区分字符类型：大写字母、小写字母、数字，分别处理
        if (c >= 'A' && c <= 'Z')  // 大写字母：A-Z(65-90)，循环范围26
        {
            // 偏移后计算：(原位置 - 'A' + 密钥) % 26 + 'A'，确保仍为大写
            pdestext[i] = (c - 'A' + currentKey) % 26 + 'A';
        }
        else if (c >= 'a' && c <= 'z')  // 小写字母：a-z(97-122)，循环范围26
        {
            pdestext[i] = (c - 'a' + currentKey) % 26 + 'a';
        }
        else if (c >= '0' && c <= '9')  // 数字：0-9(48-57)，循环范围10
        {
            pdestext[i] = (c - '0' + currentKey) % 10 + '0';
        }
        else  // 若有其他字符（题目未提及，暂保持不变）
        {
            pdestext[i] = c;
        }
    }
    // 手动添加字符串结束符（避免乱码）
    pdestext[strlen(psourtext)] = '\0';
}

/**
 * @brief              实现ASCII码转换加密算法
 * @param psourtext    待加密字符串（中间密文）
 * @param pdestext     密文字符串（存储最终密文）
**/
void TransEncrypt(char* pdestext, const char* psourtext)
{
    int destIndex = 0;  // 最终密文的下标计数器
    // 遍历中间密文，逐个字符转换为3位ASCII字符串
    for (int i = 0; psourtext[i] != '\0'; i++)
    {
        unsigned char c = psourtext[i];  // 用unsigned确保ASCII码为正（0-255）
        // 按“不足三位补0”规则，将ASCII码拆分为3个字符（百位、十位、个位）
        // 百位：ASCII码 / 100（如65→0，122→1）
        pdestext[destIndex++] = (c / 100) + '0';
        // 十位：(ASCII码 % 100) / 10（如65→6，122→2）
        pdestext[destIndex++] = ((c % 100) / 10) + '0';
        // 个位：ASCII码 % 10（如65→5，122→2）
        pdestext[destIndex++] = (c % 10) + '0';
    }
    // 手动添加最终密文的字符串结束符
    pdestext[destIndex] = '\0';
}

int main()
{
    const int code[] = { 5, 9, 8, 4, 3, 2 };		//凯撒加密密钥数组
    const char msg[] = "ABuio1987";					//明文字符串

    // 1. 计算各字符串长度（基础语法：用strlen获取）
    int msgLen = strlen(msg);                 
    int keyNum = sizeof(code) / sizeof(code[0]);

    // 2. 动态分配内存（基础语法：new[]，避免内存浪费）
    // 中间密文长度 = 明文长度（每个字符加密后仍为1个字符）
    char* step1Cipher = new char[msgLen + 1];  // +1 预留字符串结束符'\0'位置
    // 最终密文长度 = 中间密文长度 * 3（每个字符转3位ASCII字符串）
    char* step2Cipher = new char[msgLen * 3 + 1];// +1 预留结束符位置

    // 3. 执行两重加密
    CaesarEncrypt(step1Cipher, msg, code, keyNum);  // 第一步：凯撒加密（生成中间密文）
    TransEncrypt(step2Cipher, step1Cipher);         // 第二步：ASCII转换（生成最终密文）
  // 4.按要求格式输出）
    cout << "Step2 Ciphertext:" << step2Cipher
        << " Plaintext:" << msg
        << " Stepl Ciphertext:" << step1Cipher << endl;
    //5. 释放动态内存
    delete[] step1Cipher;
    delete[] step2Cipher;
    // 置空指针
    step1Cipher = nullptr;
    step2Cipher = nullptr;

    return 0;
}

/*
简答题：两重加密的密文动态数组内存空间大小是如何确定的？
答：两重加密需分“中间密文”和“最终密文”分别确定动态数组大小：
1. 凯撒加密仅对字符进行偏移，每个明文字符对应1个中间密文字符，
   因此中间密文动态数组大小 = 明文字符串长度 + 1（+1是为了预留字符串结束符'\0'的存储空间，
   避免字符串访问越界或乱码）；
2. 最终密文（ASCII转换结果）：ASCII转换要求每个字符对应3位十进制字符串，
   每个中间密文字符需转换为3个字符，因此最终密文动态数组大小 = 明文字符串长度 * 3 + 1（+1同样预留结束符位置）；
3. 计算依据：通过strlen函数获取明文字符串长度，确保内存分配刚好够用，
   既不浪费空间，也不出现内存不足的问题。
*/
//字符串明文两重加密及测试

#include <iostream>   
#include <cstring>   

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
	int len = strlen(psourtext);	// 字符串长度

	for (int index = 0; index < len; index++)
	{
		char text = psourtext[index];			// 当前字符
		int currentkey = key[index % keynum];	// 当前密钥

		// 针对相应的字符进行加密操作
		if (text >= 'A' && text <= 'Z')
			pdestext[index] = 'A' + (text - 'A' + currentkey) % 26; // 大写字母加密
		else if (text >= 'a' && text <= 'z')
			pdestext[index] = 'a' + (text - 'a' + currentkey) % 26; // 小写字母加密
		else if (text >= '0' && text <= '9')
			pdestext[index] = '0' + (text - '0' + currentkey) % 10; // 数字加密
		else
			pdestext[index] = text;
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
    int len = strlen(psourtext);	// 字符串长度
    int index = 0;

    for (int i = 0; i < len; i++) {
        unsigned char text = psourtext[i];

        // 将ASCII码转换为3位字符串
        int asciiValue = static_cast<int>(text);

        // 百位
        int hundred = asciiValue / 100;
        pdestext[index++] = hundred + '0';

        // 十位
        int ten = (asciiValue % 100) / 10;
        pdestext[index++] = ten + '0';

        // 个位
        int one = asciiValue % 10;
        pdestext[index++] = one + '0';
    }

    pdestext[index] = '\0';
}

int main()
{
	const int code[] = { 5, 9, 8, 4, 3, 2 };		// 凯撒加密密钥数组
	const char msg[] = "ABuio1987";					// 明文字符串

    int keynum = sizeof(code) / sizeof(code[0]);
    int msgLen = strlen(msg);

    // Step 1: 凯撒密码加密
    char* step1Result = new char[msgLen + 1];
    CaesarEncrypt(step1Result, msg, code, keynum);

    // Step 2: ASCII码转换加密
    char* step2Result = new char[msgLen * 3 + 1];
    TransEncrypt(step2Result, step1Result);

    // 输出结果
    cout << "Plaintext: " << msg << endl;
    cout << "Step1 Ciphertext: " << step1Result << endl;
    cout << "Step2 Ciphertext: " << step2Result << endl;

    delete[] step1Result;
    delete[] step2Result;

	return 0;
}

/*
简答题：两重加密的密文动态数组内存空间大小是如何确定的？
答：

    第一重：加密后字符串长度没变，所以动态数组内存大小为 字符串的长度 + 1 ('\0'一位)
    第二重：加密后每一位变为三位，所以动态数组内存大小为 字符串的长度 * 3 + 1 ('\0'一位)

*/

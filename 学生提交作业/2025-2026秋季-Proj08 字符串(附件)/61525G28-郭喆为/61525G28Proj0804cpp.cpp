#include <iostream>
#include <fstream>
#include <string>
#include <cctype>   // isalpha, isdigit
using namespace std;

// 凯撒加密函数（单个字符）
char caesarChar(char ch, int key, bool& isEncrypted)
{
    isEncrypted = false;

    if (isupper(ch))
    {
        isEncrypted = true;
        int offset = (ch - 'A' + key) % 26;
        if (offset < 0) offset += 26;
        return 'A' + offset;
    }
    else if (islower(ch))
    {
        isEncrypted = true;
        int offset = (ch - 'a' + key) % 26;
        if (offset < 0) offset += 26;
        return 'a' + offset;
    }
    else if (isdigit(ch))
    {
        isEncrypted = true;
        int offset = (ch - '0' + key) % 10;
        if (offset < 0) offset += 10;
        return '0' + offset;
    }
    else
    {
        return ch;  // 非字母数字保持不变
    }
}

// 凯撒加密（整段文本）
string caesarEncrypt(const string& plaintext, const int key[], int keyCount)
{
    string result;
    int keyIndex = 0;

    for (char ch : plaintext)
    {
        bool encrypted;
        char encryptedChar = caesarChar(ch, key[keyIndex % keyCount], encrypted);
        result += encryptedChar;

        // 只有加密过的字符才消耗一个密钥
        if (encrypted)
            keyIndex++;
    }

    return result;
}

// ASCII转换
string asciiEncrypt(const string& text)
{
    string result;

    for (char ch : text)
    {
        // 将字符转换为3位ASCII码字符串
        int ascii = static_cast<unsigned char>(ch);
        char asciiStr[4];
        snprintf(asciiStr, sizeof(asciiStr), "%03d", ascii);
        result += asciiStr;
        result += ' ';  
    }
    if (!result.empty() && result.back() == ' ')
        result.pop_back();

    return result;
}

string readFile(const string& filename)
{
    ifstream file(filename);
    if (!file.is_open())
    {
        cerr << "无法打开文件: " << filename << endl;
        return "";
    }

    string content;
    string line;
    while (getline(file, line))
    {
        content += line + "\n";
    }

    file.close();
    return content;
}

void writeFile(const string& filename, const string& content)
{
    ofstream file(filename);
    if (!file.is_open())
    {
        cerr << "无法写入文件: " << filename << endl;
        return;
    }

    file << content;
    file.close();
}

int main()
{
    // 密钥数组
    const int key[] = { 5, 9, 8, -4, 3, 2 };
    const int keyCount = sizeof(key) / sizeof(key[0]);

    // 从文件读取
    string plaintext = readFile("plaintext.in");
    if (plaintext.empty())
    {
        cout << "请创建 plaintext.in 文件，并输入明文。" << endl;
        return 1;
    }

    cout << "========== 加密过程 ==========" << endl;
    cout << "原始明文（plaintext.in）：" << endl;
    cout << plaintext << endl;

    //  凯撒加密
    string caesarResult = caesarEncrypt(plaintext, key, keyCount);
    cout << "\n凯撒加密结果：" << endl;
    cout << caesarResult << endl;

    //  ASCII转换
    string asciiResult = asciiEncrypt(caesarResult);
    cout << "\nASCII转换加密结果：" << endl;
    cout << asciiResult << endl;

    //  写入文件
    writeFile("ciphertext.out", asciiResult);
    cout << "\n加密结果已保存到 ciphertext.out" << endl;

    //  在屏幕显示
    cout << "\n========== 加密完成 ==========" << endl;
    cout << "明文文件: plaintext.in" << endl;
    cout << "密文文件: ciphertext.out" << endl;

    return 0;
}
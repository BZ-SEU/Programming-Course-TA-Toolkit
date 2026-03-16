#include<iostream>      
#define _CRT_SECURE_NO_WARNINGS
#include<cstring>
#include <string>
#include<fstream>
using namespace std;

string CaesarEncrypt(const string& psourtext, const int* key, int keynum)
{
    // 先拷贝一份明文，后面直接在对应位置修改
    string pdestext = psourtext;
    int len = (int)psourtext.length();

    for (int i = 0; i < len; i++) {

        // 判断是否为“特殊字符”
        // 不在 0-9 / A-Z / a-z 范围内的字符不加密，直接跳过
        if (psourtext[i] < '0' ||
            (psourtext[i] > '9' && psourtext[i] < 'A') ||
            (psourtext[i] > 'Z' && psourtext[i] < 'a') ||
            psourtext[i] > 'z') {
            continue;
        }

        // 使用循环密钥做移位（可正可负）
        pdestext[i] = psourtext[i] + key[i % keynum];           //？？？

        // 小写字母回绕：超过 'z' 就减 26，不足 'a' 就加 26
        if (psourtext[i] >= 'a' && psourtext[i] <= 'z') {
            if (pdestext[i] > 'z') pdestext[i] -= 26;
            if (pdestext[i] < 'a') pdestext[i] += 26;
        }
        // 大写字母回绕：超过 'Z' 就减 26，不足 'A' 就加 26
        else if (psourtext[i] >= 'A' && psourtext[i] <= 'Z') {
            if (pdestext[i] > 'Z') pdestext[i] -= 26;
            if (pdestext[i] < 'A') pdestext[i] += 26;
        }
        // 数字回绕：超过 '9' 就减 10，不足 '0' 就加 10
        else if (psourtext[i] >= '0' && psourtext[i] <= '9') {
            if (pdestext[i] > '9') pdestext[i] -= 10;
            if (pdestext[i] < '0') pdestext[i] += 10;
        }
    }
    return pdestext;
}


string TransEncrypt(const string& psourtext)
{
    string pdestext;
    // 预留空间：每个加密字符最多变成 3 个字符，减少扩容次数
    pdestext.reserve(psourtext.length() * 3 + 6);

    for (size_t i = 0; i < psourtext.size(); i++) {

        int num = (int)psourtext[i]; // 当前字符的 ASCII 值

        // 特殊字符不转码：直接原样追加
        if (psourtext[i] < '0' ||
            (psourtext[i] > '9' && psourtext[i] < 'A') ||
            (psourtext[i] > 'Z' && psourtext[i] < 'a') ||
            psourtext[i] > 'z') {
            pdestext.push_back(psourtext[i]);
            continue;
        }

        // 转成三位数：不足三位在前面补 '0'
        if (num < 10)  pdestext.push_back('0'); // 0~9 -> 需要补两个 0
        if (num < 100) pdestext.push_back('0'); // 10~99 -> 需要补一个 0

        // 这里用动态数组暂存数字的每一位（倒序生成后再反向输出）
        char* temp = new char[4];
        int j = 0;

        if (num == 0) { 
            pdestext += "000"; 
            delete[] temp; // 释放动态内存
            continue; 
        }

        // 把 num 拆成十进制各位（倒序存入 temp）
        while (num) {
            temp[j++] = num % 10 + '0';
            num /= 10;
        }

        // 再把 temp 倒过来输出，得到正确顺序
        for (int k = j - 1; k >= 0; k--) {
            pdestext.push_back(temp[k]);
        }

        delete[] temp; // 释放动态内存
    }

    return pdestext;
}

int main()
{
    const int code[] = { 5, 9, 8, -4, 3, 2 };
    //const int code[] = { -3, -3, -3, -3, -3, -3 }; 

    string msg;

    // 输入文件：明文
    ifstream fin("plaintext.in");
    // 输出文件：密文
    ofstream fout("ciphertext.out");

    // 逐行读取明文并加密输出
    while (getline(fin, msg)) {
        string resmsg, fresmsg;

        // Step1：Caesar 移位加密（keynum=6 表示密钥长度）
        resmsg = CaesarEncrypt(msg, code, 6);

        fout << "Plaintext: " << msg << endl;
        fout << "Step1 Ciphertext: " << resmsg << endl;

        cout << "Plaintext: " << msg << endl;
        cout << "Step1 Ciphertext: " << resmsg << endl;

        // Step2：将 Step1 的结果按规则转为三位 ASCII 码（特殊字符保留）
        fresmsg = TransEncrypt(resmsg);

        fout << "Step2 Ciphertext: " << fresmsg << endl;
        fout << endl;

        cout << "Step2 Ciphertext: " << fresmsg << endl;
        cout << endl;
    }

    return 0;
}



#include <iomanip>
#include <iostream>      
#include <fstream>
#include <string>

using namespace std;

// 修改密钥数组为附加题要求（包含负数）
const int code[] = { 5, 9, 8, -4, 3, 2 };
const int keynum = 6; // 密钥数组长度

/**
 * @brief           实现凯撒加密算法（附加题版本）
 * @param psourtext 明文字符串
 * @param key       密钥数组
 * @param keynum    密钥长度
 * @return          加密后的字符串
 */
string CaesarEncrypt(const string& psourtext, const int* key, int keynum)
{
    string result;
    int key_index = 0; // 密钥索引（只在加密字母数字时增加）

    for (size_t i = 0; i < psourtext.length(); i++) {
        char ch = psourtext[i];

        // 只对字母和数字进行加密
        if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9')) {
            int current_key = key[key_index % keynum];
            key_index++; // 只有加密字母数字时才消耗密钥

            if (ch >= 'A' && ch <= 'Z') {
                // 处理负密钥的大写字母
                int offset = (ch - 'A' + current_key);
                if (offset < 0) offset += 26;
                result += 'A' + (offset % 26);
            }
            else if (ch >= 'a' && ch <= 'z') {
                // 处理负密钥的小写字母
                int offset = (ch - 'a' + current_key);
                if (offset < 0) offset += 26;
                result += 'a' + (offset % 26);
            }
            else if (ch >= '0' && ch <= '9') {
                // 处理负密钥的数字
                int offset = (ch - '0' + current_key);
                if (offset < 0) offset += 10;
                result += '0' + (offset % 10);
            }
        }
        else {
            // 非字母数字字符原样保留
            result += ch;
        }
    }

    return result;
}

/**
 * @brief             实现ASCII转换加密算法
 * @param psourtext   中间密文字符串
 * @return            最终密文字符串
 */
string TransEncrypt(const string& psourtext)
{
    string result;

    for (size_t i = 0; i < psourtext.length(); i++) {
        char ch = psourtext[i];

        // 只对字母和数字进行ASCII转换
        if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9')) {
            int ascii_value = static_cast<int>(ch);

            // 转换为3位数字字符串
            string ascii_str = to_string(ascii_value);
            while (ascii_str.length() < 3) {
                ascii_str = "0" + ascii_str;
            }

            result += ascii_str;
        }
        else {
            // 非字母数字字符原样保留
            result += ch;
        }
    }

    return result;
}

int main()
{
    // 文件输入输出
    ifstream infile("plaintext.in");
    ofstream outfile("ciphertext.out");

    if (!infile.is_open()) {
        cerr << "错误：无法打开文件 plaintext.in" << endl;
        return 1;
    }

    if (!outfile.is_open()) {
        cerr << "错误：无法创建文件 ciphertext.out" << endl;
        infile.close();
        return 1;
    }

    string line;
    int line_num = 1;

    cout << "======= 加密过程 =======\n" << endl;

    // 逐行处理文件
    while (getline(infile, line)) {
        if (line.empty()) {
            // 空行处理
            cout << "第 " << line_num << " 行：空行" << endl;
            outfile << endl;
            line_num++;
            continue;
        }

        cout << "第 " << line_num << " 行：" << endl;
        cout << "原始明文: " << line << endl;

        // 第一步：凯撒加密
        string step1_result = CaesarEncrypt(line, code, keynum);
        cout << "凯撒密文: " << step1_result << endl;

        // 第二步：ASCII转换加密
        string step2_result = TransEncrypt(step1_result);
        cout << "最终密文: " << step2_result << endl;
        cout << endl;

        // 写入输出文件
        outfile << step2_result << endl;

        line_num++;
    }

    // 关闭文件
    infile.close();
    outfile.close();

    cout << "加密完成！结果已写入文件 ciphertext.out" << endl;
    cout << "\n======= 示例验证 =======\n" << endl;
    string test_msg = "Happy New Year, 2025 !";

    string test_step1 = CaesarEncrypt(test_msg, code, keynum);
    string test_step2 = TransEncrypt(test_step1);

    cout << "示例明文: " << test_msg << endl;
    cout << "凯撒密文: " << test_step1 << endl;
    cout << "最终密文: " << test_step2 << endl;

    // 使用-3作为密钥的示例验证
    cout << "\n使用-3作为密钥的示例：" << endl;
    int test_key[] = { -3 };
    string test_step1_neg3 = CaesarEncrypt(test_msg, test_key, 1);
    string test_step2_neg3 = TransEncrypt(test_step1_neg3);

    cout << "凯撒密文: " << test_step1_neg3 << endl;
    cout << "最终密文: " << test_step2_neg3 << endl;

    return 0;
}
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;

// 转换字符串为小写（便于不区分大小写匹配）
void toLower(char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

// 统计关键词出现次数
int countKeyword(const char* text, const char* key) {
    int count = 0;
    char* pos = (char*)text;
    int keyLen = strlen(key);
    while ((pos = strstr(pos, key)) != NULL) {
        count++;
        pos += keyLen; // 跳过已匹配的部分，避免重复计数
    }
    return count;
}

int main() {
    // 邮件文本（题目提示的测试文本）
    char emailText[] = "Subject: urgent login to verify your bank account.\n"
        "To: bob@example.com\n"
        "From: alice@example.com\n"
        "Hi there,\n"
        "please verify your account by clicking the following link to login your bank.\n"
        "http://verifiy.your.account/bank/login\n";

    // 关键词与对应权重
    const char* keywords[] = { "reset", "account", "login", "bank", "password" };
    double weights[] = { 0.5, 1.0, 1.5, 2.5, 3.0 };
    int keyCount = sizeof(keywords) / sizeof(char*);

    // 转换邮件文本为小写，统一匹配规则
    char lowerText[1024];
    strcpy(lowerText, emailText);
    toLower(lowerText);

    // 统计次数并计算风险值
    double riskValue = 0.0;
    int counts[5] = { 0 };
    for (int i = 0; i < keyCount; i++) {
        counts[i] = countKeyword(lowerText, keywords[i]);
        riskValue += counts[i] * weights[i];
    }

    // 输出结果
    for (int i = 0; i < keyCount; i++) {
        cout << "Keywords " << keywords[i] << " : " << counts[i] << endl;
    }
    cout << "risk value : " << riskValue << endl;

    return 0;
}

#define _CRT_SECURE_NO_WARNINGS
#include <cstdio>
#include <cstring>

// 关键词-权重结构体
typedef struct {
    const char* key;    // 关键词
    double weight;      // 风险权重
    int count;          // 出现次数
} Keyword;

// 统计单个关键词在文本中出现的次数
int countKeyword(const char* text, const char* key) {
    int count = 0;
    const char* pos = text;
    int keyLen = strlen(key);

    // 循环查找子串，避免重复计数
    while ((pos = strstr(pos, key)) != NULL) {
        count++;
        pos += keyLen;
    }
    return count;
}

int main() {
    // 题目指定的关键词与权重表
    Keyword keywords[] = {
        {"reset", 0.5, 0},
        {"account", 1.0, 0},
        {"login", 1.5, 0},
        {"bank", 2.5, 0},
        {"password", 3.0, 0}
    };
    int keyNum = sizeof(keywords) / sizeof(Keyword);

    // 题目给定的邮件文本
    const char* emailText =
        "Subject: urgent! login to verify your bank account.\n"
        "To: bob@example.com\n"
        "From: alice@example.com\n"
        "please verify your account by clicking the following link to login your bank.\n"
        "http://phishing.com/bank/login";

    // 统计每个关键词出现次数
    for (int i = 0; i < keyNum; i++) {
        keywords[i].count = countKeyword(emailText, keywords[i].key);
    }

    // 计算风险值
    double riskValue = 0.0;
    for (int i = 0; i < keyNum; i++) {
        riskValue += keywords[i].count * keywords[i].weight;
    }

    // 按题目要求格式输出
    printf("Keywords count:\n");
    for (int i = 0; i < keyNum; i++) {
        printf("  %-10s %d\n", keywords[i].key, keywords[i].count);
    }
    printf("Risk value : %.1f\n", riskValue);

    return 0;
}
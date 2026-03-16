#include <iostream>
#include <cstring>

using namespace std;

struct Keyword {
    char key[20];
    double weight;
};

int main() {
    // 定义关键词和权重
    Keyword keywords[] = {      //? 未使用题目框架，数据错
        {"reset", 0.5},
        {"account", 1.0},
        {"login", 1.5},
        {"bank", 2.5},
        {"password", 3.0}
    };
    int keywordCount = 5;

    // 邮件文本
    const char* text =
        "Subject: urgent! login to verify your bank account.\n"
        "To: bob@example.com\n"
        "From: alice@example.com\n"
        "\n"
        "please verify your account by clicking the following link to login your bank.\n"
        "http://phishing.com/bank/login";

    // 统计每个关键词出现次数
    int counts[5] = { 0 };  // 对应5个关键词

    // 遍历所有关键词进行统计
    for (int i = 0; i < keywordCount; i++) {
        const char* pos = text;
        int keyLen = strlen(keywords[i].key);

        // 在文本中查找关键词
        while ((pos = strstr(pos, keywords[i].key)) != NULL) {
            counts[i]++;
            pos += keyLen;  // 移动到匹配位置之后继续查找
        }
    }

    // 计算风险值
    double riskValue = 0.0;
    for (int i = 0; i < keywordCount; i++) {
        riskValue += counts[i] * keywords[i].weight;
    }

    // 输出结果
    cout << "Keywords count :" << endl;
    for (int i = 0; i < keywordCount; i++) {
        cout << keywords[i].key << "\t" << counts[i] << endl;
    }
    cout << "\nRisk value : " << riskValue << endl;

    return 0;
}
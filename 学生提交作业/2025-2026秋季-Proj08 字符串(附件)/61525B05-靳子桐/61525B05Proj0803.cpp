// 邮件风险水平预测

#include <iostream>
#include <cstring>
#include <iomanip>

using namespace std;
// 关键字风险
struct KeyWord
{
    char key[20];       // 关键词
    double weight;      // 风险权重     
};


/**
 * @brief          实现邮件风险水平评估算法
 * @param content  邮件文本字符串
 * @param keywords 关键字信息数组
 * @param count    邮件文本中关键字出现频次统计数组
 * @param size     关键字个数
 * @return         邮件风险水平
**/
// 替换 T1/T2/T3/T4/T5 为正确的类型
double ContentAnalysis(const char* content, KeyWord keywords[], int* count, int size)
{
    double riskValue = 0.0;
    for (int i = 0; i < size; i++) {
        count[i] = 0;
    }
    for (int i = 0; i < size; i++) {
        const char* pos = content;
        const char* found;
        while ((found = strstr(pos, keywords[i].key)) != nullptr) {
            bool frontOk = (found == content) || !isalnum(*(found - 1));
            bool backOk = !isalnum(*(found + strlen(keywords[i].key)));
            if (frontOk && backOk) {
                count[i]++; 
            }
            pos = found + 1;
        }
        riskValue += count[i] * keywords[i].weight;
    }

    return riskValue;
}

int main()
{
    // 关键字信息
    const int KEYWORDSNUM = 5;
    KeyWord keywords[KEYWORDSNUM] = { {"reset", 0.5},
                                      {"account", 1.5},
                                      {"login", 2.0},
                                      {"bank", 2.5},
                                      {"password", 3.0} };
    // 邮件信息：采用字符串text表示
    const char text[] = "Subject: urgent! login to verify your bank account.To: bob@example.com From : alice@example.com please verify your account by clicking the following link to login your bank.http://phishing.com/bank/login";

    int keywordCounts[KEYWORDSNUM];
    double riskValue = ContentAnalysis(text, keywords, keywordCounts, KEYWORDSNUM);
    std::cout << "Keywords count : " << std::endl;

    for (int i = 0; i < KEYWORDSNUM; i++) {
        std::cout << std::left << std::setw(10) << keywords[i].key << "    " << keywordCounts[i] << std::endl;
    }
    std::cout << std::endl;
    std::cout << "Risk value : " << std::fixed << std::setprecision(1) << riskValue << std::endl;
    return 0;
}
// 邮件风险水平预测
#define _CRT_SEVURE_NO_WARNINGS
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

double ContentAnalysis(const char* content,const KeyWord keywords[], int* count, int size) {
    double risk = 0.0;
    for (int i = 0; i < size; i++) {
        count[i] = 0;
        const char* position = strstr(content, keywords[i].key);
        while (position != nullptr) {
            count[i]++;
            position = strstr(position + strlen(keywords[i].key), keywords[i].key);
        }
        risk += keywords[i].weight * count[i];
    }
    return risk;
}
int main()
{
    // 关键字信息
    const int KEYWORDSNUM = 5;
    int count[KEYWORDSNUM];
    KeyWord keywords[KEYWORDSNUM] = { {"reset", 0.5},
                                      {"account", 1.5},
                                      {"login", 2.0},
                                      {"bank", 2.5},
                                      {"password", 3.0} };
    // 邮件信息：采用字符串text表示
    const char text[] = "Subject: urgent! login to verify your bank account.To: bob@example.com From : alice@example.com please verify your account by clicking the following link to login your bank.http://phishing.com/bank/login";
    double risk = ContentAnalysis(text, keywords, count, KEYWORDSNUM);
    cout << "Keywords count:" << endl;
    for (int i = 0; i < KEYWORDSNUM; i++) {
        cout << left << setw(15) << keywords[i].key << count[i] << endl;
    }
    cout << endl << left << setw(15) << "Risk value:" << risk << endl;
    // Your Code

    return 0;
}
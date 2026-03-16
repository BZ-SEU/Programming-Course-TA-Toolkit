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
    // Your Code
    //初始化频次数组
    for (int i = 0; i < size; i++) {
        count[i] = 0;
    }

    //遍历关键字，统计次数
    for (int i = 0; i < size; i++) {
        const char* currentKey = keywords[i].key;
        //每次从邮件开头开始检索
        const char* pos = content;

        //循环查找
        while ((pos = strstr(pos, currentKey)) != nullptr) {
            count[i]++;
            //指针移到当前位置后继续搜索
            pos += strlen(currentKey);
        }
    }

    //计算风险水平
    double riskValue = 0.0;
    for (int i = 0; i < size; i++) {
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

    // Your Code
    int count[KEYWORDSNUM] = { 0 };
    double risk = ContentAnalysis(text, keywords, count, KEYWORDSNUM);

    cout << "Keywords count :" << endl;
    for (int i = 0; i < KEYWORDSNUM; ++i) {
        cout << setw(8) << left << keywords[i].key << count[i] << endl;
    }
    cout << "Risk value : " << fixed << setprecision(1) << risk << endl;

    return 0;
}
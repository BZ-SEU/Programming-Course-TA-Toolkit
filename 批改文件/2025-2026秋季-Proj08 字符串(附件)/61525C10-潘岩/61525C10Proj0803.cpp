// 邮件风险水平预测
#define _CRT_SECURE_NO_WARNINGS  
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
void ContentAnalysis(const char*  content, KeyWord  keywords[], int  *count, int size)
{
    // Your Code
    int len = strlen(content);
        for (int j = 0; j < size; j++)
        {
            char word[20];
            strcpy(word, keywords[j].key);
            if (!strstr(content, word)) count[j] = 0;       //？ 虽然调用处已初始化，此此最好也有初始化count
            else
            {
                //count[j] = 0;           //？ 虽然调用处已初始化，此此最好也有初始化count
                for (int i = 0; i < len+1; i++)
                {
                    int k = i, pos = 0, end = strlen(word);
                    while (content[k] == word[pos])     //？ 应注意字符数组访问越界！且只查找匹配子串长度即可
                    {
                        k++;
                        pos++;
                    }
                    if (pos == end) 
                        count[j]++;
                }
            }
        }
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
    int* count = new int[KEYWORDSNUM];
    for (int i = 0; i < KEYWORDSNUM; i++) count[i] = 0;
    // Your Code
    ContentAnalysis(text, keywords, count, KEYWORDSNUM);
    cout << "Keywords count:" << endl;
    double w = 0;
    for (int i = 0; i < KEYWORDSNUM; i++)
    {
        cout << right << setw(10) << keywords[i].key << "      " << count[i];
        w += keywords[i].weight * count[i];
        cout << endl;
    }
    cout << endl;
    cout << "Risk value :" << w << endl;
    return 0;
}
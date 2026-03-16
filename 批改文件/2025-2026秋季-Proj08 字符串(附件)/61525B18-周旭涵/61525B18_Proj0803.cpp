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
double ContentAnalysis(const char*  content, const KeyWord  keywords[], int* count, int size)
{
    for (int i = 0; i < size;i++)
    {
        const char* target = strstr(content, keywords[i].key);
        while (target != NULL)
        {
            count[i]++;
            target = strstr(target+strlen(keywords[i].key), keywords[i].key);
        }; 
    }
    double risk = 0;
    for (int i = 0; i < size; i++)
    {
        risk += keywords[i].weight * count[i];
    }
    return risk;
}

void TransEncrypt(char* pdestext, const char* psourtext)            //？？？
{
    int n = strlen(psourtext);
    for (int i = 0; i < n; i++)
    {
        unsigned int n = psourtext[i];
        pdestext[3 * i] = n / 100 + '0';
        pdestext[3 * i + 1] = n / 10 % 10 + '0';
        pdestext[3 * i + 2] = n % 10 + '0';
    }
    pdestext[3 * n] = '\0';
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
    int count[KEYWORDSNUM]{ 0 };
    // Your Code
    double risk = ContentAnalysis(text, keywords, count, KEYWORDSNUM);
    cout << "Keywords count:" << endl;
    for (int i = 0; i < KEYWORDSNUM; i++)
    {
        cout << keywords[i].key << '\t' << count[i] << endl;
    }
    cout << "Risk value:" << '\t' << risk << endl;

}
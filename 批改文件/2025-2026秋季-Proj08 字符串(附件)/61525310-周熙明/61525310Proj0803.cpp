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
double ContentAnalysis(const char*  content, KeyWord keywords[], KeyWord  *count, int size)
{
    int len = strlen(content);
    for (int t = 0; t < size; t++) {
        char* target = keywords[t].key;
        for (const char* result = content; (result = strstr(result, target)); ++result)     //? ++result： result += strlen(target);
            count[t].weight++;
    }
    double result = 0;
    for (int t = 0; t < size; t++) {
        result = result + keywords[t].weight * count[t].weight;
    }
    return result;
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
    KeyWord* count = new KeyWord[5]{ {"reset", 0},
                                      {"account", 0},
                                      {"login", 0},
                                      {"bank", 0},
                                      {"password", 0} };

    // 邮件信息：采用字符串text表示
    const char text[] = "Subject: urgent! login to verify your bank account.To: bob@example.com From : alice@example.com please verify your account by clicking the following link to login your bank.http://phishing.com/bank/login";

    // Your Code
   double risk = ContentAnalysis(text, keywords, count, 5);
    cout << "Keywords count :" << endl;
    for (int i = 0; i < 5; i++)
        cout << setw(9) << count[i].key << setw(5) << count[i].weight << endl;
    cout << "Risk value : " << risk;
    delete[] count;
}
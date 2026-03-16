// 邮件风险水平预测

#include <iostream>
#include <cstring>
#include <iomanip>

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
double ContentAnalysis(const char *content, const KeyWord keywords[], int  *count, int size)
{
    // Your Code
    double res = 0;
    //循环查找各字符串的出现次数
    for (int i = 0; i < size; i++) {//控制关键词
        const char* result = nullptr;
        const char* search = content;
        while (true) {
            result = strstr(search, keywords[i].key);
            if (!result) {
                break;
            }
            count[i]++;
            res += keywords[i].weight;
            search = result + strlen(keywords[i].key) - 1;//指针下移,继续查找
        }
    }
    return res;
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
    int count[KEYWORDSNUM] = {};//关键词出现次数,下标与关键词对应
    double RiskValue = ContentAnalysis(text, keywords, count, KEYWORDSNUM);

    //输出
    std::cout << "Keywords count : " << std::endl;
    for (int i = 0; i < KEYWORDSNUM; i++) {
        std::cout << std::right << std::setw(9) << keywords[i].key << std::setw(4) << count[i] << std::endl;
    }
    std::cout << std::endl;
    std::cout << "Risk value :" << RiskValue;

    return 0;
}
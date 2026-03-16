// 邮件风险水平预测
#include <iostream>
#include <cstring>
#include <iomanip>
using namespace std;

// 关键字风险结构体
struct KeyWord
{
    char key[20];       // 关键词
    double weight;      // 风险权重     
};

/**
 * @brief          实现邮件风险水平评估算法
 * @param content  邮件文本字符串（const char* 避免修改原内容）
 * @param keywords 关键字信息数组（const KeyWord[] 保护关键字数据）
 * @param count    关键字出现频次统计数组（int* 用于传出统计结果）
 * @param size     关键字个数（int 确定循环范围）
 * @return         邮件风险水平（double 支持小数权重累加）
**/
double ContentAnalysis(const char* content, const KeyWord keywords[], int* count, int size)
{
    // 1. 初始化频次统计数组（所有关键字初始出现次数为0）
    memset(count, 0, size * sizeof(int));  // 基础内存初始化函数，避免手动循环赋值

    // 2. 遍历每个关键字，统计在邮件中的出现次数
    for (int i = 0; i < size; i++)
    {
        // 记录当前关键字在邮件中的起始查找位置（从字符串开头开始）
        const char* pos = content;
        // 循环查找：strstr返回子串首次出现地址，NULL表示未找到
        while ((pos = strstr(pos, keywords[i].key)) != NULL)
        {
            count[i]++;  // 找到一次，频次+1
            pos += strlen(keywords[i].key);  // 跳过当前找到的关键字，避免重复统计（如"loginlogin"）
        }
    }

    // 3. 计算邮件风险水平（权重×频次累加）
    double riskValue = 0.0;
    for (int i = 0; i < size; i++)
    {
        riskValue += keywords[i].weight * count[i];
    }

    return riskValue;  // 返回最终风险水平
}

int main()
{
    // 关键字信息（题目给定，包含5个关键字及对应权重）
    const int KEYWORDSNUM = 5;
    KeyWord keywords[KEYWORDSNUM] = {
        {"reset", 0.5},
        {"account", 1.5},
        {"login", 2.0},
        {"bank", 2.5},
        {"password", 3.0}
    };

    // 邮件文本（题目给定，包含Subject、收件人、内容等完整信息）
    const char text[] = "Subject: urgent! login to verify your bank account.To: bob@example.com From : alice@example.com please verify your account by clicking the following link to login your bank.http://phishing.com/bank/login";

    // 1. 定义频次统计数组（存储每个关键字的出现次数）
    int keyCount[KEYWORDSNUM];

    // 2. 调用风险评估函数，获取风险水平
    double risk = ContentAnalysis(text, keywords, keyCount, KEYWORDSNUM);

    // 3. 按题目要求格式输出结果（先输出各关键字频次，再输出风险水平）
    cout << "Keywords count: " << endl;
    for (int i = 0; i < KEYWORDSNUM; i++)
    {
        cout << setw(8) << keywords[i].key << " " << keyCount[i] << endl;
    }

    // 输出风险水平，保留1位小数（符合示例格式，如12.5）
    cout << fixed << setprecision(1) << "Risk value: " << risk << endl;

    return 0;
}
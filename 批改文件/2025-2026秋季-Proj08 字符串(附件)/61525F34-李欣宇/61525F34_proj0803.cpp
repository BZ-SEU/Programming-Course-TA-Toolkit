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
double ContentAnalysis(const char* content, KeyWord keywords[], int* count, int size)
{
	for (int i = 0; i < size; i++) count[i] = 0;

	double riskvalue = 0;
	int len = strlen(content);

	// 大小写转化
	char* loweredContent = new char[len + 1];

	for (int i = 0; i < len; i++)
		if (content[i] >= 'A' && content[i] <= 'Z')
			loweredContent[i] = content[i] + 'a' - 'A';
		else loweredContent[i] = content[i];

	// 遍历每个关键字的频次
	for (int i = 0; i < size; i++)
	{
		const char* keyword = keywords[i].key;
		int keylen = strlen(keyword);

		const char* pos = loweredContent;
		while ((pos = strstr(pos, keyword)) != NULL) {
			bool isWord = true;

			// 检查前一个字符（如果不是开头）
			if (pos > loweredContent) {
				char prevChar = *(pos - 1);
				if ((prevChar >= 'a' && prevChar <= 'z') || (prevChar >= '0' && prevChar <= '9'))
					isWord = false;
			}

			// 检查后一个字符（如果不是结尾）
			if (isWord) {
				char nextChar = *(pos + keylen);
				if ((nextChar >= 'a' && nextChar <= 'z') || (nextChar >= '0' && nextChar <= '9'))
					isWord = false;
			}

			if (isWord) 
				count[i]++;

			pos += keylen;  // 移动搜索位置，避免无限循环

		}
		riskvalue += count[i] * keywords[i].weight;
	}
	delete[] loweredContent;
	return riskvalue;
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
	int count[KEYWORDSNUM];

	double riskvalue = ContentAnalysis(text, keywords, count, KEYWORDSNUM);

	std::cout << "Keyword count:" << std::endl;
	for (int i = 0; i < KEYWORDSNUM; i++)
		std::cout << std::setw(10) << keywords[i].key << std::setw(10) << count[i] << std::endl;

	std::cout << "Risk Value : " << riskvalue << std::endl;

	return 0;
}
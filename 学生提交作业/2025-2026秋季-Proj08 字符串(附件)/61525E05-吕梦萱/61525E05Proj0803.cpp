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
double ContentAnalysis(const char* content, KeyWord keywords[], int* count, int size)
{
	double riskValue = 0;
	for (int i = 0; i < size; i++) {
		count[i] = 0;
	}

	for (int i = 0; i < size; i++) {
		const char* key = keywords[i].key;
		const char* pos = content;

		// 在文本中查找关键词
		while ((pos = strstr(pos, key)) != nullptr) {
			bool isWordBoundary = true;
			if (pos > content) {
				char prevChar = *(pos - 1);
				if ((prevChar >= 'a' && prevChar <= 'z') || (prevChar >= 'A' && prevChar <= 'Z') || (prevChar >= '0' && prevChar <= '9')) {
					isWordBoundary = false;
				}
			}

			// 检查关键词后一个字符
			char nextChar = *(pos + strlen(key));
			if ((nextChar >= 'a' && nextChar <= 'z') ||
				(nextChar >= 'A' && nextChar <= 'Z') ||
				(nextChar >= '0' && nextChar <= '9')) {
				isWordBoundary = false;
			}
			if (isWordBoundary) {
				count[i]++;
			}
			pos += strlen(key);
		}
		riskValue += count[i] * keywords[i].weight;
	}
	return riskValue;
}

int main() {
	// 关键字信息
	const int KEYWORDSNUM = 5;
	KeyWord keywords[KEYWORDSNUM] = { {"reset", 0.5},
									  {"account", 1.5},
									  {"login", 2.0},
									  {"bank", 2.5},
									  {"password", 3.0} };
	const char text[] = "Subject: urgent! login to verify your bank account.To: bob@example.com From : alice@example.com please verify your account by clicking the following link to login your bank.http://phishing.com/bank/login";

	// 统计每个关键词出现的次数
	int keywordCount[KEYWORDSNUM];
	// 计算风险值
	double riskValue = ContentAnalysis(text, keywords, keywordCount, KEYWORDSNUM);
	// 输出结果
	std::cout << "Keywords count :" << std::endl;
	for (int i = 0; i < KEYWORDSNUM; i++) {
		std::cout << std::left << std::setw(10) << keywords[i].key << std::setw(6) << keywordCount[i] << std::endl;
	}
	std::cout << "\n Risk value : " << std::fixed << std::setprecision(1) << riskValue << std::endl;
	return 0;
}
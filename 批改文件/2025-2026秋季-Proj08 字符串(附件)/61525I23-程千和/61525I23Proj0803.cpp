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

int FindStr(const char* text,char* key){
	int num=0;
	const char* Current=text;
	while(1){
		Current=strstr(Current,key);
		if(Current==nullptr)break;
		num++;
		Current++;
	}
	return num;
}
/**
 * @brief          实现邮件风险水平评估算法
 * @param content  邮件文本字符串
 * @param keywords 关键字信息数组
 * @param count    邮件文本中关键字出现频次统计数组
 * @param size     关键字个数
 * @return         邮件风险水平
**/
// 替换 T1/T2/T3/T4/T5 为正确的类型
double ContentAnalysis(const char*  content, KeyWord  keywords[],int   *count, int size)
{
    // Your Code
	double Total=0;
	for(int i =0;i<size;i++){
		count[i]=FindStr(content,keywords[i].key);
		Total+=count[i]*keywords[i].weight;
	}
	return Total;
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
    int count[KEYWORDSNUM];
	double Total=ContentAnalysis(text,keywords,count,KEYWORDSNUM);
	using namespace std;
	cout<<"Keywords count:"<<endl;
	for(int i =0;i<KEYWORDSNUM;i++){
		cout<<keywords[i].key<<":"<<count[i]<<endl;

	}
	cout<<"Risk Value:"<<Total;
}
// 志愿者选拔

#include <iostream>
#include<fstream>
// 选手信息struct定义
struct person {
	int no;         // 报名号
	int score;      // 笔试成绩
};


/**
* @brief        输出一组选手信息
* @param parr   选手信息数组首地址
* @param len    待输出信息个数
*/
void print(person* parr, int len)
{
	for (int i = 0; i < len; i++) {
		std::cout << parr[i].no << " " << parr[i].score << std::endl;
	}
}
bool compare(const person& a, const person& b) {
	if (a.score != b.score) {
		return a.score > b.score;  
	}
	return a.no < b.no;
}
void bubbleSort(person* parr, int n) {
	for (int i = 0; i < n - 1; i++) {
		for (int j = 0; j < n - 1 - i; j++) {
			if (!compare(parr[j], parr[j + 1])) {
				person temp = parr[j];
				parr[j] = parr[j + 1];
				parr[j + 1] = temp;
			}
		}
	}
}

/**
* @brief        确定面试分数线、面试人数及面试任意面单
* @param parr   报名选手信息动态数组首地址
* @param n      报名选手总数
* @param m      计划录取志愿者人数
* @param interviewnum   面试人数
* @return       分数线，
				parr数组前interviewnum个i元素为参加面试人员信息，且按面试成绩降序排列
*/
int sorceline(person* parr, int n, int m, int& interviewnum)
{
	bubbleSort(parr, n);     //对所有选手进行排序
	int planInterview = m * 150 / 100;  //计算计划面试人数
	int lineScore = parr[planInterview - 1].score;  //确定面试分数线
	for (int i = 0; i < n; i++) {  //确定实际进入面试的人数
		if (parr[i].score >= lineScore) {
			interviewnum++;   //统计实际面试人数
		}
		else {
			break;  
		}
	}
	return lineScore; //返回面试分数线
}

int main()
{
	// 读文件，创建动态数组存储报名者信息
	std::ifstream inputFile("volunteer.in");
	if (!inputFile.is_open()) {
		std::cout << "无法打开文件 volunteer.in" << std::endl;
		return 1; 
	}
	int n, m; 
	inputFile >> n >> m;
	person* parr = new person[n];
	for (int i = 0; i < n; i++) {
		inputFile >> parr[i].no >> parr[i].score;
	}
	inputFile.close();
	// 输出所有报名选手原始信息数据
	std::cout << "Applicants:" << std::endl;
	std::cout << (parr, n);

	// 确定面试分数线、人数、面试人员名单
	int interviewnum = 0; 
	int lineScore = sorceline(parr, n, m, interviewnum);

	// 其它所需代码
	std::cout << "......" << std::endl;
	std::cout << lineScore << " " << interviewnum << std::endl;
	for (int i = 0; i < interviewnum; i++) {
		std::cout << parr[i].no << " " << parr[i].score << std::endl;
	}

	delete[] parr;

	return 0;
}
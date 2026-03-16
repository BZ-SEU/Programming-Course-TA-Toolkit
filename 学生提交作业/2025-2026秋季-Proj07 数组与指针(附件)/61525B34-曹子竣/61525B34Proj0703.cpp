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
	// Your Code
	for (int i = 0; i < len; i++) {
		std::cout << parr[i].no << "   " << parr[i].score << std::endl;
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
	// Your Code
	int cut = m * 1.5;
	for(int i = 0; i < n - 1; i++) {
		for(int j = 0; j < n - i - 1; j++) {
			if(parr[j].score < parr[j + 1].score) {
				person temp = parr[j];
				parr[j] = parr[j + 1];
				parr[j + 1] = temp;
			}
		}
	}
	int scoreline = parr[cut-1].score;
	interviewnum = 0;//这里是因为有同分的可能，所以要多走一步
	for(int i = 0; i < n; i++) {
		if(parr[i].score >= scoreline) {
			interviewnum++;
		}
	}
	return scoreline;
}

// 根据你的设计，可增加自定义函数
// Your Code
//没有这个必要

int main()
{
	// 读文件，创建动态数组存储报名者信息
	std::ifstream fin("volunteer2.in");
	int n, m;
	fin >> n >> m;
	person* parr = new person[n];
	for (int i = 0; i < n; i++) {
		fin >> parr[i].no >> parr[i].score;
	}
	// 输出所有报名选手原始信息数据
	std::cout << "Applicants:" << std::endl;
	for(int i = 0; i < n; i++) {
		std::cout << parr[i].no << "   " << parr[i].score << std::endl;
	}

	// 确定面试分数线、人数、面试人员名单
	int interviewnum;
	sorceline(parr, n, m, interviewnum);
	// 输出面试分数线、面试人数及面试人员名单
	std::cout << "------------------------------" << std::endl;
	std::cout << sorceline(parr, n, m, interviewnum) << "   ";
	std::cout  << interviewnum << std::endl;
	print(parr, interviewnum);

	// 其它所需代码
	system("pause");
	return 0;
}
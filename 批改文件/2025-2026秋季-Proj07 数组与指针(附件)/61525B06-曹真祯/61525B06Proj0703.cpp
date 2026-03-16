// 志愿者选拔

#include <iostream>
#include <fstream>
using namespace std;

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
void print(person *parr, int len)
{
	// Your Code
	for (int i = 0; i < len; i++) {
		cout << parr[i].no << " " << parr[i].score << endl;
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
int sorceline(person *parr, int n, int m, int& interviewnum)
{
	// Your Code
	for (int i = 0; i < n - 1; i++) {            //排序
		for (int j = 0; j < n - 1 - i; j++) {
			if (parr[j].score < parr[j + 1].score) {     //成绩相等不交换，保持原始位置
				person temp = parr[j];
				parr[j] = parr[j + 1];
				parr[j + 1] = temp;
			}
		}
	}

	int rank_position = m * 3 / 2;      //确定排名位置
	if (rank_position > n) {            //边界检查
		rank_position = n;
	}

	int line_score = parr[rank_position - 1].score;   //获取面试分数线

	for (int i = 0; i < n; i++) {              //统计进入面试人数
		if (parr[i].score >= line_score) {
			interviewnum++;
		}
	}
	return line_score;
}

// 根据你的设计，可增加自定义函数
// Your Code


int main()
{
	// 读文件，创建动态数组存储报名者信息
	ifstream inputFile("volunteer.in");

	if (!inputFile.is_open()) {
		cout << "无法打开文件!" << endl;
		return 1;
	}

	int n, m;
	inputFile >> n >> m;

	person* applicants = new person[n];

	for (int i = 0; i < n; i++) {
		inputFile >> applicants[i].no >> applicants[i].score;
	}

	inputFile.close();

	// 输出所有报名选手原始信息数据
	cout << "Applicants:" << endl;
	print(applicants, n);

	// 确定面试分数线、人数、面试人员名单
	int interviewnum = 0;
	int score_line = sorceline(applicants, n, m, interviewnum);

	cout << "--------------" << endl;
	cout << score_line << " " << interviewnum << endl;

	for (int i = 0; i < interviewnum; i++) {
		cout << applicants[i].no << " " << applicants[i].score << endl;
	}

	// 其它所需代码
	delete[] applicants;

	return 0;
}
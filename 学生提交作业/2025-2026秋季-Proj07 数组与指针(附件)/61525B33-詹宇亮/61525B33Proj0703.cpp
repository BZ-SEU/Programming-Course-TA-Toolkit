// 志愿者选拔

#include <iostream>
#include<fstream>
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
void print(person* parr, int len)
{
	// Your Code
	if (parr == nullptr || len <= 0) return;
	for (int i = 0; i < len; i++) {
		cout << parr[i].no << "  " << parr[i].score << endl;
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
	//安全性
	if (parr == nullptr || n <= 0 || m <= 0) {
		interviewnum = 0;
		return 0;
	}

	//排序
	for (int i = 0; i < n - 1; i++) {
		bool swapped = false;
		for (int j = 0; j < n - 1 - i; j++) {
			if (parr[j].score < parr[j + 1].score ||
				(parr[j].score == parr[j + 1].score &&
					parr[j].no > parr[j + 1].no)
				) {
				person temp = parr[j];
				parr[j] = parr[j + 1];
				parr[j + 1] = temp;
				swapped = true;
			}
		}
		if (!swapped) break;
	}

	//计算目标人数
	int target = m * 3 / 2;
	int line = 0;

	if (n <= target) {
		interviewnum = n;
		line = parr[n - 1].score;
	}
	else {
		line = parr[target - 1].score;
		interviewnum = 0;
		for (int i = 0; i < n; ++i) {
			if (parr[i].score >= line) {
				interviewnum++;
			}
			else {
				break;
			}
		}
	}

	return line;
}

// 根据你的设计，可增加自定义函数
// Your Code


int main()
{
	// 读文件，创建动态数组存储报名者信息
	int n, m;
	ifstream fin("D:\\C++study\\Project1\\x64\\Debug\\volunteer.in"); //使用绝对路径
	if (!fin.is_open()) {
		cerr << "无法打开文件volunteer.in" << endl;
		return 1;
	}
	fin >> n >> m;
	person* parr = new person[n];
	for (int i = 0; i < n; ++i) {
		fin >> parr[i].no >> parr[i].score;
	}
	fin.close();

	// 输出所有报名选手原始信息数据
	cout << "Applicants:" << endl;
	print(parr, n);
	cout << "-------------------------" << endl;

	// 确定面试分数线、人数、面试人员名单
	int interviewnum = 0;
	int scoreLine = sorceline(parr, n, m, interviewnum);

	cout << scoreLine << "  ";
	cout << interviewnum << endl;
	print(parr, interviewnum);

	// 其它所需代码
	delete[] parr;
	parr = nullptr;

	return 0;
}
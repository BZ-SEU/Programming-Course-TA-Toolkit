// 志愿者选拔
#include<fstream>
#include <iostream>
#include<iomanip>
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
	cout << "Applicants:" << endl;
	for (int i = 0;i < len;i++) {
		cout << setw(8) << parr[i].no << setw(8) << parr[i].score << endl;
	}
	cout << "----------------------------------------------------------------------------" << endl;
}

void swap(int& a, int& b) {
	int temp = a;
	a = b;
	b = temp;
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
	interviewnum = 3 * m / 2;
	for (int i = 0;i < n - 1;i++) {
		for (int j = 0;j < n - i - 1;j++) {
			if (parr[j].score < parr[j + 1].score) swap(parr[j], parr[j + 1]);//冒泡排序可以满足相同分数不变号的需求
		}
	}
	return parr[n >= interviewnum?interviewnum:n-1].score;
}

// 根据你的设计，可增加自定义函数
// Your Code
void output(person* parr, int n, int score) {
	int i = 0;
	for (i = 0;i < n;i++) {
		if (parr[i].score < score) break;//通过和分数线比大小确定哪些人入选，解决同分的问题，确定哪些人入围
	}
	cout << setw(8) << score << setw(8) << i << endl;
	for (int j = 0;j < i;j++) {
		cout << setw(8) << parr[j].no << setw(8) << parr[j].score << endl;
	}
}

int main()
{
	// 读文件，创建动态数组存储报名者信息
	ifstream ifile("volunteer5.in");
	if (!ifile) {
		cout << "无法打开文件";
		return 1;
	}
	int n = 0, m = 0;
	ifile >> n >> m;
	person* parr = new person[n];
	for (int i = 0;i < n;i++) {
		ifile >> parr[i].no >> parr[i].score;
	}
	// 输出所有报名选手原始信息数据
	print(parr, n);
	// 确定面试分数线、人数、面试人员名单
	int interviewnum = 0;
	int score = sorceline(parr, n, m, interviewnum);
	// 其它所需代码
	output(parr, n, score);
	return 0;
}
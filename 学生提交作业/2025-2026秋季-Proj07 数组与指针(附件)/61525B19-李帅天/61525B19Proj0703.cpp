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
	cout << "Applications:" << endl;
	for (int i = 0; i < len; i++) {
		cout << parr[i].no << "  " << parr[i].score << endl;
	}
}


/**
* @brief        确定面试分数线、面试人数及面试人员名单
* @param parr   报名选手信息动态数组首地址
* @param n      报名选手总数
* @param m      计划录取志愿者人数
* @param interviewnum   面试人数
* @return       分数线，
				parr数组前interviewnum个i元素为参加面试人员信息，且按面试成绩降序排列
*/
int scoreline(person* parr, int n, int m, int& interviewnum)
{
	// Your Code
	int position = static_cast<int>(1.5 * m);
	person temp;
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < i; j++) {
			if (parr[i].score > parr[j].score) {
				temp = parr[i], parr[i] = parr[j], parr[j] = temp;
			}
		}
	}
	if (position > n) {
		int score = parr[n-1].score;
		interviewnum = n;
		return score;
	}
	else {
		int score = parr[position-1].score;
		for (int i = 0; i < n; i++)
			if (parr[i].score >= score) {
				interviewnum++;
			}
		return score;
	}
	
}


int main()
{
	// 读文件，创建动态数组存储报名者信息
	ifstream ifile("D:\\Study\\SEU\\Code\\volunteer-testcases\\volunteer5.in");
	if (!ifile) {
		cout << "File open error";
		return 1;
	}
	int n, m;
	ifile >> n >> m;
	person* parr = new person[n]; // parr 为指向动态数组首地址的指针
	for (int i = 0; i < n; i++) {
		ifile >> parr[i].no >> parr[i].score;
	}
	// 输出所有报名选手原始信息数据
	print(parr, n);

	// 确定面试分数线、人数、面试人员名单
	int interviewnum{ 0 }, line{ 0 };
	line = scoreline(parr, n, m, interviewnum);
	cout << "----------------" << endl;
	cout << line << "    " << interviewnum << endl;
	for (int i = 0; i < interviewnum; i++) {
		cout << parr[i].no << "  " << parr[i].score << endl;
	}
	delete[] parr;
	return 0;
}
//将所有参与者的笔试成绩按从高到低降序排列后，根据1.5倍录取人数向下取整确定面试人数，以面试人数中成绩的最低项为分数线，达到分数线的参与者进入面试
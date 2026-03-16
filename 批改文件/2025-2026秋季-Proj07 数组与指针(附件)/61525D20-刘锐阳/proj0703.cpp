// 志愿者选拔

#include <iostream>
#include<iomanip>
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
void swapPerson(person& a, person& b) {
	person temp = a;
	a = b;
	b = temp;
}
void bubbleSortDescending(person* parr, int length) {
	for (int i = 0; i < length - 1; ++i) {
		for (int j = 0; j < length - 1 - i; ++j) {
			// 排序规则：1. 成绩降序  2. 成绩相同时，报名号升序
			if (parr[j].score < parr[j + 1].score) {
				swapPerson(parr[j], parr[j + 1]);
			}
			else if (parr[j].score == parr[j + 1].score) {
				if (parr[j].no > parr[j + 1].no) {
					swapPerson(parr[j], parr[j + 1]);
				}
			}
		}
	}
}
int scoreline(person* parr, int n, int m, int& interviewnum)
{
	// Your Code
	bubbleSortDescending(parr, n);
	int linescore = 0;
	interviewnum = 0;
	if (n <= m) {
		interviewnum = n;
		linescore = parr[n - 1].score;
		return linescore;
	}
	linescore = parr[m - 1].score;

	
	for (int i = 0; i < n; ++i) {
		if (parr[i].score >= linescore) {
			interviewnum++;
		}
		else {
			break; 
		}
	}

	// 最终分数线即为前interviewnum名中最后一名的成绩（确保同分选手都能进入面试）
	if (interviewnum > 0) {
		linescore = parr[interviewnum - 1].score;
	}

	return linescore;
}






// 根据你的设计，可增加自定义函数
// Your Code


int main()
{
	// 读文件，创建动态数组存储报名者信息
	//string filePath = "C:\\第七次作业\\volunteer-testcases\\volunteer5.in";
	string filePath = "volunteer3.in";
	ifstream inFile(filePath);

	// 检查文件是否成功打开
	if (!inFile.is_open()) {
		cout << "错误：无法打开文件 " << filePath << endl;
		return 1; 
	}

	// 输出所有报名选手原始信息数据
	int n, m;
	inFile >> n >> m;

	
	person* parr = new person[n];
	if (parr == nullptr) {
		cout << "错误：内存分配失败" << endl;
		inFile.close();
		return 1;
	}

	
	for (int i = 0; i < n; ++i) {
		inFile >> parr[i].no >> parr[i].score;
	}

	
	inFile.close();

	
	cout << "Applicants:" << endl;
	print(parr, n);

	// 确定面试分数线、人数、面试人员名单
	int interviewnum = 0;
	int line = scoreline(parr, n, m, interviewnum);

	cout << "---------------" << endl;
	cout << line << " " << interviewnum << endl;
	print(parr, interviewnum);

	// 其它所需代码
	delete[] parr;
	parr = nullptr;

	return 0;
}
//关于如何确定面试选手：
//1.先采用冒泡排序，使得所有的选手成绩按照降序排列，且分数相同时按照次序排列。
//2.先设置一个分数线，再统计达标的人数，根据达标人数的不同，最后修改分数线。
//如果录取人数大于达标人数，那么最低分就是分数线。如果录取人数小于达标人数，就用m*1.5来进行判断。
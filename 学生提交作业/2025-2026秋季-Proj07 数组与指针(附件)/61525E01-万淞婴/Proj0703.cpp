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
void print(person* parr, int len) {
	
	for (int i = 0; i < len; i++) {
		cout << parr[i].no <<"\t"<< parr[i].score << endl;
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
int sorceline(person* parr, int n, int m, int& interviewnum) {
	for (int i = 0; i < n-1; i++) {
		for (int j = i; j < n; j++) {
			if (parr[j].score > parr[i].score) {
				int m = parr[i].score;
				parr[i].score = parr[j].score;
				parr[j].score = m;
			}
		}
	}

	for (int i = interviewnum; i < n; i++) {
		if (parr[i].score == parr[interviewnum-1].score) {
			interviewnum++;
		}
	}
	return interviewnum;
}

	// Your Code



// 根据你的设计，可增加自定义函数
// Your Code


int main()
{// 读文件，创建动态数组存储报名者信息
	int n, m;
	ifstream ifile;
	ifile.open("volunteer5.in");
	if (!ifile) {
		cout << "file open error!\n";
		return 1;
	}
	ifile >> n >> m;
	person* Parr = new person[n];
	for (int i = 0; i < n; i++) {
		ifile >> Parr[i].no >> Parr[i].score;
	}
	int* copyno = new int[n];
	int* copyscore = new int[n];
	for (int i = 0; i < n; i++) {
		copyno[i] = Parr[i].no;
		copyscore[i] = Parr[i].score;
	}
	// 输出所有报名选手原始信息数据
	cout << "Applicants:" << endl;
	print(Parr, n);
	// 确定面试分数线、人数、面试人员名单
	int interviewnum = m * 1.5;
	if (m * 1.5 >= n) {
		cout << Parr[n - 1].score << "\t" << n << endl;
		print(Parr, n);
	}
	else {
		sorceline(Parr, n, m, interviewnum);

		cout << Parr[interviewnum - 1].score << "\t" << interviewnum << endl;
		for (int i = 0; i < n; i++) {
			if (Parr[i].score >= Parr[interviewnum - 1].score) {
				for (int j = 0; j < n; j++) {
					if (copyscore[j] == Parr[i].score) {
						cout << copyno[j] << "\t" << Parr[i].score << endl;
						copyscore[j] = -1;
					}

				}
			}
		}
	}
	

	// 其它所需代码

	return 0;
}
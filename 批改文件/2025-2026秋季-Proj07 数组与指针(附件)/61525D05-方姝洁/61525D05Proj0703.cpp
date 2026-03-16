// 志愿者选拔

#include <iostream>
using namespace std;
#include<fstream>
#include <algorithm>
#include<cmath>

// 选手信息struct定义
struct person {
	int no;         // 报名号
	int score;      // 笔试成绩
};


/**
* @brief        输出一组选手信息
* @param parr   选手信息数组首地址
* @param len    待输出信息个数
**/
void print(person* parr, int len)
{
	// Your Code
	for (int i = 0; i < len; ++i) {
		cout << " No: " << parr[i].no << " Score: " << parr[i].score << endl;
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
	bool bswap = true;
	for (int i = 1; i <= n - 1 && bswap; i++) {
		bswap = false;
		for (int j = 0; j <= n - i - 1; j++) {
			if (parr[j].score < parr[j + 1].score) {
				bswap = true;
				swap(parr[j], parr[j + 1]);
			}
		}
	}//降序排列
	return parr[interviewnum - 1].score;//分数线
}

// 根据你的设计，可增加自定义函数
// Your Code


int main()
{
	// 读文件，创建动态数组存储报名者信息
	//ifstream ifile("score.txt");
	ifstream ifile("volunteer5.in");
	if (!ifile) {
		cout << " 文件打开失败！ " << endl;
		return 1;
	}
	int n, m;
	ifile>>n>>m;
	person* parr = new person[n];
	for (int i = 0; i < n; ++i) {
		ifile >> parr[i].no >> parr[i].score;
	}
	ifile.close();
	// 输出所有报名选手原始信息数据
	cout << " Applicants: " << endl;
	print(parr, n);

	// 确定面试分数线、人数、面试人员名单
	int interviewnum = floor(1.5 * m);//面试人数
	int real_interviewnum = interviewnum;
	int score=sorceline(parr, n, m, interviewnum);
	for(int j=0;j<n-interviewnum;++j){
		int x = j + interviewnum;
		if(parr[x].score == score) {
			real_interviewnum++;
		} 
	}
	cout << "-------------------------" << endl;
	cout << score << "  " << real_interviewnum << endl;
	print(parr, real_interviewnum);

	// 其它所需代码
	delete[]parr;
	return 0;
}

//先确定好分数线，然后把同分的情况也加上
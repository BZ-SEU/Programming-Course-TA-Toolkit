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
	int i=0;
	while (i < len) {
		cout << parr[i].no<<"   "<<parr[i].score<<endl;
		i++;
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
	int t,s,i,j,k;
	for (i = 0; i < n - 1; i++) {
		for (k = i, j = i + 1; j < n; j++)
			if (parr[j].score > parr[k].score)k = j;
		if (i != k) { 
			t = parr[i].score; parr[i].score = parr[k].score; parr[k].score = t;
			s = parr[i].no; parr[i].no = parr[k].no; parr[k].no = s;
		}
	}
	interviewnum = (int)m * 1.5;
	for (int i = interviewnum; i <= n;  i++) {
		if (parr[i-1].score == parr[i].score)
			interviewnum++;
		else
			break;
	}
	return parr[interviewnum].score;
}

// 根据你的设计，可增加自定义函数
void create (person*& parr,int k) {
	parr = new person [k];
}

int main()
{
	// 读文件，创建动态数组存储报名者信息
	ifstream ifile("volunteer.in");
	if (!ifile) { cout << "文件打开失败"<<endl; return 1; }
	person * parr=nullptr;
	int n,m,i,j,t=0, interviewnum,scoreline;
	ifile >> n>>m;
	create(parr, n+1);
	while (!ifile.eof()) {
		ifile >> i >> j;
		parr[t] = { i,j };
		t++;
	}
	// 输出所有报名选手原始信息数据
	cout << "Applicants:" << endl;
	print(parr, n);
	cout << "-----------------" << endl;
	// 确定面试分数线、人数、面试人员名单
    scoreline=sorceline(parr, n, m, interviewnum);
	cout << scoreline << "   " << interviewnum << endl;
	print(parr, interviewnum);
	// 其它所需代码
	ifile.close();
	delete [] parr;
	return 0;
}
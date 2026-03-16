// 志愿者选拔

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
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
	for (int i = 0; i < len; i++) {
		cout << parr[i].no << setw(9) << parr[i].score << endl;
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
	interviewnum = m * 150 / 100;
	for (int i = 0; i < n; i++) {
		for (int j = i + 1; j < n; j++) {
			if (parr[j].score > parr[i].score) {
				person t = parr[i];
				parr[i] = parr[j];
				parr[j] = t;
			}
		}
	}
	if (interviewnum > n)
		return parr[n].score;                           //如果1.5m>n，则全部进入面试
	else {
		int fen = parr[interviewnum].score;             //抓取1.5m处的分数线
		interviewnum = 0;
		for (int i = 0; i < n; i++) {
			if (parr[i].score >= fen)
				interviewnum++;                       //每有一个人达到分数线就加一
			else
				break;                                //因为是排好序的数组，故只要出现没达到分数线的就停止
		}
		return fen;
	}
		
}

// 根据你的设计，可增加自定义函数
// Your Code


int main()
{
	int n, m;
	// 读文件，创建动态数组存储报名者信息
	ifstream ifile("volunteer1.in");
	if (!ifile) {
		cout << "无法打开文件！" << endl;
		return 1;
	}
	ifile >> n >> m;
	person* a = new person[n];
	for (int i = 0; i < n; i++) {
		ifile >> a[i].no >> a[i].score;
	}

	// 输出所有报名选手原始信息数据
	cout << "选手总数：" << n << setw(5) << "计划录取人数：" << m << endl;
	print(a, n);
	cout << "---------------------------------------" << endl;

	// 确定面试分数线、人数、面试人员名单
	int result = 0, x = 0;
	x = sorceline(a, n, m, result);
	cout << x << setw(5) << result << endl;
	for (int i = 0; i < result; i++) {
		cout << a[i].no << setw(9) << a[i].score << endl;
	}
	
	// 其它所需代码
	delete[]a;
	
	

	return 0;
}
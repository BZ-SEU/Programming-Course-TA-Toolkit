// 志愿者选拔

#include <iostream>
#include<fstream>
#include<cmath>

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
	for (int i = 0; i <len; i++)
	{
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
	for (int i = 0; i < n - 1; i++)
	{
		for (int j = 0; j < n - i - 1; j++)
		{
			if (parr[j].score < parr[j+1].score)
			{
				int tempno = parr[j].no;
				int tempscore = parr[j].score;
				parr[j].no = parr[j + 1].no;
				parr[j].score = parr[j + 1].score;
				parr[j + 1].no = tempno;
				parr[j + 1].score = tempscore;
			}
		}
	}
	interviewnum = floor(m * 1.5);
	int scoreline = parr[interviewnum-1].score;
	return scoreline;

}

// 根据你的设计，可增加自定义函数


int main()
{
	// 读文件，创建动态数组存储报名者信息
	ifstream iflie("volunteer.in");
	if (!iflie)
	{
		cout << "OPEN FILE ERROR" << endl;
		return 1;
	}
	int n, m;
	iflie >> n >> m;
	cout << "选手总数：" << n << "   " << "预定面试人数" << m << endl;
	person* parr = new person[n]{};
	for (int i = 0; i < n; i++)
	{
		iflie >> parr[i].no >> parr[i].score;
	}

	// 输出所有报名选手原始信息数据
	print(parr, n);

	// 确定面试分数线、人数、面试人员名单
	cout << "------------------------------------------" << endl;
	int interviewnum;
	int scoreline = sorceline(parr, n, m, interviewnum);
	int curnum = 0;
	for (int i = 0; i < n; i++)
	{
		if (parr[i].score >= scoreline)
		{
			curnum++;
		}
		else
			break;
	}
	cout << "分数线为：" << scoreline << "  " << "实际面试人数为：" << curnum << endl;
	print(parr, curnum);
	// 其它所需代码
	delete[]parr;
	return 0;
}
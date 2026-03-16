// 志愿者选拔
#include <iostream>
#include <fstream>
#include <cmath>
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
	cout << "Applicants\n";
	for (int i = 0; i < len; i++)
		cout << parr[i].no << '\t' << parr[i].score << endl;
}


/**
* @brief        确定面试分数线、面试人数及面试人员面单
* @param parr   报名选手信息动态数组首地址
* @param n      报名选手总数
* @param m      计划录取志愿者人数
* @param interviewnum   面试人数
* @return       分数线
* @parr数组前interviewnum个元素为参加面试人员信息，且按面试成绩降序排列
*/
int scoreline(person* parr, int n, int m, int& interviewnum)
{
	//冒泡排序，按面试成绩降序排列
	for (int i = 0; i < n - 1; i++) {
		bool isswapped = false;
		for (int j = 0; j < n - 1 - i; j++)
		{
			if (parr[j].score < parr[j + 1].score)
			{
				person temp = parr[j];
				parr[j] = parr[j + 1];
				parr[j + 1] = temp;
				isswapped = true;
			}
		}
		if (!isswapped) break;
	}

	int plannum = floor(m * 1.5);//计划进入面试的人数
	int pass_score;
	interviewnum = plannum;
	if (plannum < n)
	{
		pass_score = parr[plannum-1].score;
		while ((parr[interviewnum].score == pass_score) && interviewnum < n)
			interviewnum++;
	}
	else {
		pass_score = parr[n-1].score;
		interviewnum = n;
	}
	return pass_score;
}

// 根据你的设计，可增加自定义函数
// Your Code


int main()
{
	// 读文件，创建动态数组存储报名者信息
	//ifstream ifile("E:\\Users\\27671\\OneDrive\\文档\\A C++_Code\\61525F07Proj07\\volunteer-testcases\\volunteer5.in");
	ifstream ifile("volunteer3.in");
	if (!ifile) {
		cout << "文件打开失败！\n";
		return 1;
	}

	int n, m;
	ifile >> n >> m;
	cout << "选手总数：" << n << '\t' << "计划录取的志愿者数：" << m << endl;
	
	person* parr = new person[n];
	for (int i = 0; i < n; i++) {
		ifile >> parr[i].no >> parr[i].score;
	}
	// 输出所有报名选手原始信息数据
	print(parr, n);
	cout << "-----------------------------\n";
	// 确定面试分数线、人数、面试人员名单
	int pass_score, interviewnum;
	pass_score = scoreline(parr, n, m, interviewnum);

	/*cout << "排序后：" << endl;
	for (int i = 0; i < n; i++) {
		cout << parr[i].no << '\t' << parr[i].score<<endl;
	}
	cout << "---------------------\n";*/

	cout << "面试分数线：" << pass_score << '\t' << "进入面试人数：" << interviewnum << endl;
	for (int i = 0; i< interviewnum; i++)
		cout << parr[i].no << '\t' << parr[i].score << endl;
	
	// 其它所需代码
	ifile.close();
	delete[] parr;
	return 0;
}
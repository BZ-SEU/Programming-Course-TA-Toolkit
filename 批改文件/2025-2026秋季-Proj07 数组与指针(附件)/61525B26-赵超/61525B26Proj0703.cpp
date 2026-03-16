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
void print(person *parr, int len)
{
	cout << "appplicant:" << endl;
	for (int i = 0; i < len; i++)
	{
		cout << parr[i].no << " " << parr[i].score << endl;
	}
	cout<<"---------"<<endl;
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
	for (int i = 0; i < n - 1; i++)
	{
		for (int j = 0; j < n - 1 - i; j++)
		{
			if ((parr[j].score < parr[j + 1].score)|| (parr[j].score == parr[j + 1].score && parr[j].no > parr[j + 1].no))
			{
				person temp = parr[j + 1];
				parr[j + 1] = parr[j];
				parr[j] = temp;
			}
		}
	}
	interviewnum = floor(m * 1.5);
	int score_line = parr[interviewnum - 1].score;
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j <= i; j++)
		{
			if (fabs(parr[i].score - score_line) < 1e-6 && (parr[j].score - score_line) < 1e-6 && parr[i].no != parr[j].no)
			{
				interviewnum++;
			}
		}
	}
	return score_line;
}

 //根据你的设计，可增加自定义函数
 //Your Code


int main()
{
	// 读文件，创建动态数组存储报名者信息
	ifstream file("volunteer.in");
	if (!file)
	{
		cout << "open error!";
		return 1;
	}
	int m = 0, n = 0;
	file >> n >> m;
	person* parr = new person[n];
	for (int i = 0; i < n; i++)
	{
		file >> parr[i].no >> parr[i].score;
	}
	file.close();
		// 输出所有报名选手原始信息数据
	print(parr, n);
		// 确定面试分数线、人数、面试人员名单
	int interviewnum;
	int score_line = sorceline(parr, n, m, interviewnum);
		
	cout << score_line << " " << interviewnum << endl;
	for (int i = 0; i < interviewnum ; i++)
	{
		cout << parr[i].no <<" "<< parr[i].score <<endl ;//为什么有绿线？？？什么绿线？？我没看到
	}
	// 其它所需代码
	delete[] parr;
}
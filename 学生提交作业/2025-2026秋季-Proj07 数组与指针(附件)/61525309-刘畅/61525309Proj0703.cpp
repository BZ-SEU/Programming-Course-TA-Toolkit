// 志愿者选拔

#include <iostream>
#include<fstream>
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
	for (int i = 0; i < len; i++)
	{
		std::cout << parr[i].no << "  " << parr[i].score << "\n";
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
	interviewnum = int(m * 1.5);
	if (interviewnum < n) {
		int i = 0;
		for (i = 0;;i++)
		{
			if (parr[interviewnum - 1 + i].score == parr[interviewnum - 1].score)
				interviewnum++;
			else
				break;
		}//处理同分
		double scoreline = parr[interviewnum - 2 + i].score;
		return scoreline;
	}
	else {
		std::cout << "输入错误\n";
		return 0;
	}
}

// 根据你的设计，可增加自定义函数
// Your Code
//设计函数，将人员信息按分数降序排列
void paixu(person*parr,int n)
{
	for (int i = 0; i < n - 1; i++) {
		for (int j = 0; j < n - 1 - i; j++) {
			if (parr[j].score < parr[j + 1].score) {
				// 交换
				person temp = parr[j];
				parr[j] = parr[j + 1];
				parr[j + 1] = temp;
			}
		}
	}
}

int main()
{
	// 读文件，创建动态数组存储报名者信息
	person* parr = new person[10];
	std::ifstream infile("volunteer.txt");
	if (!infile) {
		std::cerr << "无法打开文件！" << std::endl;
		return 1;
	}
	int n, m;
	infile >> n >> m;
	for (int i = 0; i < n; i++) {
		infile >> parr[i].no >> parr[i].score;
	}
	infile.close();
	// 输出所有报名选手原始信息数据
	paixu(parr, n);
	std::cout << "输出所有选手信息：";
	print(parr, n);
	std::cout << "面试信息：\n" ;
	// 确定面试分数线、人数、面试人员名单
	int interviewnum=0;
	std::cout << "面分数线：" << sorceline(parr, 10, m, interviewnum) << "面试人数" << interviewnum <<"\n";
	std::cout << "面试名单：\n";
	for (int i = 0; i < interviewnum && i < n; i++) {
		std::cout << "报名号：" << parr[i].no
			<< " 成绩：" << parr[i].score << "\n";
	}
	// 其它所需代码
	delete[] parr;
	return 0;
}
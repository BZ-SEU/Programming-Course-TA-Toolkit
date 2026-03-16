// 志愿者选拔

#include <iostream>
#include <fstream>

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
	for (int i = 0; i < len; i++)
		std::cout << parr[i].no << "  " << parr[i].score << std::endl;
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
	// 计算面试人数
	if (m * 3 / 2 <= n)
		interviewnum = m * 3 / 2;
	else interviewnum = n;

	// 排序
	for (int i = 0; i < n; i++)
	{
		int max = i;
		for (int j = i + 1; j < n; j++)
		{
			if (parr[j].score > parr[max].score) max = j;
		}
		person temp = parr[max];
		parr[max] = parr[i];
		parr[i] = temp;
	}

	for (int i = interviewnum; i < n; i++)
		if (parr[i].score == parr[interviewnum - 1].score)
			interviewnum++;

	// 返回分数线
	return parr[interviewnum - 1].score;
}


int main()
{
	// 读文件，创建动态数组存储报名者信息
	std::ifstream ifile("volunteer5.in");
	if (!ifile)
	{
		std::cout << "volunteer.in 读取失败" << std::endl;
		return 1;
	}

	int m, n;
	ifile >> n >> m;

	person* parr = new person[n];
	int count = 0;
	for (int i = 0; i < n; i++)
	{
		if (ifile >> parr[i].no >> parr[i].score)
			count++;
		else break;
	}
	if (count < n) std::cout << "文件中 n 和所给数据量不匹配" << std::endl;

	// 输出所有报名选手原始信息数据
	std::cout << "Applicants:" << std::endl;
	print(parr, count);
	std::cout << "------------------------------------------" << std::endl;

	// 确定面试分数线、人数、面试人员名单
	int interviewnum;
	int line = sorceline(parr, n, m, interviewnum);

	std::cout << line << "  " << interviewnum << std::endl;
	print(parr, interviewnum);

	// 其它所需代码
	delete[] parr;

	return 0;
}

/*
你是如何确定最终进入面试的选手的？
	一方面，需要判断m的1.5倍是否超出总人数n，来确定基本的interviewnum	L37-39
	另一方面，需要对临界同分的志愿者进行判断，将同分者一块计入			L54-56
*/
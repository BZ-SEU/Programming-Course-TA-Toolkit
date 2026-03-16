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
	for (int i = 0; i < len; i++) {
		cout << parr[i].no << " " << parr[i].score << endl;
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
	int line;
	int rankposition = m * 1.5;
	line = parr[rankposition - 1].score;
	interviewnum = 0;
	for (int i = 0; i < n; i++) {
		if (parr[i].score >= line) {
			interviewnum++;
		}
		else {
			break;
		}
	}
	return line;
}

// 从高到低将成绩排序
void sort(person* parr,int n) {
	for (int i = 0; i < n - 1; i++) {
		int max = parr[i].score, max2 = parr[i].no;
		for (int j = i; j < n; j++) {
			if (parr[j].score > max) {
				int a = max,b=max2;			//？ struct数据可“整体”处理
				max = parr[j].score;
				max2 = parr[j].no;
				parr[j].score  = a;
				parr[j].no = b;
			}
		}
		parr[i].score = max;
		parr[i].no = max2;
	}
}

person* readData(const string& filename, int& n, int& m)
{
	ifstream file(filename);
	if (!file) {
		cerr << "无法打开文件: " << filename << endl;
		n = 0;
		m = 0;
		return nullptr;
	}
	// 读取第一行：n 和 m
		file >> n >> m;
	// 创建动态数组
	person* parr = new person[n];
	// 读取每个选手的信息
	for (int i = 0; i < n; i++) {
		file >> parr[i].no >> parr[i].score;
	}
	file.close();
	return parr;
}


int main()
{
	// 读文件，创建动态数组存储报名者信息
	int n, m;
	//string filename = "person.txt";
	string filename = "volunteer3.in";
	person*parr=readData(filename, n, m);

	// 输出所有报名选手原始信息数据
	cout << "选手总数：" << n << " 计划录取志愿者人数：" << m<<endl;
	cout << "Applicants:" << endl;
	print(parr, n);
	cout << endl;

	// 确定面试分数线、人数、面试人员名单
	sort(parr, n);
	int interviewnum = 0;
	int line = sorceline(parr, n, m, interviewnum);
	cout << line << " " << interviewnum << endl;
	for (int i = 0; i < interviewnum; i++) {			//？ 利用print函数
		cout << parr[i].no << " " << parr[i].score << endl;
	}

	// 其它所需代码
	delete[] parr;
	return 0;
}
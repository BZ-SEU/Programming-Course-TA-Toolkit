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
void print(person *parr, int len)
{
	// Your Code
	for (int i = 0; i < len; i++) {
		cout << parr[i].no << "  " << parr[i].score << endl;
	}
}
void swap(person& a, person& b);
void Sort(person* parr, int n);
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
	// Your Code

	// 按成绩降序进行稳定排序
	Sort(parr, n);
	int k = m * 150 / 100;

	// 确定分数线（第k名选手的成绩）
	int score_line = parr[k - 1].score;

	// 处理重分情况：找到所有成绩≥分数线的选手
	interviewnum = 0;
	for (int i = 0; i < n; i++) {
		if (parr[i].score >= score_line) {
			interviewnum++;
		}
		else {
			break; // 由于已排序，后面的成绩都更小
		}
	}
	return score_line;

}

// 根据你的设计，可增加自定义函数
// Your Code
void swap(person& a, person& b) {
	person temp = a;
	a = b;b = temp;
}
void Sort(person* parr, int n) {
	for (int i = 0; i < n-1; i++) {
		for (int j = 0; j < n-i-1; j++) {
			if (parr[j].score < parr[j+1].score) {
				swap(parr[j], parr[j + 1]);			//！ 可优化，减少移动
			}
		}
	}
}

int main()
{
	// 读文件，创建动态数组存储报名者信息
	ifstream infile("volunteer5.in");
	if (!infile) {
		cout << "无法打开文件!" << endl;
		return 1;
	}
	int n, m;
	infile >> n >> m;
	person* parr = new person[n];

	for (int i = 0; i < n; i++) {
		infile >> parr[i].no >> parr[i].score;
	}
	infile.close();
	// 输出所有报名选手原始信息数据
	cout << "所有选手信息:" << endl;
	print(parr, n);
	cout << endl;

	// 确定面试分数线、人数、面试人员名单
	int interviewnum;
	int score_line = sorceline(parr, n, m, interviewnum);

	// 其它所需代码
	cout << "面试分数线: " << score_line << endl;
	cout << "进入面试人数: " << interviewnum << endl;
	cout << "面试名单:" << endl;
	print(parr, interviewnum);
	delete[] parr;
	return 0;
}
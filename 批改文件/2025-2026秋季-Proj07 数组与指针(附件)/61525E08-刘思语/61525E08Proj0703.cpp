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
void print(person* parr, int len) {
	for (int i = 0; i < len; i++) {  // i < len
		std::cout << parr[i].no << "\t" << parr[i].score << "\n";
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
int sorceline(person* parr, int n, int m, int& interviewnum) {
    // 冒泡排序
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (parr[j].score < parr[j + 1].score) {
                person temp = parr[j];
                parr[j] = parr[j + 1];
                parr[j + 1] = temp;
            }
        }
    }
	interviewnum = (int)(m * 3/2);			
    if (interviewnum > n) interviewnum = n;
	int scoreline = parr[interviewnum - 1].score;
	// 处理同分
    for (int i = interviewnum; i < n; i++) {
        if (parr[i].score == scoreline) interviewnum++;
        else break;
    }

    return scoreline;
}

// 根据你的设计，可增加自定义函数
// Your Code
void print2(person *parr,int interviewnum,int scoreline) {
	std::cout << scoreline << "\t" << interviewnum << "\n";
	for (int i = 0; i <interviewnum; i++) {
		std::cout << parr[i].no << "\t" << parr[i].score << "\n";
	}
}


int main()
{
	std::ifstream file("volunteer5.in");// 读文件，创建动态数组存储报名者信息
	if (!file) {  // 检查文件是否打开成功
		std::cerr << "无法打开文件 vlunteer.in" << "\n";
		return 0;
	}
	int n{ 0 }, m{ 0 }, scoreline{ 0 }, interviewnum{ 0 };
	file >> n >> m;
	person* parr = new person[n];
	int i{1};
	for (int i = 0; i < n; i++) {  // 从0开始
		file >> parr[i].no >> parr[i].score;
	}
	// 输出所有报名选手原始信息数据
	std::cout << "Applicants:\n";
	print(parr, n);
	// 确定面试分数线、人数、面试人员名单
	scoreline = sorceline(parr, n, m, interviewnum);
	// 其它所需代码
	std::cout << "-------------------\n";
	print2(parr, interviewnum, scoreline);
	delete[]parr;
	file.close();		//? 前移，读取数据后即可close
	return 0;
}
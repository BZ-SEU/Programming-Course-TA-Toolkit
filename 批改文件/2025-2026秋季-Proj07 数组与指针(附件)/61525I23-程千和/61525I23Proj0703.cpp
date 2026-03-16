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
void print(person *parr, int len)
{
	// Your Code
	for (int i = 0; i < len; i++)
	{
		std::cout << parr[i].no << " \t" << parr[i].score << std::endl;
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
	// Your Code
    // 按成绩降序排序
    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - i - 1; ++j) {
            if (parr[j].score < parr[j + 1].score) {
                person tmp = parr[j];
                parr[j] = parr[j + 1];
                parr[j + 1] = tmp;
            }
        }
    }
    // 取第m名的成绩作为分数线
    int line = parr[m - 1].score;
    // 统计成绩不低于分数线的人数
    interviewnum = 0;
    for (int i = 0; i < n && parr[i].score >= line; ++i) {
        ++interviewnum;
    }
    return line;
}
// 根据你的设计，可增加自定义函数
// Your Code
int main()
{
    using namespace std; 
	// 读文件，创建动态数组存储报名者信息
    ifstream input;
    input.open("volunteer1.in");
    if (input.is_open()!=1) {
        cout << "Cannot open volunteer.in" << endl;
        return 1;
    }
    int n,m;
    input >> n >> m;
    person *parr = new person[n];
    for (int i = 0; i < n; ++i) {
        input >> parr[i].no >> parr[i].score;
    }
	// 输出所有报名选手原始信息
    cout<<"Applicants:\n";
	print(parr,n);
    cout<<"----------------\n";
	// 确定面试分数线、人数、面试人员名单
    int interviewnum;
    int line = sorceline(parr, n, m, interviewnum);
    cout <<  line << "\t"<<interviewnum<<endl;
    print(parr, interviewnum);
	// 其它所需代码
    input.close();
	return 0;
}
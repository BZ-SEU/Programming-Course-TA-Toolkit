
// 志愿者选拔
#include <iostream>
#include <fstream>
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

// 交换两个选手信息
void swap(person& a, person& b) {
    person temp = a;
    a = b;
    b = temp;
}

// 冒泡排序
void bubbleSort(person* parr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (parr[j].score < parr[j + 1].score) {
                swap(parr[j], parr[j + 1]);
            }
            else if (parr[j].score == parr[j + 1].score) {
                if (parr[j].no > parr[j + 1].no) {
                    swap(parr[j], parr[j + 1]);
                }
            }
        }
    }
}

/**
* @brief        确定面试分数线、面试人数及面试名单
* @param parr   报名选手信息动态数组首地址
* @param n      报名选手总数
* @param m      计划录取志愿者人数
* @param interviewnum   面试人数
* @return       分数线
              parr数组前interviewnum个元素为面试人员信息（成绩降序）
*/
int sorceline(person* parr, int n, int m, int& interviewnum)
{
    // 1. 对选手数组按规则排序
    bubbleSort(parr, n);

    // 2. 计算面试分数线的排名（m*150%向下取整）
    int rank = m * 1.5;     //? int rank = m * 1.5>n ? n: m * 1.5;    
    int line = parr[rank - 1].score; // 取排名第rank的成绩为分数线

    // 3. 统计面试人数（成绩≥分数线的选手数）
    interviewnum = 0;
    for (int i = 0; i < n; i++) {
        if (parr[i].score >= line) {
            interviewnum++;
        }
        else {
            break; // 已排序，后续成绩更小，无需继续
        }
    }

    return line; // 返回面试分数线
}

int main()
{
    //读文件，创建动态数组存储报名者信息
    ifstream fin("volunteer3.in");
    if (!fin) {
        cerr << "错误：文件volunteer.in不存在！" << endl;
        return 1; // 文件不存在直接退出程序
    }

    int n, m; // n：报名总人数，m：计划录取人数
    fin >> n >> m;

    // 动态分配选手数组
    person* parr = new person[n];
    for (int i = 0; i < n; i++) {
        fin >> parr[i].no >> parr[i].score;
    }
    fin.close();

    cout << "Applicants:" << endl;
    // 输出所有报名选手原始信息数据
    print(parr, n);
    cout << "-------------------------" << endl;
    // 确定面试分数线、人数、面试人员名单
    int interviewnum;
    int line = sorceline(parr, n, m, interviewnum);
    cout << line << " " << interviewnum << endl;
    print(parr, interviewnum);
    // 其它所需代码
    delete[] parr;
    parr = nullptr;

    return 0;
}
 // 确定最终面试选手的逻辑：
 // 1. 先按计划录取人数m计算150%的排名，取该排名选手的成绩作为面试分数线
 // 2. 由于存在成绩同分，最终进入面试的选手是所有笔试成绩≥该分数线的选手
 // 3. 对这些选手按成绩降序、成绩相同则按报名号升序
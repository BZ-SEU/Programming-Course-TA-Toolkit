#include <iostream>
#include <fstream>
#include <algorithm>
using namespace std;
// 定义选手结构体
struct person {
    int no;     // 报名号
    int score;  // 笔试成绩
};
// 函数声明
void print(person* parr, int len);  // 输出选手信息
int sorceline(person* parr, int n, int m, int& line, int& interviewNum); 
bool compare(person a, person b);   // 排序比较函数
int main() {
    // 1. 从文件读取数据
    ifstream infile("data.txt");
    if (!infile) {
        cout << "文件打开失败！" << endl;
        return 1;
    }

    int n, m;  // n:报名总数，m:计划录取人数
    infile >> n >> m;
 // 创建动态结构体数组存储所有选手信息
    person* parr = new person[n];
    for (int i = 0; i < n; i++) {
        infile >> parr[i].no >> parr[i].score;
    }
    infile.close();
 //输出所有选手的报名信息（按输入顺序）
    cout << "所有选手报名信息：" << endl;
    print(parr, n);
 // 确定面试分数线、面试人数
    int line = 0;       // 面试分数线
    int interviewNum = 0; // 实际面试人数
    sorceline(parr, n, m, line, interviewNum);
 // 输出面试信息
    cout << "\n面试信息：" << endl;
    cout << line << " " << interviewNum << endl;
    // 筛选出面试选手并按要求排序后输出
    person* interviewArr = new person[interviewNum];
    int idx = 0;
    for (int i = 0; i < n; i++) {
        if (parr[i].score >= line) {
            interviewArr[idx++] = parr[i];
        }
    }
    // 按成绩降序、成绩相同则报名号升序排序
    sort(interviewArr, interviewArr + interviewNum, compare);
    print(interviewArr, interviewNum);
    // 6. 释放动态内存
    delete[] parr;
    delete[] interviewArr;
    parr = nullptr;
    interviewArr = nullptr;

    return 0;
}
// 自定义函数：输出选手信息（按传入数组顺序输出）
void print(person* parr, int len) {
    for (int i = 0; i < len; i++) {
        cout << parr[i].no << " " << parr[i].score << endl;
    }
}
// 自定义函数：排序比较规则（成绩降序，成绩相同则报名号升序）
bool compare(person a, person b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }
    else {
        return a.no < b.no;
    }
}
// 自定义函数：确定面试分数线、面试人数
int sorceline(person* parr, int n, int m, int& line, int& interviewNum) {
    int refNum = m * 1.5;  
    person* sortedArr = new person[n];
    for (int i = 0; i < n; i++) {
        sortedArr[i] = parr[i];
    }
    sort(sortedArr, sortedArr + n, compare);

    line = sortedArr[refNum - 1].score; 

    interviewNum = 0;
    for (int i = 0; i < n; i++) {
        if (parr[i].score >= line) {
            interviewNum++;
        }
    }

    // 释放临时数组
    delete[] sortedArr;
    sortedArr = nullptr;

    return 0;
}

/******************************************
注释：确定最终进入面试选手的逻辑
1. 首先根据计划录取人数m，计算参考排名人数：refNum = m * 150%（向下取整）；
2. 将所有选手按“笔试成绩降序、成绩相同则报名号升序”排序；
3. 取排序后第refNum名选手的成绩作为面试分数线；
4. 遍历所有选手，筛选出笔试成绩≥该分数线的所有选手，即为最终进入面试的选手；
5. 最后将面试选手按“成绩降序、成绩相同则报名号升序”排序后输出。
******************************************/
#include <iostream>
#include <fstream>
#include <algorithm>
using namespace std;

// 定义选手结构体
struct person {
    int no;     // 报名号
    int score;  // 笔试成绩
    int index;  // 记录原始输入顺序，用于成绩相同时排序
};

// 输出选手信息（单个）
void print(person p) {
    cout << p.no << " " << p.score << endl;
}

// 自定义排序规则：成绩降序，成绩相同则按原始输入顺序升序
bool compare(person a, person b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }
    else {
        return a.index < b.index;
    }
}

// 确定面试分数线、面试人数及名单
void scoreline(person* arr, int n, int m, int& line, person*& interviewArr, int& interviewNum) {
    // 计算150%向下取整的排名
    int rank = (m * 150) / 100;
    // 若rank超过总人数，取总人数
    rank = min(rank, n);

    // 临时数组存储成绩用于排序找分数线
    int* scores = new int[n];
    for (int i = 0; i < n; i++) {
        scores[i] = arr[i].score;
    }
    // 降序排序成绩数组
    sort(scores, scores + n, greater<int>());           //! 不可采用算法库sort
    // 划定分数线：第rank名的成绩（rank从1开始，数组下标rank-1）
    line = scores[rank - 1];
    delete[] scores;

    // 统计面试人数并筛选面试人员
    interviewNum = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i].score >= line) {
            interviewNum++;
        }
    }
    // 动态申请面试人员数组
    interviewArr = new person[interviewNum];
    int idx = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i].score >= line) {
            interviewArr[idx++] = arr[i];
        }
    }

    // 按规则排序面试人员
    sort(interviewArr, interviewArr + interviewNum, compare);
}

int main() {
    ifstream fin("volunteer5.in");
    if (!fin) {
        cout << "文件打开失败！" << endl;
        return 1;
    }

    int n, m;
    fin >> n >> m; // 读取选手总数n，计划录取数m

    // 动态申请选手数组
    person* candidates = new person[n];
    for (int i = 0; i < n; i++) {
        fin >> candidates[i].no >> candidates[i].score;
        candidates[i].index = i; // 记录原始输入顺序
    }
    fin.close();

    // 输出所有选手信息
    cout << "Applicants:" << endl;
    for (int i = 0; i < n; i++) {
        print(candidates[i]);
    }
    cout << "-------------------------" << endl;

    int line;           // 面试分数线
    person* interviewArr = nullptr; // 面试人员数组
    int interviewNum;   // 面试人数

    // 调用函数确定分数线和面试人员
    scoreline(candidates, n, m, line, interviewArr, interviewNum);

    // 输出面试信息
    cout << line << " " << interviewNum << endl;
    for (int i = 0; i < interviewNum; i++) {
        print(interviewArr[i]);
    }

    // 释放动态内存
    delete[] candidates;
    delete[] interviewArr;

    return 0;
}

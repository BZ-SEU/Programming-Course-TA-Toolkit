#include <iostream>
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <cstdio> // 用于sprintf

// 定义person结构体
struct person {
    int no;
    int score;
};

// 函数声明
void print(person* parr, int len);
void sortPersons(person* parr, int n);
int scoreLine(person* parr, int n, int m, int& interviewnum);

// 排序函数
void sortPersons(person* parr, int n) {
    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - 1 - i; ++j) {
            if (parr[j].score < parr[j + 1].score ||
                (parr[j].score == parr[j + 1].score && parr[j].no > parr[j + 1].no)) {
                person temp = parr[j];
                parr[j] = parr[j + 1];
                parr[j + 1] = temp;
            }
        }
    }
}

// 打印函数
void print(person* parr, int len) {
    if (len <= 0) {
        std::cout << "暂无选手信息！" << std::endl;
        return;
    }
    std::cout << std::setw(10) << "报名号" << std::setw(10) << "笔试成绩" << std::endl;
    std::cout << "-------------------------" << std::endl;
    for (int i = 0; i < len; ++i) {
        std::cout << std::setw(10) << parr[i].no
            << std::setw(10) << parr[i].score << std::endl;
    }
}

// 分数线计算函数
int scoreLine(person* parr, int n, int m, int& interviewnum) {
    interviewnum = (m * 3) / 2;
    interviewnum = (interviewnum > n) ? n : interviewnum;
    if (n == 0) {
        interviewnum = 0;
        return 0;
    }
    sortPersons(parr, n);
    int line = (interviewnum == 0) ? 0 : parr[interviewnum - 1].score;
    return line;
}

int main() {
    try {
        std::ifstream fin("volunteer.in");
        if (!fin.is_open()) {
            throw std::runtime_error("无法打开数据文件volunteer.in，请检查文件路径！");
        }

        int n, m;
        fin >> n >> m;
        if (n <= 0 || m <= 0) {
            throw std::invalid_argument("报名人数或计划录取人数不能为非正数！");
        }

        person* parr = new person[n];
        for (int i = 0; i < n; ++i) {
            fin >> parr[i].no >> parr[i].score;
            if (parr[i].score < 0 || parr[i].score > 100) {
                char numBuf[10];
                sprintf_s(numBuf, "%d", i + 1);
                std::string errMsg = "笔试成绩需在0-100之间，第";
                errMsg += numBuf;
                errMsg += "位选手成绩非法！";
                throw std::out_of_range(errMsg);
            }
        }
        fin.close();

        std::cout << "===== 所有报名选手原始信息 =====" << std::endl;
        print(parr, n);
        std::cout << std::endl;

        int interviewnum;
        int line = scoreLine(parr, n, m, interviewnum);

        std::cout << "===== 面试选拔结果 =====" << std::endl;
        std::cout << "计划录取人数：" << m << std::endl;
        std::cout << "面试人数：" << interviewnum << std::endl;
        std::cout << "面试分数线：" << line << std::endl;
        std::cout << "\n===== 面试人员名单 =====" << std::endl;
        print(parr, interviewnum);

        delete[] parr;
        parr = nullptr;
    }
    catch (const std::exception& e) {
        std::cerr << "程序运行错误：" << e.what() << std::endl;
        return 1;
    }

    return 0;
}

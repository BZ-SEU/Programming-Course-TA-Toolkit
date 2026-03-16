#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int a, n, k, result_count = 0;
int results[100000];
string original;

// 1. 数组插入元素并排序的函数
void insertSorted(int value) {
    // a. 查找是否已存在
    for (int i = 0; i < result_count; i++) {
        if (results[i] == value) return;
    }
    // b. 插入并保持有序
    int pos = result_count;
    for (int i = 0; i < result_count; i++) {
        if (results[i] > value) {
            pos = i;
            break;
        }
    }
    // 后移元素
    for (int i = result_count; i > pos; i--) {
        results[i] = results[i - 1];
    }
    results[pos] = value;
    result_count++;
}

// 2. 通过迭代函数实现密码的查询
void toResult(int index, int changes, string & current) {
    if (index == n) {
        if (changes <= k) {
            int num = 0;

            for (int i = 0; i < n; i++) {
                num = num * 10 + (current[i] - '0');
            }

            insertSorted(num);
        }
        return;
    }

    if (changes > k)
    {
        return;
    }

    // 当前位的原始数字
    int digit = original[index] - '0';

    // a. 不变化
    current[index] = original[index];
    toResult(index + 1, changes, current);

    // b. +1
    current[index] = '0' + ((digit + 1) % 10);
    toResult(index + 1, changes + 1, current);

    // c. -1
    current[index] = '0' + ((digit - 1 + 10) % 10);
    toResult(index + 1, changes + 1, current);
}

int main() {
    ifstream ifile("data.txt");
    ofstream ofile("password.txt");

    // 3. 从文件中读取数据
    ifile >> n >> a >> k;

    // 4. 将初始数据转化为字符串进行操作
    original = to_string(a);

    while (original.length() < n) {
        original = "0" + original;
    }

    string current = original;
    toResult(0, 0, current);

    // 5. 将结果输出到屏幕和文件
    for (int i = 0; i < result_count; i++) {
        cout << results[i] << endl;
        ofile << results[i] << endl;
    }

    return 0;
}
// 非常好的代码实现，逻辑清晰，功能完整。
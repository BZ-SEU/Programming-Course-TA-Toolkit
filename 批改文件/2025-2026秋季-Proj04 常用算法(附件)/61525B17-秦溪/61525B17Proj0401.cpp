#include <iostream>
#include <fstream>
#include <cmath>
#include <vector>
#include <algorithm>

using namespace std;

// 判断是否为素数
bool isPrime(int n) {
    if (n < 2) return false;
    for (int i = 2; i <= sqrt(n); ++i) {
        if (n % i == 0) return false;
    }
    return true;
}

// 计算反序数
int reverseNum(int n) {
    int rev = 0;
    while (n > 0) {
        rev = rev * 10 + n % 10;
        n /= 10;
    }
    return rev;
}

int main() {
    const int LIMIT = 1000;
    vector<int> reversiblePrimes;

    // 查找1000以内的可逆素数
    for (int num = 2; num < LIMIT; ++num) { //！ 可排除2以外的偶数，提高效率
        if (isPrime(num)) {
            int rev = reverseNum(num);
            // 避免重复（仅当反序数大于原数时记录，最后再补全反序数）
            if (rev > num && rev < LIMIT && isPrime(rev)) {     //？ cond有误，导致少结果数据：2，3，5，7，11，31
                reversiblePrimes.push_back(num);
                reversiblePrimes.push_back(rev);
            }
        }
    }

    // 排序结果
    sort(reversiblePrimes.begin(), reversiblePrimes.end());
    int count = reversiblePrimes.size();

    // 输出到屏幕
    cout << "1000以内的可逆素数（共" << count << "个）：" << endl;
    for (int i = 0; i < count; ++i) {
        cout << reversiblePrimes[i] << "\t";
        if ((i + 1) % 5 == 0) cout << endl; // 每5个数字换行
    }
    cout << endl;

    // 输出到res.txt文件
    ofstream outFile("res.txt");
    if (outFile.is_open()) {
        outFile << "1000以内的可逆素数（共" << count << "个）：" << endl;
        for (int i = 0; i < count; ++i) {
            outFile << reversiblePrimes[i] << "\t";
            if ((i + 1) % 5 == 0) outFile << endl;
        }
        outFile.close();
        cout << "结果已保存到res.txt" << endl;
    }
    else {
        cerr << "无法打开文件res.txt" << endl;
    }

    return 0;
}
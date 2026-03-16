#include <iostream>
#include <vector>
using namespace std;

// 递归函数：求正整数 n 的所有质因子（从 j 开始试除）
// 参数：n 是待分解的数，j 是当前试除的起始整数（从 2 开始）
void Primefactor(int n, int j) {
    // 基础情况：n == 1，无法再分解，递归结束
    if (n == 1) {
        return;
    }

    // 尝试用 j 去整除 n
    if (n % j == 0) {
        // j 是一个质因子
        cout << j << " ";
        // 继续分解 n / j，仍从 j 开始（因为质因子可能重复）
        Primefactor(n / j, j);
    }
    else {
        // j 不是因子，尝试下一个数 j+1
        Primefactor(n, j + 1);
    }
}

int main() {
    // 定义测试数组
    vector<int> arr = { 1, 29, 78, 224, 323 };

    // 遍历数组，对每个元素进行质因子分解
    for (int num : arr) {
        cout << num << ": ";
        if (num == 1) {
            // 特殊情况：1 没有质因子
            cout << endl;
            continue;
        }
        Primefactor(num, 2);  // 从 2 开始试除
        cout << endl;
    }

    return 0;
}

// 【简答题解答】

// a) 本题中求的是质因子，但并没有判断质数（素数）的过程，你认为程序中是否需要加判断质数（素数）的步骤？为什么？
//    答：不需要。原因如下：
//    - 虽然我们没有显式判断某个数是否为质数，
//    - 但由于我们是从最小的可能因子（2）开始逐个试除，
//    - 且每次只在能整除时才输出 j 并继续分解 n/j，
//    - 所以最终输出的每一个 j 必然是质数。
//    - 例如：对于 78，先被 2 整除 → 78/2=39；然后 39%2!=0，跳过；
//      接着 39%3==0 → 输出 3，继续分解 13；13%3!=0,...→ 输出 13。
//    - 因此，算法通过“从小到大试除”保证了只能找到质因子，无需额外判断。

// b) 若输出结果格式为：124: 2 * 2 * 31，如何修改代码？简述设计思路。
//    答：可以修改输出逻辑，在输出每个因子时加上星号。
//    设计思路：
//    - 使用一个标志变量（如 first），记录是否是第一个因子。
//    - 第一个因子不加星号，后续每个因子前加 "* "。
//    - 或者：先收集所有因子到数组，再统一格式化输出。
//
//    修改示例（简化版）：
//    void Primefactor(int n, int j, bool& first) {
//        if (n == 1) return;
//        if (n % j == 0) {
//            if (!first) cout << " * ";
//            cout << j;
//            first = false;
//            Primefactor(n / j, j, first);
//        } else {
//            Primefactor(n, j + 1, first);
//        }
//    }
//
//    主函数调用时传入 first=true。
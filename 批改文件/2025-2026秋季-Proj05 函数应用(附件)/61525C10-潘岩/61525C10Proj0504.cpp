#include <iostream>
using namespace std;

// 递归函数：求n的质因子，从j开始试除
void Primefactor(int n, int j) {
    // 递归终止条件：n为1时无法分解
    if (n == 1) {
        return;
    }

    // 情况a：n能被j整除（j是质因子）
    if (n % j == 0) {
        cout << j << " ";          // 输出当前质因子
        Primefactor(n / j, j);     // 继续分解n/j，从j开始试除（允许重复因子）
    }
    // 情况b：n不能被j整除，试除下一个数
    else {
        Primefactor(n, j + 1);     // 从j+1开始继续试除
    }
}

int main() {
    // 定义测试数组
    int arr[] = { 1, 29, 78, 224, 323 };

    // 对数组中每个元素求质因子
    for (int i = 0; i < 5; i++) {
        int num = arr[i];
        cout << num << ": ";
        // 从j=2开始递归分解
        Primefactor(num, 2);
        cout << endl;
    }

    return 0;
}

/*
a) 程序中不需要额外添加判断质数的步骤。理由如下：
   递归过程中，j从2开始递增试除，能被j整除的n必然满足j是质因子。
   因为若j是合数，其质因子一定小于j，而程序已经从更小的数开始试除过，
   若n能被j的质因子整除，会在更早的递归步骤中被分解，因此能整除n的j必为质数。

b) 
   1. 在Primefactor函数中增加一个参数（如引用类型的标志位），标记是否是第一个质因子。
   2. 当输出第一个质因子时直接输出数字，后续质因子前先输出" * "。
   3. 示例实现片段：
      void Primefactor(int n, int j, bool& is_first) {
          if (n == 1) return;
          if (n % j == 0) {
              if (!is_first) cout << " * ";
              cout << j;
              is_first = false;
              Primefactor(n/j, j, is_first);
          } else {
              Primefactor(n, j+1, is_first);
          }
      }
   4. 在main函数中调用时初始化is_first为true：
      bool first = true;
      Primefactor(num, 2, first);

    但递归做这道题明显是浪费空间的，完全可以转为递推
*/
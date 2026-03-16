# Proj04 参考答案

## 题目 1

### 题目描述

找出1000以内的所有可逆素数（一个素数，其数字反序后仍为素数）；

统计可逆素数的个数；

将结果以合适格式输出到屏幕和文件res.txt中；

可逆素数解释如下：

1. 可逆素数：素数p，其数字反序后得到的数q也是素数；
2. 例如：13是素数，反序后31也是素数，所以13是可逆素数；
3. 注意：反序操作需要将数字转换为字符串或通过数学运算实现；
4. 需要处理边界情况：如2、3、5、7、11等。

### 解题思路

1. 素数判断：实现一个判断素数的函数
2. 数字反序：实现一个将整数反序的函数
3. 主算法：
    - 遍历2到1000的所有整数
    - 对每个素数，计算其反序数
    - 判断反序数是否为素数
    - 如果是，则记录这个可逆素数
4. 输出格式：将结果以每行固定数量的格式输出

### 参考代码

```cpp
#include <iostream>
#include <fstream>
#include <cmath>
#include <iomanip>

using namespace std;

// 判断是否为素数
bool isPrime(int n) {
    if (n <= 1) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    
    int limit = sqrt(n);
    for (int i = 3; i <= limit; i += 2) {
        if (n % i == 0) return false;
    }
    return true;
}

// 计算数字的反序数
int reverseNumber(int n) {
    int reversed = 0;
    while (n > 0) {
        reversed = reversed * 10 + n % 10;
        n /= 10;
    }
    return reversed;
}

int main() {
    const int MAX_PRIMES = 200; // 估计1000以内的可逆素数不会超过200个
    int reversiblePrimes[MAX_PRIMES];
    int count = 1;
    reversiblePrimes[0] = 2; // 已知2是可逆素数
    
    // 找出1000以内的所有可逆素数
    for (int i = 3; i < 1000; i=i+2) {
        if (isPrime(i)) {
            int reversed = reverseNumber(i);
            if (isPrime(reversed)) {
                if (count < MAX_PRIMES) {
                    reversiblePrimes[count] = i;
                    count++;
                }
            }
        }
    }
    
    // 输出到屏幕
    cout << "1000以内的可逆素数有 " << count << " 个：" << endl;
    cout << "它们是：" << endl;
    
    for (int i = 0; i < count; i++) {
        cout << setw(4) << reversiblePrimes[i];
        if ((i + 1) % 10 == 0) cout << endl;
    }
    cout << endl;
    
    // 输出到文件
    ofstream outFile("res.txt");
    if (outFile.is_open()) {
        outFile << "1000以内的可逆素数有 " << count << " 个：" << endl;
        outFile << "它们是：" << endl;
        
        for (int i = 0; i < count; i++) {
            outFile << setw(4) << reversiblePrimes[i];
            if ((i + 1) % 10 == 0) outFile << endl;
        }
        outFile << endl;
        outFile.close();
        cout << "结果已保存到文件 res.txt" << endl;
    } else {
        cout << "无法打开文件 res.txt" << endl;
    }
    
    return 0;
}
```

### 结果示例

```bash
1000以内的可逆素数有 56 个：
它们是：
   2   3   5   7  11  13  17  31  37  71
  73  79  97 101 107 113 131 149 151 157
 167 179 181 191 199 311 313 337 347 353
 359 373 383 389 701 709 727 733 739 743
 751 757 761 769 787 797 907 919 929 937
 941 953 967 971 983 991
结果已保存到文件 res.txt
```

# 程序优化建议

素数判断优化：
- 只需检查到√n即可，因为如果n有因数，大于√n的因数必然对应一个小于√n的因数。
- 排除偶数（除了2）。

反序数计算：
- 注意处理个位数为0的情况（但素数不可能以0结尾）。
- 反序数可能大于原数（如13→31）。

输出格式：
- 这道题没有规定具体的格式，但是我们还是需要控制好格式的。可以使用setw控制输出宽度。
- 每行输出固定数量（如10个）的数字，提高可读性。

文件操作：
- 有同学忘记了将结果输出到文件，或者忘记将结果输出到屏幕，需要认真审题。
- 完成后关闭文件，防止资源泄漏。

## 题目 2

### 题目描述

求解形如 ax³ + bx² + cx + d = 0 的一元三次方程。

已知条件：a,b,c,d为实数，方程有三个不同实根，根的范围在`[-10,10]`，根与根之差的绝对值≥1

使用二分法求解，精度要求：|f(x)| < 10⁻⁶

输入系数a,b,c,d，由小到大输出三个实根

### 解题思路

函数定义：定义计算三次方程值的函数 f(x) = ax³ + bx² + cx + d

区间搜索：以步长1遍历`[-10,10]`区间，寻找函数值变号的区间

二分法求根：在函数值变号的区间内使用二分法精确求解

结果输出：将三个根按从小到大顺序输出

### 参考代码

```cpp
#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

// 计算函数值 f(x) = a*x^3 + b*x^2 + c*x + d
double f(double x, double a, double b, double c, double d) {
    return a*x*x*x + b*x*x + c*x + d;
}

int main() {
    double a, b, c, d;
    cout << "请输入一元三次方程的系数 a, b, c, d: ";
    cin >> a >> b >> c >> d;
    
    const int MAX_ROOTS = 10; // 假设最多10个候选根（实际最多3个）
    double roots[MAX_ROOTS];  // 存储根的数组
    int rootCount = 0;        // 实际找到的根的数量
    
    // 以步长1遍历区间[-10,10]，寻找根存在的子区间
    for (int i = -10; i < 10 && rootCount < MAX_ROOTS; i++) {
        double x1 = i;
        double x2 = i + 1;
        double y1 = f(x1, a, b, c, d);
        double y2 = f(x2, a, b, c, d);
        
        // 检查左端点是否为根
        if (fabs(y1) < 1e-6) {
            roots[rootCount++] = x1;
            continue;  // 已找到一个根，继续搜索
        }
        
        // 检查右端点是否为根
        if (fabs(y2) < 1e-6) {
            roots[rootCount++] = x2;
            i++;  // 跳过下一个区间，因为右端点已是根
            continue;
        }
        
        // 如果函数值异号，说明区间内有根
        if (y1 * y2 < 0) {
            double left = x1, right = x2;
            double mid;
            
            // 使用二分法精确求根
            while (right - left > 1e-6) {
                mid = (left + right) / 2;
                double y_mid = f(mid, a, b, c, d);
                
                if (fabs(y_mid) < 1e-6) {
                    break;  // 找到精确根
                }
                
                if (y1 * y_mid < 0) {
                    right = mid;
                } else {
                    left = mid;
                }
            }
            
            roots[rootCount++] = mid;
        }
    }
    
    // 输出结果
    cout << "方程的根为: ";
    for (int i = 0; i < rootCount; i++) {
        cout << fixed << setprecision(6) << roots[i] << " ";
    }
    cout << endl;
    
    return 0;
}
```

### 解答问题
#### 正确性：如何考虑"方程的根在迭代区间的端点"情况？

在遍历每个长度为1的区间时，首先检查左端点`x1`是否为根（fabs(y1) < 1e-6）

如果是，则记录该根，并继续搜索下一个区间

然后检查右端点`x2`是否为根

如果是，则记录该根，并跳过下一个区间（因为下一个区间的左端点就是这个根）

这样确保了不会漏掉任何根，也不会重复记录同一个根。

#### 提高效率方案

- **剪枝方法**：在循环遍历区间时，一旦我们收集到三个根，就可以立即跳出循环，不再检查剩余的区间。这是因为题目明确有三个根，且每个长度为1的区间最多一个根（因为根间隔>=1）。所以我们最多检查三个区间就可以找到三个根。
- 
- **利用导数**：通过计算函数的导数，可以更快地定位可能存在根的区间，减少不必要的计算。具体地说，计算f'(x) = 3ax² + 2bx + c，找到导数的零点，这些点将函数划分为单调区间，从而更有效地定位根所在区间。

- **改进求根方法**：对于已经确定存在根的区间，可以使用更高效的数值方法（可能会在高等数学分析/数值分析等课程中学到）如牛顿迭代法替代二分法，以加快收敛速度，尤其是在根附近时。

### 参考优化代码

```cpp
#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

// 计算函数值 f(x) = a*x^3 + b*x^2 + c*x + d
double f(double x, double a, double b, double c, double d) {
    return a*x*x*x + b*x*x + c*x + d;
}

// 计算导数值 f'(x) = 3a*x^2 + 2b*x + c
double df(double x, double a, double b, double c) {
    return 3*a*x*x + 2*b*x + c;
}

int main() {
    double a, b, c, d;
    cout << "请输入一元三次方程的系数 a, b, c, d: ";
    cin >> a >> b >> c >> d;
    
    const int MAX_ROOTS = 3; // 最多3个根
    double roots[MAX_ROOTS];  // 存储根的数组
    int rootCount = 0;        // 实际找到的根的数量
    
    // 优化1: 先求导数，找到极点，将搜索区间限制在极点之间
    double criticalPoints[2]; // 存储两个极点
    int criticalCount = 0;
    
    // 计算导数 f'(x) = 3a*x^2 + 2b*x + c 的根（极点）
    double discriminant = 4*b*b - 12*a*c;
    
    if (discriminant > 0) {
        // 有两个不同实根
        double sqrt_d = sqrt(discriminant);
        criticalPoints[0] = (-2*b - sqrt_d) / (6*a);
        criticalPoints[1] = (-2*b + sqrt_d) / (6*a);
        
        // 确保极点在[-10,10]范围内
        if (criticalPoints[0] < -10) criticalPoints[0] = -10;
        if (criticalPoints[1] > 10) criticalPoints[1] = 10;
        
        criticalCount = 2;
    } else if (fabs(discriminant) < 1e-10) {
        // 有一个重根
        criticalPoints[0] = -2*b / (6*a);
        if (criticalPoints[0] >= -10 && criticalPoints[0] <= 10) {
            criticalCount = 1;
        }
    }
    
    // 如果没有找到极点或只有一个极点，使用整个区间[-10,10]
    if (criticalCount == 0) {
        criticalPoints[0] = -10;
        criticalPoints[1] = 10;
        criticalCount = 2;
    } else if (criticalCount == 1) {
        // 如果只有一个极点，将其作为区间分割点
        criticalPoints[1] = 10;
        criticalCount = 2;
    }
    
    // 对极点排序
    if (criticalCount == 2 && criticalPoints[0] > criticalPoints[1]) {
        double temp = criticalPoints[0];
        criticalPoints[0] = criticalPoints[1];
        criticalPoints[1] = temp;
    }
    
    // 在极点划分的区间内搜索根
    double searchIntervals[3][2] = {
        {-10, criticalPoints[0]},
        {criticalPoints[0], criticalPoints[1]},
        {criticalPoints[1], 10}
    };
    
    // 优化2: 获得三个根后不再搜索（剪枝）
    for (int interval = 0; interval < 3 && rootCount < MAX_ROOTS; interval++) {
        double start = searchIntervals[interval][0];
        double end = searchIntervals[interval][1];
        
        // 检查区间端点是否为根
        if (fabs(f(start, a, b, c, d)) < 1e-6) {
            roots[rootCount++] = start;
            if (rootCount >= MAX_ROOTS) break;
        }
        
        if (fabs(f(end, a, b, c, d)) < 1e-6) {
            roots[rootCount++] = end;
            if (rootCount >= MAX_ROOTS) break;
        }
        
        // 在区间内搜索根
        int steps = 100; // 将区间分成100份进行搜索
        double stepSize = (end - start) / steps;
        
        for (int i = 0; i < steps && rootCount < MAX_ROOTS; i++) {
            double x1 = start + i * stepSize;
            double x2 = start + (i+1) * stepSize;
            double y1 = f(x1, a, b, c, d);
            double y2 = f(x2, a, b, c, d);
            
            // 如果函数值异号，说明区间内有根
            if (y1 * y2 < 0) {
                double left = x1, right = x2;
                double mid;
                
                // 使用二分法精确求根
                while (right - left > 1e-6) {
                    mid = (left + right) / 2;
                    double y_mid = f(mid, a, b, c, d);
                    
                    if (fabs(y_mid) < 1e-6) {
                        break;  // 找到精确根
                    }
                    
                    if (y1 * y_mid < 0) {
                        right = mid;
                    } else {
                        left = mid;
                    }
                }
                
                roots[rootCount++] = mid;
                
                // 优化2: 如果已经找到三个根，提前结束
                if (rootCount >= MAX_ROOTS) break;
            }
        }
    }
    
    // 输出结果
    cout << "方程的根为: ";
    for (int i = 0; i < rootCount; i++) {
        cout << fixed << setprecision(6) << roots[i] << " ";
    }
    cout << endl;
    
    return 0;
}
```

### 提醒

这道题大部分同学都做出来了，有小部分同学没有达到题目要求的精度，或者没有考虑根在区间端点的情况，需要认真审题。

另外，这道题虽然没有要求输出格式，但还是建议大家在输入输出时给出必要的提示信息，方便用户使用。

---

## 题目 3

### 题目描述

求解关于正整数p, q, r, s的不定方程：

<p>1/p + 1/q + 1/r + 1/s = 1</p>

约束条件：
- p, q, r, s 均为正整数
- 可以假设 p ≤ q ≤ r ≤ s（避免重复解）
- s ≥ r，且s通过计算获得而非枚举
- 需要处理除0等边界情况


### 解题思路

由于方程对称，可以假设 p ≤ q ≤ r ≤ s，这样可以避免重复解，同时缩小搜索范围。

搜索范围确定：

p的范围：由于p是最小的，且1/p ≤ 1，所以p ≥ 2。当p=2时，1/p=0.5，剩下0.5需要分配给q,r,s；当p=3时，1/p≈0.333，剩下约0.667；p=4时，剩下0.75。实际上p的最大值是多少？
通过分析：如果p=5，则1/p=0.2，那么1/q+1/r+1/s=0.8，即使q=r=s=5，总和也只有0.6<0.8，所以p最大为4。

q的范围：对于给定的p，q的最小值是p，最大值可以通过类似分析得到。

r的范围：对于给定的p和q，r的最小值是q，最大值同样可以通过分析得到。

计算s的值：对于每一组(p, q, r)，可以通过变形方程计算s的值：s = 1 / (1 - 1/p - 1/q - 1/r)

### 参考代码

```cpp
#include<iostream>
#include<iomanip>
#include<cmath>
using namespace std;

int main() {
    int p, q, r, s, n = 0;

    for (p = 2; p <= 4; p++) {
        int maxq = ceil(3 / (1 - 1.0 / p));
        for (q = p; q <= maxq; q++) {

            if (1.0 / p + 1.0 / q >= 1)
                continue;

            int maxr = ceil(2 / (1 - 1.0 / p - 1.0 / q));
            for (r = q; r <= maxr; r++) {

                if (1.0 / p + 1.0 / q + 1.0 / r >= 1)
                    continue;

                
                long long A = 1LL * p * q * r;                     // 分子
                long long B = A - (1LL * q * r + p * r + p * q);   // 分母
                if (B <= 0) continue;
                if (A % B == 0) {//采用分数整除判断
                    s = A / B;
                    if (s >= r) {
                        cout << "solution:(" << p << "," << q << "," << r << "," << s << ")" << endl;
                        n++;
                    }
                }
            }
        }
    }

    cout << n << " integer solutions" << endl;
}
```

### 结果示例
```bash
solution:(2,3,7,42)
solution:(2,3,8,24)
solution:(2,3,9,18)
solution:(2,3,10,15)
solution:(2,3,12,12)
solution:(2,4,5,20)
solution:(2,4,6,12)
solution:(2,4,8,8)
solution:(2,5,5,10)
solution:(2,6,6,6)
solution:(3,3,4,12)
solution:(3,3,6,6)
solution:(3,4,4,6)
solution:(4,4,4,4)
14 integer solutions
```

### 程序问题与优化

1. **减少枚举参数**：对于本题，可以只枚举p, q, r，通过计算获得s，减少枚举次数，提高效率。

2. **缺少部分解**：有的同学在确定p和q的搜索范围时没有进行充分分析，导致遗漏了一些解。需要确保p, q, r的最大值计算正确，再进行枚举。如果不确定，可以适当扩大搜索范围，确保不遗漏解。

3. **增加了部分解**：还有的同学增加了不少解，也是因为搜索范围分析错误，导致搜索范围过大，导致出现了重复解或不符合条件的解。需要严格按照p ≤ q ≤ r ≤ s的条件进行枚举。如果不确定的话，也可以在输出结果时进行验证或去重处理。

4. **整数除法问题**： 在计算s时，有的同学直接使用整数除法，导致结果不准确。需要使用浮点数进行计算，然后再判断s是否为整数。这是初学C++时出现的问题，需要注意数据类型的选择，现在又出现了，正好提醒同学们基础知识的重要性。

5. **头文件包含**：很巧的是有几位同学忘记包含cmath头文件，导致fabs函数无法使用。按理说这时编译器会报错的，但是有的编译器可能会默认包含一些头文件，导致程序可以编译通过，但运行时会出错。建议大家养成良好的习惯，明确需要哪些头文件就包含哪些头文件。而且自己写完程序后，一定要在本地编译运行，确保没有问题再提交。


## 题目 4 （选做）

## 题目分析

问题背景：

宇宙射线侵蚀导致密码箱的密码发生了变化。

原密码是一个长度为n的数字串a，新密码相比原密码变化了t位数字，其中0 ≤ t ≤ k。

每位数字变化规则：在原有数字基础上增加或减少1（0减1变成9，9加1变成0）。

需要找出所有可能的新密码，并按从小到大顺序输出。

## 解题思路

1. **核心思路**：通过枚举所有 n 位数字，逐位检查是否满足 ±1 或不变的规则，并统计变化次数，从而筛选出所有合法的新密码。
2. **关键点**：
   - 将原密码转换为n位字符串（补前导0）
   - 对每一位数字，有三种可能：不变、加1、减1
   - 记录变化位数，不超过k
   - 生成的密码转换为整数（去掉前导0）并去重排序


## 参考代码

```cpp
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main() {
    ifstream fin("data.txt");
    ofstream fout("password.txt");

    int n, a, k;
    fin >> n >> a >> k;

    // 将原密码 a 转为 n 位字符串，不足补0
    string original = to_string(a);
    if (original.size() < (size_t)n) {
        original = string(n - original.size(), '0') + original;
    }

    int maxNum = 1;
    for (int i = 0; i < n; i++) maxNum *= 10;  // maxNum = 10^n

    // 暴力枚举 0 到 10^n - 1
    for (int num = 0; num < maxNum; num++) {
        // 把枚举的数字转为 n 位字符串
        string s = to_string(num);
        if (s.size() < (size_t)n) {
            s = string(n - s.size(), '0') + s;
        }

        // 判断是否合法
        int changes = 0;
        bool valid = true;

        for (int i = 0; i < n; i++) {
            int od = original[i] - '0';
            int nd = s[i] - '0';

            if (nd == od) {
                // 没变
            } else if (nd == (od + 1) % 10) {
                changes++;
            } else if (nd == (od + 9) % 10) { // od-1 (取模)
                changes++;
            } else {
                valid = false;  // 非法变化
                break;
            }
        }

        if (valid && changes <= k) {
            // 输出时自动去掉前导0
            int outputNum = stoi(s);
            cout << outputNum << endl;
            fout << outputNum << endl;
        }
    }

    fin.close();
    fout.close();
    return 0;
}
```

## 代码拓展（深度优先搜索）

一种常用的搜索算法是深度优先搜索（DFS）。深度优先搜索（DFS）是一种沿着一条路径不断向前探索、直到无法继续再回溯的图搜索/遍历算法。它通常用栈（或递归）实现，适合寻找路径、检测连通性和处理树/图的分层结构。

下面是使用DFS实现的参考代码：

```cpp
#include <iostream>
#include <fstream>
#include <string>
#include <cstring>

using namespace std;

// 最大可能密码数：3^6 = 729
const int MAX_PASSWORDS = 1000;


// 检查密码是否已存在
bool isPasswordExists(int num, int passwords[MAX_PASSWORDS], int passwordCount) {
    for (int i = 0; i < passwordCount; i++) {
        if (passwords[i] == num) {
            return true;
        }
    }
    return false;
}

// 插入密码到数组（保持有序）
void insertPassword(int num, int passwords[MAX_PASSWORDS], int &passwordCount) {
    // 检查是否已存在
    if (isPasswordExists(num, passwords, passwordCount)) {
        return;
    }
    
    // 找到插入位置
    int pos = passwordCount;
    for (int i = 0; i < passwordCount; i++) {
        if (passwords[i] > num) {
            pos = i;
            break;
        }
    }
    
    // 后移元素
    for (int i = passwordCount; i > pos; i--) {
        passwords[i] = passwords[i-1];
    }
    
    // 插入新元素
    passwords[pos] = num;
    passwordCount++;
}

// 深度优先搜索生成所有可能密码
void dfs(int pos, string current, int changes, const string &original, int n, int k, int passwords[MAX_PASSWORDS], int &passwordCount) {
    // 如果已经处理完所有位
    if (pos == n) {
        if (changes <= k) {
            // 将字符串转换为整数（自动去掉前导0）
            int num = stoi(current);
            insertPassword(num, passwords, passwordCount);
        }
        return;
    }
    
    // 如果已变化位数超过k，剪枝
    if (changes > k) return;
    
    int digit = original[pos] - '0';
    
    // 选择1：不变
    dfs(pos + 1, current + original[pos], changes, original, n, k, passwords, passwordCount);
    
    // 选择2：加1
    int new_digit1 = (digit + 1) % 10;
    dfs(pos + 1, current + to_string(new_digit1), changes + 1, original, n, k, passwords, passwordCount);
    
    // 选择3：减1
    int new_digit2 = (digit - 1 + 10) % 10;
    dfs(pos + 1, current + to_string(new_digit2), changes + 1, original, n, k, passwords, passwordCount);
}

int main() {
    int passwords[MAX_PASSWORDS]; // 存储所有可能的密码
    int passwordCount = 0;        // 当前密码数量
    string original;              // 原密码字符串
    int n, k;

    ifstream fin("data.txt");
    ofstream fout("password.txt");
    
    int a;
    fin >> n >> a >> k;
    
    // 将原密码转换为n位字符串，不足补前导0
    original = to_string(a);
    if (original.size() < n) {
        original = string(n - original.size(), '0') + original;
    }
    
    // 初始化密码数组
    passwordCount = 0;
    
    // 生成所有可能密码
    dfs(0, "", 0, original, n, k, passwords, passwordCount);
    
    // 输出结果
    for (int i = 0; i < passwordCount; i++) {
        cout << passwords[i] << endl;
        fout << passwords[i] << endl;
    }
    
    fin.close();
    fout.close();
    return 0;
}
```

除此之外，还可以采用广度优先搜索（BFS）的方法来实现类似的功能。BFS通常使用队列实现，适合寻找最短路径和层级遍历。感兴趣的同学可以查阅资料，自行尝试实现。

### 方法比较

这道题目中，DFS和BFS两种方法都可以实现，这两种方法各有优缺点：
- **简单枚举算法**：
  - 优点：思路最简单、实现最直白，完全迭代，不涉及复杂的数据结构。
  - 缺点：效率较低，尤其是当n和k较大时，可能会产生大量无效计算。
  - 适用场景：适合问题规模较小，且对效率要求不高的情况。
- **DFS**：
  - 优点：通过递归实现，代码结构清晰，易于理解。可以通过剪枝减少无效计算，提高效率。
  - 缺点：需要维护递归栈，可能会有栈溢出风险（不过在本题中不会发生，因为n和k比较小）。
  - 适用场景：适合需要生成所有组合或排列的情况，且问题规模适中。

这两种方法都会占用较大的内存空间来存储所有可能的密码，但由于n最大为6，k最大为6，总状态数为729，完全在可接受范围内。如果n和k更大，可能需要考虑其他优化方法，如剪枝、动态规划等。

### 优秀作业

上官赏同学采用**三进制枚举状态**的方法生成了所有可能的密码。

他把原密码补齐为 n 位字符串，每一位都有三种选择：0=不变、1=+1、2=−1。这样设定后，每一个状态就可以看作是一个 n 位的三进制数，从0到3^n−1进行枚举。如如 state = “102”₃ → 位置 0 不变、位置 1 加 1、位置 2 减 1。这是一个非常经典、非常通用的“位运算/进制表示状态空间”的思想，好处是减少复杂度、去掉递归和降低代码难度。

具体代码如下：

```cpp
#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <set>

using namespace std;

//transfer "a" to string(with 0)
string toNoDigitString(int n, int a) {
	string temp = to_string(a);
	while (temp.size() < n) {
		temp = "0" + temp;
	}
	return temp;
}

//change digit
char transformDigit(char digit, int operation) {
	int num = digit - '0';
	if (operation == 1) {// + 1
		return (num == 9 ? '0' : '0' + num + 1);
	}
	else {
		if (operation == 2) {// - 1
			return (num == 0 ? '9' : '0' + num - 1);
		}
		else {// unchange
			return digit;
		}
	}
}

int main() {
	ifstream input("data.txt");
	ofstream output("password.txt");
	//open file successfully?
	if (!input) { cout << "File open error!\n"; return 1; }
	//read file
	int n, a, k;
	input >> n >> a >> k;
	string original = toNoDigitString(n, a);
	set<int> password;//omg CSDN NB!
	cout << "原密码: " << original << endl;

	//prepare to caculate operation
	vector<int> possibility(n + 1, 1);// not (n, 1)		//? 就是为了计算 3的n次方？  pow(3,n) ,或递推，循环实现
	for (int i = 1; i <= n; i++) {
		possibility[i] = 3 * possibility[i - 1];
	}
	int total_possibility = possibility[n];
	cout << "总状态数: " << total_possibility << endl;

	//start
	for (int state = 0; state < total_possibility; state++) {
		//10-binary --> 3-binary -->every digit == operation
		string current = original;
		int changeCount = 0;
		// 将state看作一个三进制数
		// state的每一位表示对应位置的变化操作
		// 0: 不变, 1: 加1, 2: 减1
		int temp_state = state;
		for (int i = 0; i < n; i++) {//10-binary --> 3-binary
			int operation = temp_state % 3;
			temp_state /= 3;

			if (operation != 0) {//change digit
				changeCount++;
				current[i] = transformDigit(current[i], operation);
			}
		}
		if (changeCount <= k) {
			int temp = stoi(current);//字符串转整数，自动去除前导0
			password.insert(temp);//用set自动去重排序!
			// 调试输出
			//cout << "state= " << state << ", changes= " << changeCount << ", result= " << current << " -> " << temp << endl;
		}
	}
	//output
	for (int pwd : password) {//wc还有这种语法
		cout << pwd << endl;
		output << pwd << endl;
	}
	input.close();
	output.close();

	return 0;
}
```

---

## 简答题1：阅读程序，回答问题

### 问题1: 牛顿迭代法求解方程

**参考答案：**  
完善代码：

(1) 处应填入牛顿迭代公式：x = x - (x*x + 10*cos(x)) / (2*x - 10*sin(x))

(2) 处应填入偏差判断条件：fabs(x - x_prev) < EPS

(3) 处应在迭代前保存当前x值：x_prev = x

计算精度提高方案：

减小EPS，如：EPS= 1e-10, 可提高精度，但增加计算量

修改代码：

在输出前进行验证，判断如果`fabs(x * x + 10 * cos(x))<1e-6` ，则x是方程的根；

可增加一个收敛标识变量`bSucc`，初值为0(或False)，迭代收敛时，设置为1（或True），根据`bSucc`，为真则标识迭代收敛输出结果，为假则表示迭代不收敛。

**提醒：**  

这道题大部分同学都答对了。对于大部分的算法，提高精度都可以采用减少收敛阈值来实现，但往往都会增加计算量，所以需要权衡。

而对于输出前的验证，是一个很好的方法。当一个逆向问题非常困难，而正向问题很容易解决时，可以通过正向问题来验证逆向问题的结果是否正确，这是以后程序设计中常用的方法。

### 问题2: 阅读程序，回答问题
**参考答案：**  
1.给出上述代码的运行结果，说明代码算法的功能：

选择排序算法实现原始数据的从大到小排序

结果：20 19 19 14 11 5 

2.修改代码后的结果分析：

代码执行结果不变。但如两个数一样大小，可能产生不必要的交换，影响代码效率。

3.修改代码后的结果分析：

程序代码无法实现排序功能。原因：k 为第i+1 趟的最大值，第3 行代码：
`if (a[i] != k){ t = k; k = a[i]; a[i] = t; }`
使`k`与`a[i]`交换，并不能完成`a[i]`与数组中第`i+1`项最大值的数组元素交换



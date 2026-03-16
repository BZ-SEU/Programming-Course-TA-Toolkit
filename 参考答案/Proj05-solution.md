# Proj05 参考答案

## 题目一

### 题目描述

使用 Jacobi 迭代方法求解二元一次线性方程组：

<i>a</i><sub>11</sub><i>x</i><sub>1</sub> + <i>a</i><sub>12</sub><i>x</i><sub>2</sub> = <i>b</i><sub>1</sub>

<i>a</i><sub>21</sub><i>x</i><sub>1</sub> + <i>a</i><sub>22</sub><i>x</i><sub>2</sub> = <i>b</i><sub>2</sub>

要求：

* 自定义函数
  `void Jacobi(double a11,double a12,double b1,double a21,double a22,double b2);`
* 误差 ε = 10⁻⁶，初值 x₁＝0、x₂＝0；
* 在 main() 中键盘输入参数并调用函数；
* 程序需在注释中说明设计思想、优化建议。

### 解题思路

Jacobi 迭代公式：

<i>x</i><sub>1</sub><sup>(<i>k</i>+1)</sup> = (<i>b</i><sub>1</sub> - <i>a</i><sub>12</sub><i>x</i><sub>2</sub><sup>(<i>k</i>)</sup>) / <i>a</i><sub>11</sub>

<i>x</i><sub>2</sub><sup>(<i>k</i>+1)</sup> = (<i>b</i><sub>2</sub> - <i>a</i><sub>21</sub><i>x</i><sub>1</sub><sup>(<i>k</i>)</sup>) / <i>a</i><sub>22</sub>

迭代步骤：

1. 初值设为 x₁(0)=0、x₂(0)=0；
2. 使用上轮的值计算下一轮；
3. 计算误差 error = max(|<i>x</i><sub>1</sub><sup>(<i>k</i>+1)</sup> - <i>x</i><sub>1</sub><sup>(<i>k</i>)</sup>|, |<i>x</i><sub>2</sub><sup>(<i>k</i>+1)</sup> - <i>x</i><sub>2</sub><sup>(<i>k</i>)</sup>|)
4. 当 error < 10⁻⁶ 时停止；
5. 输出结果。


## 参考代码

```cpp
#include <iostream>
#include <cmath>
using namespace std;

void Jacobi(double a11, double a12, double b1,
            double a21, double a22, double b2)
{
    // ----------- Step 1：判断秩（用于判断是否无解/无穷解） -----------
    double detA = a11 * a22 - a12 * a21; // 系数矩阵行列式

    // 对增广矩阵的"伪"判断方式：
    double detA1 = b1 * a22 - a12 * b2; 
    double detA2 = a11 * b2 - b1 * a21;

    // 无穷多解
    if (detA == 0 && detA1 == 0 && detA2 == 0) {
        cout << "无穷解" << endl;
        return;
    }

    // 无解
    if (detA == 0 && (detA1 != 0 || detA2 != 0)) {
        cout << "无解" << endl;
        return;
    }

    // ----------- Step 2：如果 a11 或 a22 为 0，则试图交换方程 -----------
    if (a11 == 0 || a22 == 0) {
        // 交换两行
        swap(a11, a21);
        swap(a12, a22);
        swap(b1, b2);

        // 如果仍然为 0，无法迭代
        if (a11 == 0 || a22 == 0) {
            cout << "无法用 Jacobi 求解（主对角为 0 且不可交换）" << endl;
            return;
        }
    }

    // ----------- Step 3：Jacobi 迭代（唯一解情况） -----------
    double x1 = 0, x2 = 0;
    double x1_new, x2_new;
    const double eps = 1e-6;
    double error = 1;
    int maxIter = 100000;

    for (int iter = 0; iter < maxIter && error > eps; iter++) {
        x1_new = (b1 - a12 * x2) / a11;
        x2_new = (b2 - a21 * x1) / a22;

        error = max(fabs(x1_new - x1), fabs(x2_new - x2));

        x1 = x1_new;
        x2 = x2_new;
    }

    cout << "x1 = " << x1 << "  x2 = " << x2 << endl;
}
int main()
{
    double a11, a12, b1, a21, a22, b2;

    cout << "请输入 a11 a12 b1 a21 a22 b2:" << endl;
    cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;

    Jacobi(a11, a12, b1, a21, a22, b2);
    return 0;
}

/*
设计思想说明：
1. Jacobi 迭代要求"用上一轮的所有旧值计算下一轮"，因此必须使用临时变量保存上一轮的 x1_old, x2_old。
2. 该函数采用 void 形式，只能在函数内部输出结果，因此主程序无法继续利用
   解的数值。更好的设计是让函数返回 double 或通过引用参数返回。
*/
```

### 测试用例与输出示例

```
{8, -3, 20, 6, 4, 36},  // x1 = 3.76 x2 = 3.36
{1, 2, 3, -1, -2, -3},  // 无穷解
{0, 2, 8, 3, -5, 10},   // x1 = 10 x2 =4
{-1, 2, 8, 3, 0, 6},    // x1 = 2 x2 = 5
{0, 3, 3, 5, 0, 1} ;    // x1 = 0.2 x2 = 1
```

### 如何修改以提高代码通用性/健壮性/完备性
- Jacobi 函数的参数设计可修改，如：
  - 迭代精度、最大迭代次数，（更好：采用数组，可求解多元一次方程）
  - 将方程解做为引用型参数
- 在Jacobi 函数中不cout 方程求解信息，通过函数的"参数、返回值"将求解结果返回调用处
- 增加对方程组无唯一解的判定

### 程序优化建议
- 大部分同学只能处理唯一解的情况，满足了题目中的测试案例，但没有满足其他的测试案例的要求。建议加强对无解/无穷解的判断
- 在 a11=0 或 a22=0 时，需要进行方程交换，避免除以 0 导致程序崩溃
- 如果不能实现无解/无穷解/交换方程的处理，至少需要在这些情况下给出提示，并退出程序，而不是让程序崩溃
- 同样的，对于这种需要让用户输入参数的程序，需要给出一定的输出提示词，而不是直接等待输入，避免用户不清楚需要输入什么。这个问题已经多次强调，请务必注意。

<div style="page-break-before:always"></div>

## 题目二

### 题目简述

一个小球从高度 **h** 落下，每次反弹高度 = **r × 上一次下落高度**（r 为反弹率）。
要求：

1. 编写函数 `double high(double h, double r, int i)`

   * 采用 **递推（非递归）** 方法
   * 采用 **递归** 方法
     
    求第 i 次反弹的高度
2. 输入：初始高度 h、反弹率 r、反弹次数 n
3. 输出：

   * 每次反弹高度
   * 小球下落 + 上升的总路程
4. 在代码注释中说明：

   * 递推与递归的设计思想
   * 哪个方法更好？理由是什么

## 解题思路

### （1）反弹高度计算公式

初始高度：<i>H</i><sub>1</sub> = <i>r</i> · <i>h</i>

一般情况：<i>H</i><sub><i>i</i></sub> = <i>h</i> · <i>r</i><sup><i>i</i></sup>


### （2）递推（非递归）思想

* 从第 1 次反弹开始：
  `height = h * r`
* 每往后一次反弹：
  `height *= r`
* 优点：

  * 无函数调用开销
  * 明确、不易出错
  * 速度快
* 缺点：

  * 要维护中间变量，不如递归表达式直观


### （3）递归思想

利用递归关系：<i>H</i><sub><i>i</i></sub> = <i>r</i> · <i>H</i><sub><i>i</i>-1</sub>

即：

```
high(h, r, i) = r * high(h, r, i - 1)
```

* 优点：代码简洁、数学形式清晰
* 缺点：层层调用，效率较低；大 i 时可能引发栈溢出


### （4）总路程计算

* 首次下落：`h`
* 每次反弹增加：

  * 上升 `H_i`
  * 下降 `H_i`
* 总路程：<i>S</i> = <i>h</i> + 2Σ<sub><i>i</i>=1</sub><sup><i>n</i></sup><i>H</i><sub><i>i</i></sub>

## 参考代码

递推（非递归）实现：

```cpp
#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

double high(double h, double r, int i)
{
    double height = h;
    for (int k = 0; k < i; k++)
        height *= r;
    return height;
}

int main()
{
    double h, r;
    int n;

    cout << "请输入初始高度 h，反弹率 r，反弹次数 n:" << endl;
    cin >> h >> r >> n;

    double sum = h;

    cout << left << setw(8) << "次数"
         << setw(15) << "总路程"
         << setw(15) << "反弹高度" << endl;

    for (int i = 1; i <= n; i++) {
        double H = high(h, r, i);
        sum += 2 * H;

        cout << left << setw(8) << i
             << setw(15) << sum
             << setw(15) << H
             << endl;
    }

    return 0;
}

/*
设计思想：
1. 递推法通过从第 1 次反弹开始逐步乘以 r 得到下一次高度，
   避免了递归带来的调用栈消耗。
2. 递推的本质是根据公式：Hi = h * r^i
*/
```

递归实现：

```cpp
#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

double high(double h, double r, int i)
{
    if (i == 1) return h * r;
    return r * high(h, r, i - 1);
}

int main()
{
    double h, r;
    int n;

    cout << "请输入初始高度 h，反弹率 r，反弹次数 n:" << endl;
    cin >> h >> r >> n;

    double sum = h;

    cout << left << setw(8) << "次数"
         << setw(15) << "总路程"
         << setw(15) << "反弹高度" << endl;

    for (int i = 1; i <= n; i++) {
        double H = high(h, r, i);
        sum += 2 * H;

        cout << left << setw(8) << i
             << setw(15) << sum
             << setw(15) << H
             << endl;
    }

    return 0;
}

/*
递归法设计思想：
1. H(i) = r * H(i - 1)，H(1) = h * r
2. 每次求得高度即可用于计算总路程
3. 输出三列：次数、总路程、反弹高度

递推 vs 递归：
- 递推效率更高，不需要调用栈，更适合本题。
- 递归代码更简洁，但大次数时效率较低。
*/
```

### 测试用例与输出示例

```
请输入初始高度 h，反弹率 r，反弹次数 n:
100 0.5 10
次数  总路程      反弹高度   
1       100            50
2       200            25
3       250            12.5
4       275            6.25
5       287.5          3.125
6       293.75         1.5625
7       296.875        0.78125
8       298.438        0.390625
9       299.219        0.195312
10      299.609        0.0976562
```

### 程序优化建议

- 这道题大部分同学做得较好，能完成基本的功能。
- 在输入输出格式上可以再优化一下，比如增加提示信息，输出对齐等。

<div style="page-break-before:always"></div>

## 题目三

### 题目简述

用 **梯形积分法** 近似计算函数 <i>f</i>(<i>x</i>)=1/<i>x</i> 在第一象限（<i>x</i> &gt; 0）区间 [<i>a</i>, <i>b</i>] 上的定积分 ∫<sub><i>a</i></sub><sup><i>b</i></sup> (1/<i>x</i>) d<i>x</i>。

要求：

* 自定义函数
  `int integral_trapez(double a,double b,double eps,double &result)`：

  * `a,b`：区间端点；
  * `eps`：精度阈值（比较两次不同分割下的结果差的绝对值）；
  * `result`：通过引用返回积分值；
  * 返回值为最终使用的分割数（1,2,4,8,…）。
* 规则/边界条件：

  * 若 `a <= 0` 或 `b <= 0` → **无解**；
  * 若 `b >= a`，积分值非负；若 `0 < b < a`，积分值为负（函数形式说明）；
* 分割数按 1,2,4,8,… 翻倍，直到 |<i>I</i><sub>new</sub> − <i>I</i><sub>old</sub>| &lt; eps。

### 解题思路

函数 <i>f</i>(<i>x</i>)=1/<i>x</i> 在第一象限连续（若端点&gt;0），积分的解析值是 ln|<i>b</i>| - ln|<i>a</i>|。但是题目要求用数值方法（梯形法）逼近，并用"分割数翻倍且比较相邻两次结果差"作为终止条件。

梯形法公式（<i>n</i> 等分）：

<i>I</i><sub><i>n</i></sub> = <i>h</i>(<i>f</i>(<i>a</i>)+<i>f</i>(<i>b</i>))/2 + <i>h</i>Σ<sub><i>i</i>=1</sub><sup><i>n</i>-1</sup><i>f</i>(<i>a</i>+<i>ih</i>)，其中 <i>h</i>=(<i>b</i>-<i>a</i>)/<i>n</i>

当 <i>n</i> 翻倍（<i>n</i>→2<i>n</i>）时，不必从头计算所有内点的函数值，可以 **复用已计算的点**，仅计算新增的中点，从而显著减少计算量。该优化实现见代码。

### 参考代码

示例代码：

```cpp
#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

int integral_trapez(double a, double b, double eps, double &result)
{
    if (a <= 0 || b <= 0) {
        return 0;   // 无解
    }

    int n = 1;                 // 初始分割数
    double h = (b - a) / n;    // 步长
    double fa = 1.0 / a;
    double fb = 1.0 / b;

    // 初次计算梯形面积
    double sum_internal = 0.0; 
    double I_prev = h * (0.5 * (fa + fb) + sum_internal);

    for (int k = 0; k < 50; k++)
    {
        int n_new = n * 2;
        double h_new = (b - a) / n_new;

        // 计算新增的中点
        double sum_mid = 0.0;
        for (int i = 1; i <= n; i++) {
            double x_mid = a + (2 * i - 1) * h_new;
            sum_mid += 1.0 / x_mid;
        }

        double sum_internal_new = sum_internal + sum_mid;
        double I_new = h_new * (0.5 * (fa + fb) + sum_internal_new);

        if (fabs(I_new - I_prev) < eps) {
            result = I_new;
            return n_new;  // 返回分割数
        }

        // 准备下一轮
        n = n_new;
        h = h_new;
        sum_internal = sum_internal_new;
        I_prev = I_new;
    }

    // 若未收敛，也返回当前最好结果
    result = I_prev;
    return n;
}

int main()
{
    double a = 1.0;
    double b[] = {3, 0, 10.65, 0.25, 10000, 1, -1};
    int m = 7;
    double eps = 1e-6;

    for (int i = 0; i < m; i++) {
        double res;
        int n = integral_trapez(a, b[i], eps, res);

        cout << "[" << a << ", " << b[i] << "]  ";

        if (n == 0) {
            cout << '\t' << "积分值：无解" << endl;
        } else {
            cout << '\t' << "积分值：" << res  << '\t'
                 << "   分割数：" << n << endl;
        }
    }

    return 0;
}
```

### 程序优化建议

- 这道题大部分同学做得很好，能完成基本的功能。
- 有些同学没有考虑 `a <= 0` 或 `b <= 0` 的边界情况，导致程序崩溃或输出错误结果。请务必注意输入的合法性检查。
- 可以复用已计算的内点函数值，避免重复计算，提高效率。

---

## 题目四（选做）

### 题目简述

编写递归函数：

```
void Primefactor(int n, int j);
```

从小到大输出正整数 n 的所有质因子。

要求：

* 若 n = 1，则无法继续分解，递归结束；
* 若 n > 1，从 j = 2 开始尝试整除；
* 若能整除 j，则输出 j，再继续分解 n/j；
* 若不能整除 j，则从 j+1 继续；
* 在主函数中，对数组 `{1, 29, 78, 224, 323}` 中的每个数输出全部质因子；
* 再输出格式为 `124 = 2 * 2 * 31` 的形式；
* 最后回答两个简答问题。


### 示例代码

```cpp
#include<iostream>
#include<iomanip>

void Prime_factor(int n, int j)
{
	if (n == 1)
		return;
	else {
		if (n % j == 0) {
			std::cout << '\t' << j;
			Prime_factor(n / j, j);			
		}
		else {
			Prime_factor(n, j+1);
		}
	}	
}

void Prime_factor1(int n, int j, bool bfirst=true)
{
	if (n == 1) {
		return;
	}		
	else {
		if (n % j == 0) {
			if (!bfirst)
				std::cout << " * ";
			std::cout << j;
			Prime_factor1(n / j, j, false);
		}
		else {
			Prime_factor1(n, j + 1, bfirst);
		}
	}
}

int main()
{
	//int arr[] = { 1, 2, 26, 124 };
	int arr[] = { 1, 29, 78, 224, 323 };
	int num = sizeof(arr) / sizeof(int);	

	// 调用递归函数 Prime_factor，求数组arr中每个元素的质因子并输出
	for (int i = 0; i < num; i++) {
		std::cout << std::left << arr[i] << ":" << std::right;
		Prime_factor(arr[i], 2);
		std::cout << std::endl;
	}
	std::cout << std::endl;
	for (int i = 0; i < num; i++) {
		std::cout << std::left << arr[i] << " = " << std::right;
		Prime_factor1(arr[i], 2);
		std::cout << std::endl;
	}

	return 0;
}

```

<div style="page-break-before:always"></div>

### 输出示例

```
1:
29:     29
78:     2       3       13
224:    2       2       2       2       2       7
323:    17      19

1 =
29 = 29
78 = 2 * 3 * 13
224 = 2 * 2 * 2 * 2 * 2 * 7
323 = 17 * 19
```

### 问答部分

本题中求的是质因子，但是并没有判断质数（素数）的过程，你认为程序中是否需要加判断质数（素数）的步骤，为什么？

- Ans:无需判断质数，因为调用Primefactor(n, 2)，从2 开始，保证所有质因子2都提取完，之后，提取所有质因子3，不可能再有含2，3 的因子，以此类推，无需判断质数过程

若输出结果格式为：124: 2 * 2 * 31， 如何修改代码？简述设计思路。

- Ans:可以设计一个函数：void Prime_factor1(int n, int j, bool bfirst=true)；该函数可以输出因子间的相乘符号 * ，并可对首个因子和后继因子做不同的处理，默认参数bool bfirst=true，表示是首个因子
- Main 函数调用：Primefactor1(n, 2)，默认参数为true

### 程序优化建议

1. 可以在 j*j > n 时停止尝试
   - 若 j 已大于 n 的平方根，那么 n 本身（若 >1）就是最后一个质因子。可减少大量重复尝试。
2. 避免从 2 每次递增到 j+1（线性试除）
    - 可只尝试 2 和奇数（3,5,7,...）来减少一半运算。
3. 输入 n = 1 的情况提前处理
    - 避免进入递归，提高可读性。


<div style="page-break-before:always"></div>

## 简答一

采用随机搜索法，求方程 <i>f</i>(<i>x</i>) = arctan <i>x</i> + <i>e</i><sup><i>x</i></sup> = 0 的在 [-1, 0] 根。

### 示例代码

```cpp
#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>

using namespace std;

// 在 [a, b] 范围内生成一个随机数
double rnd(double a, double b) {
    double r = rand() / (double)RAND_MAX;   // 0~1 的随机数
    return a + (b - a) * r;                 // 映射到 [a,b]
}

// 定义 f(x) = arctan(x) + e^x
double f(double x) {
    return atan(x) + exp(x);
}

// 随机搜索求方程 f(x)=0 的解
double Solve(double eps) {
    double up = 0.0, down = -1.0;
    double root = rnd(down, up);

    // 不断随机产生新的点，直到满足精度要求
    while (fabs(f(root)) > eps) {
        root = rnd(down, up);
    }
    return root;
}

int main() {
    // 设置随机数种子
    srand((unsigned int)time(0));

    double eps = 1e-4;
    double x = Solve(eps);

    cout << "The solution to the equation is: " << x << endl;

    return 0;
}
```

<div style="page-break-before:always"></div>

### 回答问题

若求解精度改为10<sup>-8</sup>，可能产生什么问题？ 分析原因，阐述算法修改思路。

- 原代码采用的 "随机搜索法"在 [-1, 0] 区间随机产生随机数测试是否满足 |<i>f</i>(<i>x</i>)| &lt; 10<sup>-4</sup>，效率低，若精度为 10<sup>-8</sup>，无法通过随机搜索找到方程的根。随机搜索很难到达精度要求，可以通过缩小搜索范围，如：二分法、逐步逼近法、牛顿迭代法求方程的根，提高算法效率。

- 将迭代区间做为函数参数，并控制最大迭代次数，算法通用性更好。

---

## 简答二

### 参考答案

上述程序的运行结果是什么？

- k=14

若将A 行改为static int a；上述程序的运行结果是什么？

- k=10

在上一问的修改基础上，若将B 行改为k+=f(::a);上述程序的运行结果是什么?

- k=6

分析上述代码中所有变量a 的生存期如何？

- 全局变量a：生命期为整个程序的运行期间
- f 函数中静态变量a：生存期为整个程序的运行期间
- main 函数中局部变量a：生存期为for 循环运行期间

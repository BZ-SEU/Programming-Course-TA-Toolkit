# Proj06 参考答案

## 题目 1

### 题目描述

判断数组的顺序。显示它是升序、降序、全等还是无序。

### 解题思路

设数组为 <i>a</i><sub>0</sub>, <i>a</i><sub>1</sub>, ..., <i>a</i><sub>n-1</sub>。

这题方法很多，一个小难点是判断升序、降序的情况。注意对所有 i 满足 <i>a</i><sub>i</sub> ≤ <i>a</i><sub>i+1</sub> 才算是升序，降序同理。下面是一些方法：

1. 统计升序对（<i>a</i><sub>i</sub> ≤ <i>a</i><sub>i+1</sub>）和降序对（<i>a</i><sub>i</sub> ≥ <i>a</i><sub>i+1</sub>）的个数。设其分别为 a 和 b。若 <i>a</i> = <i>n</i> - 1 则升序，若 <i>b</i> = <i>n</i> - 1 则为降序，若既是升序也是降序则为全等，否则为无序。2 个计数器已经够了，不需要为全等再设一个。
2. 假设既升序也降序，若出现 <i>a</i><sub>i</sub> > <i>a</i><sub>i+1</sub> 则升序不成立，若出现 <i>a</i><sub>i</sub> < <i>a</i><sub>i+1</sub> 则降序不成立。最后判断两个 flag 的值。同样两个标记即可。
3. 用多个循环，每个循环检查其中一种情况。不推荐，代码比较多。

这题的有序性很适合用枚举来表示，建议学习 `enum class` 的用法，和 `enum` 主要区别在于使用时强制需要增加 `EnumType::` 前缀（其中 `EnumType` 为类型名），并且是强类型的。

根据单一功能原则，`order` 函数只负责判断有序性并返回给调用者而不进行输出，因此需要在 `main` 里处理各枚举量对应的输出内容。用 `switch` 或 `if-else` 当然没问题，不过因为枚举值是连续整数（默认从 0 开始），可以用一个字符串数组存各个枚举值对应的输出内容，最为简洁。

### 参考代码

\#1 使用计数法，字符串数组存输出内容。

```cpp
#include <iostream>

enum ORDER_TYPE { ASC, DESC, UNORDERED, EQUAL };
ORDER_TYPE order(int *a, int len) {
    int asc_cnt = 0, desc_cnt = 0;
    for (int i = 1; i < len; i++) {
        if (a[i] >= a[i - 1]) asc_cnt++;
        if (a[i] <= a[i - 1]) desc_cnt++;
    }
    if (asc_cnt == len - 1 && desc_cnt == len - 1) return EQUAL;
    if (asc_cnt == len - 1) return ASC;
    if (desc_cnt == len - 1) return DESC;
    return UNORDERED;
}

int main() {
    const int n = 5;
    int a[n];
    for (int i = 0; i < n; i++)
        std::cin >> a[i];
    for (int i = 0; i < n; i++)
        std::cout << a[i] << '\t';
    ORDER_TYPE ord = order(a, n);
    const char *order_strings[] = {"升序", "降序", "无序", "相等"};
    std::cout << order_strings[ord] << std::endl;
    return 0;
}
```

\#2 使用 `enum class`。

```cpp
#include <iostream>

enum class ORDER_TYPE { ASC, DESC, UNORDERED, EQUAL };
ORDER_TYPE order(int *a, int len) {
    int asc_cnt = 0, desc_cnt = 0;
    for (int i = 1; i < len; i++) {
        asc_cnt += a[i] > a[i - 1];
        desc_cnt += a[i] < a[i - 1];
    }
    if (desc_cnt == 0 && asc_cnt == 0) return ORDER_TYPE::EQUAL;
    if (desc_cnt == 0) return ORDER_TYPE::ASC;
    if (asc_cnt == 0) return ORDER_TYPE::DESC;
    return ORDER_TYPE::UNORDERED;
}

int main() {
    const int n = 5;
    int a[n];
    for (int i = 0; i < n; i++)
        std::cin >> a[i];
    for (int i = 0; i < n; i++)
        std::cout << a[i] << '\t';
    ORDER_TYPE ord = order(a, n);
    const char *order_strings[] = {"升序", "降序", "无序", "相等"};
    std::cout << order_strings[static_cast<int>(ord)] << std::endl;
    return 0;
}
```

\#3 使用 `bool flag` 和 `switch`。

```cpp
#include <iostream>

enum ORDER_TYPE { ASC, DESC, UNORDERED, EQUAL };
ORDER_TYPE order(int *a, int len) {
    bool asc = true, desc = true;
    for (int i = 1; i < len; i++) {
        if (a[i] < a[i - 1]) asc = false;
        if (a[i] > a[i - 1]) desc = false;
    }
    if (asc && desc) return ORDER_TYPE::EQUAL;
    if (asc) return ORDER_TYPE::ASC;
    if (desc) return ORDER_TYPE::DESC;
    return ORDER_TYPE::UNORDERED;
}

int main() {
    const int n = 5;
    int a[n];
    for (int i = 0; i < n; i++)
        std::cin >> a[i];
    for (int i = 0; i < n; i++)
        std::cout << a[i] << '\t';
    ORDER_TYPE ord = order(a, n);
    switch (ord) {
    case ASC: std::cout << "升序"; break;
    case DESC: std::cout << "降序"; break;
    case UNORDERED: std::cout << "无序"; break;
    case EQUAL: std::cout << "相等"; break;
    }
    std::cout << std::endl;
    return 0;
}
```

\#4 使用单个计数变量，*但是只能判断严格升降序*。需要保证不会出现抵消的情况。

```cpp
#include <iostream>

enum class ORDER_TYPE { ASC, DESC, UNORDERED, EQUAL };
ORDER_TYPE order(int *a, int len) {
    int cnt = 0;
    for (int i = 1; i < len; i++) {
        if (a[i] > a[i - 1]) cnt++;
        else if (a[i] < a[i - 1]) cnt--;
        else cnt += len;
    }
    if (cnt == len * (len - 1)) return ORDER_TYPE::EQUAL;
    if (cnt == len - 1) return ORDER_TYPE::ASC;
    if (cnt == -len + 1) return ORDER_TYPE::DESC;
    return ORDER_TYPE::UNORDERED;
}

int main() {
    const int n = 5;
    int a[n];
    for (int i = 0; i < n; i++)
        std::cin >> a[i];
    for (int i = 0; i < n; i++)
        std::cout << a[i] << '\t';
    ORDER_TYPE ord = order(a, n);
    if (ord == ORDER_TYPE::ASC) std::cout << "升序\n";
    else if (ord == ORDER_TYPE::DESC) std::cout << "降序\n";
    else if (ord == ORDER_TYPE::UNORDERED) std::cout << "无序\n";
    else if (ord == ORDER_TYPE::EQUAL) std::cout << "相等\n";
    std::cout << std::endl;
    return 0;
}
```

### 提醒

> **常见错误**
> 1. 判断有序性没有保障*所有*相邻数对都满足。
> 2. 只使用单个计数变量，并且忽略了可能有多种组合带来同样的判断结果。例如：
>    ```cpp
>    void order(int a[], int len) {
>        int result = 0;
>        for (int i = 0; i < len - 1; i++) {
>            if (a[i] < a[i + 1]) result++;
>            else if (a[i] > a[i + 1]) result--;
>        }
>    }
>    ```
> 3. 本题不需要额外使用数组进行统计。
> 4. 这道题目大部分同学都做对了，说明对基本的数组操作已经比较熟练了。

## 题目 2

### 题目描述

编写一个 C++ 程序，对用户输入的正整数进行如下处理：

1. 将输入的正整数按位拆分，统计数字 0～9 各自出现的频度；
2. 根据统计结果，将出现过的数字去重后重新组合，生成一个没有重复数字的最大整数；
3. 输入必须为大于 0 的正整数，若输入非法（≤0），程序应提示重新输入，直到输入合法为止；
4. 要求设计函数 split，用于完成数字拆分和频度统计。

### 解题思路

1. 数字拆分与频度统计：
   使用取余运算 num % 10 获取最低位数字；
   使用整除运算 num /= 10 去掉最低位；
   每取出一位数字，就将对应的频度数组元素加 1；
   频度数组 freq\[10\] 下标 0～9 分别表示数字 0～9 出现的次数。

2. 生成“最大且不重复”的新整数（核心设计）
   设计思路说明（需在代码中注释）：
   要生成最大数，应优先使用数值大的数字；
   从 9 到 0 逆序遍历频度数组；
   若某个数字出现过（freq\[i\] > 0），则只使用一次该数字（去重）；

3. 通过 result = result * 10 + i 拼接到结果中；
   最终得到的整数即为所求。

### 参考代码

```cpp
#include <iostream>
using namespace std;

/*
函数功能：拆分正整数 num，统计 0~9 各数字出现的次数
参数说明：
num  —— 输入的正整数
freq —— 长度为 10 的数组，用于存储各数字出现频度
*/
void split(int num, int freq[]) {
    while (num > 0) {
        int digit = num % 10;  // 取最低位数字
        freq[digit]++;         // 对应数字频度加 1
        num /= 10;             // 去掉最低位
    }
}

int main() {
    int num;

    // 输入合法性检查
    while (true) {
        cout << "请输入一个大于0的正整数，位数不限：" << endl;
        cin >> num;
        if (num > 0)
            break;
        cout << "输入不合法，请重新输入！" << endl;
    }

    int freq[10] = {0};  // 频度数组初始化为 0

    // 调用拆分函数
    split(num, freq);

    // 输出频度统计结果
    cout << "频度统计结果：" << endl;
    cout << "数字\t频数" << endl;
    for (int i = 0; i < 10; i++) {
        if (freq[i] > 0) {
            cout << i << "\t" << freq[i] << endl;
        }
    }

    /*
    组合生成最大且没有重复数字的设计思路：
    1. 要使组合后的数字最大，应优先使用数值较大的数字；
    2. 从 9 到 0 逆序扫描频度数组；
    3. 若某个数字出现过（freq[i] > 0），则只使用一次该数字；
    4. 通过 result = result * 10 + i 的方式依次拼接，生成最终结果。
    */
    long long result = 0;
    for (int i = 9; i >= 0; i--) {
        if (freq[i] > 0) {
            result = result * 10 + i;
        }
    }

    cout << "组合后的最大数为： " << result << endl;

    return 0;
}
```

### 提醒

1. 输入检查不可省略：必须确保输入为大于 0 的正整数，否则程序逻辑不成立。
2. 频度数组必须初始化为 0：否则会出现随机值，导致统计错误。
3. 组合结果可能较大：使用 long long 类型存储组合后的结果，避免溢出。
4. 去重逻辑要明确：即使某数字出现多次，在组合时也只能使用一次。
5. 函数设计符合题目要求：split 函数只负责“拆分和统计”，不掺杂输出或其他逻辑，体现良好的模块化设计。

## 题目 3
### 问题描述

已知信号模型为：

<i>s</i>(<i>n</i>) = sin(<i>n</i>) + 0.1 ζ

其中：

- n 为序列编号，从 0 开始递增；
- ζ 为 \[-1, 1\] 区间内的随机数。

编程实现对该信号的生成、滤波及统计分析，具体要求如下：

1. 自定义函数 `CreateData`，生成 100 个经过滤波的信号数据。
   滤波规则为：对最近的 5 个未滤波信号取平均值。
2. 自定义函数 `Mean`，计算信号序列的均值；
3. 自定义函数 `Variance`，计算信号序列的方差；
4. 自定义函数 `StdDeviation`，计算信号序列的标准差；
5. 主函数完成信号生成、滤波及统计分析的测试；
6. 参考给定 `rnd` 函数格式，对所有自定义函数以注释形式说明功能、参数和返回值。

### 解题思路

1. 随机噪声的生成

   * 使用 `rand()` 结合给定公式生成 \[-1, 1\] 区间内的随机实数；
   * 噪声项乘以 0.1，叠加到 `sin(n)` 上。

2. 信号生成与滑动平均滤波
    * 使用数组保存**未滤波信号序列**；
    * 对信号进行 **5 点滑动平均滤波**：
    * 当 `n = 0` 时：生成 5 个信号点，取其均值作为第 0 个滤波结果；
    * 当 `n > 0` 时：生成 1 个新信号点，与其之前最近的 4 个未滤波信号求均值；
    * 共得到 100 个滤波后的信号数据。

3. 统计分析
   * 均值：所有信号数据之和除以数据个数；
   * 方差：各数据与均值差的平方的平均值；
   * 标准差：方差的平方根。

### 参考代码

```cpp
// 信号模滤波及分析

#include <iostream>
#include <ctime>
#include <cstdlib>
#include <iomanip>
#include <cmath>

using namespace std;

double rnd(double a, double b);					// 误差发生器
double s(int x);								// 信号发生器
void CreateData(double arr[], size_t len);
double Mean(double arr[], size_t len);
double Variance(double arr[], size_t len);
double StdDeviation(double arr[], size_t len);

int main()
{
	const size_t LEN = 100;
	double signal[LEN]{};

	// srand(unsigned(time(0)));
	CreateData(signal, LEN);
	double mean = Mean(signal, LEN);
	double v = Variance(signal, LEN);
	double sd = StdDeviation(signal, LEN);

	// 模拟信号及其分析结果输出
	for (size_t i = 0; i < LEN; ++i)
	{
		cout << std::setprecision(6) <<setw(11) << signal[i];
		if ((i + 1) % 10 == 0) cout << endl;
	}
	cout << "-------------------------\n";
	cout << "mean = " << mean << endl;
	cout << "Variance = " << v << endl;
	cout << "Standard Deviation = " << sd << endl;

	return 0;
}

/**
 * @brief      采用rand函数，产生[a,b]间的随机实数
 * @param a    随机数区间下限
 * @param b    随机数区间上限
 * @return     生成的随机数
**/
double rnd(double a, double b)
{
	return a + rand() * 1.0 / RAND_MAX * (b - a);
}

/**
 * @brief      信号发生器
 * @param x    序列中数字的整数编号
 * @return     模拟信号
**/
double s(int x)
{
	return sin(x * 1.0 / 50) + 0.1*rnd(-1,1);
}

/**
 * @brief      生成一组模拟信号
 * @param arr  存储信号数组名
 * @param len  信号个数
**/
void CreateData(double arr[], size_t len)
{
	double t[5]{}, sum = 0;
	for (size_t i = 0; i < 5; i++)
	{
		t[i] = s(0);
		sum += t[i];
	}
	arr[0] = sum / 5;
	size_t k = 0;
	for (size_t i = 1; i < len; i++)
	{
		double ns = s(i);				// 未滤波的第i个信号
		sum = sum - t[k] + ns;
		t[k] = ns;
		arr[i] = sum / 5;				// 已滤波的第i个信号
		k = (k + 1) % 5;				// 循环存储最近的5个信号
	}
}

/**
 * @brief      一组数据均值
 * @param arr  存储数据数组名
 * @param len  元素个数
 * @return     均值
**/
double Mean(double arr[], size_t len)
{
	double sum = 0;
	for (size_t j = 0; j < len; ++j) sum += arr[j];

	return sum / len;
}

/**
 * @brief      一组数据方差
 * @param arr  存储数据数组名
 * @param len  元素个数
 * @return     方差
**/
double Variance(double arr[], size_t len)
{
	double m = Mean(arr, len);
	double sum = 0;
	for (size_t j = 0; j < len; ++j)
	{
		sum += (arr[j] - m)* (arr[j] - m);
	}

	return sum / (len - 1);
}

/**
 * @brief      一组数据标准差
 * @param arr  存储数据数组名
 * @param len  元素个数
 * @return     标准差
**/
double StdDeviation(double arr[], size_t len)
{
	return sqrt(Variance(arr, len));
}

```

### 提醒

1. 可以设置随机数种子：使用 `srand(time(0))`，否则每次运行随机结果相同。
2. 滑动平均滤波的边界处理要符合题意：特别是 `n = 0` 时需要单独处理。

3. 函数职责要清晰：
   * `CreateData`：只负责信号生成与滤波；
   * `Mean / Variance / StdDeviation`：只负责统计计算。
   * 尽量不要把它们混淆在一起，以免增加函数复杂度。每个函数解决一个问题，是良好的设计习惯。

4. 方差与标准差公式不可混淆

   * 方差：平均平方偏差；
   * 标准差：方差的平方根。
   * 有同学问为什么方差是除以 `length` 而不是 `length - 1`，这是因为这里计算的是总体方差，而非样本方差。样本方差才需要除以 `length - 1`。大二概率论与数理统计课程会讲到。

5. 数组下标安全：为避免越界，未滤波数组应适当预留空间。
6. 有好多同学没有在代码中以注释的方式说明各个自定义函数功能、参数、返回值，或者格式不规范，可以学习一下相关格式，方便日后和他人合作。



## 简答题 1

### Q1

注意组合数（杨辉三角）的递推式。
+ `triangle[i][j] = 1;`
+ `triangle[i][j] = triangle[i - 1][j - 1] + triangle[i - 1][j];`
+ `int i = 0; i < numRows`
+ `int j = 0; j <= i`

### Q2

函数 `void printPascalTriangle(int numRows)` 定义中，
`int triangle[numRows][numRows];`
数组定义存在问题，数组大小不是编译期常量。

MSVC 会给出如下编译错误：
```txt
<source>(4): error C2131: expression did not evaluate to a constant
<source>(4): note: failure was caused by a read of a variable outside its lifetime
<source>(4): note: see usage of 'numRows'
```

#### 修改方案

- `int triangle[10][10];` 开一个足够大的数组。`5` 是不够大的。
- `const int N = 10; int triangle[N][N];` 同上，但是用常量。
- 动态二维数组，之后课堂内容涉及。注意要 `delete`。（这个方法以后会学到）

#### 完整代码

```cpp
#include <iostream>

void printPascalTriangle(int numRows) {
    int triangle[10][10]; // A sufficiently large array

    // 初始化三角形数组
    for (int i = 0; i < numRows; i++) {
        for (int j = 0; j <= i; j++) {
            if (j == 0 || j == i) {
                triangle[i][j] = 1;
            } else {
                triangle[i][j] = triangle[i - 1][j - 1] + triangle[i - 1][j];
            }
        }
    }

    // 输出杨辉三角
    for (int i = 0; i < numRows; i++) {
        for (int j = 0; j <= i; j++) {
            std::cout << triangle[i][j] << " ";
        }
        std::cout << std::endl;
    }
}

int main() {
    const int numRows = 5;
    printPascalTriangle(numRows);
    return 0;
}
```


## 简答题 2

### Q1

```cpp
#include <iostream>

int fun(int n) {
    static int cache[100];
    if (n <= 1 || n >= 100) return n;
    if (cache[n] != 0)      return cache[n];
    cache[n] = fun(n - 1) + fun(n - 2);
    return cache[n];
}

int main() {
    for (int i = 1; i < 8; ++i)
        std::cout << fun(i) << "\t";
    std::cout << '\n';
    return 0;
}
```

Output:

```
1       1       2       3       5       8       13
```

函数 `int fun(int n)` 作用：求取第 <i>n</i> 个斐波那契数（<i>1 ≤ n < 100</i>）。

简单解释一下代码。`fun` 内定义了 static 数组 `cache`，每个元素初始值为 0。函数调用时，先检查 `cache[n]` 是否为 0，不为 0 表示已经求过（因为斐波那契数是大于 0 的），直接返回。否则用递推关系求一下，把结果存到 `cache[n]`。

### Q2

采用求斐波那契数列的递归实现方案，与书上的递归实现方案相比，本题利用了一个静态数组存储已求得的斐波那契数：
```cpp
static int Cache[100];
```
这样，对求得的斐波那契数直接返回数组中的数据（Line 6），避免递归调用的开销。比如，求 `fib(5)` 时，上图左分支的递归调用 `fib(4)` 过程中，已将 `fib(0)` \~ `fib(3)` 存储在静态数组中（或是常量可直接返回），右分支的递归调用 `fib(3)` 时可直接利于数组中的数据。

使用一般的递归法，求解 <i>fib</i>(<i>n</i>) 的函数调用次数恰为 <i>fib</i>(<i>n</i>)，时间复杂度也为 <i>O</i>(<i>fib</i>(<i>n</i>))。但是有了缓存，复杂度降低至 <i>O</i>(<i>n</i>)，且不会重复求解。

对比递推法、递归法，可以发现带缓存的递归法兼有递推法的效率（不重复求解）和递归法的简洁（便于处理复杂的计算依赖关系）。这种方法在算法学习中可以考虑采用。当然，这里毕竟有函数调用开销，如果方便使用递推法还是用递推比较好。

> **常见错误**
> 注意一下这题函数中的 `cache` 静态变量，关注一下它的作用。递归的特点和开销不是本题的重点。

## 选做题

### 题目描述

给定一块高度为 (h) 的大奶酪，其上下表面分别位于 (z=0) 和 (z=h)，在奶酪内部存在若干个半径相同的球形空洞。空洞的球心坐标已知。

小老鼠 Jerry 位于奶酪下表面，它不能破坏奶酪实体，但可以：

* 从下表面进入与下表面相切或相交的空洞；
* 在相切或相交的空洞之间移动；
* 从与上表面相切或相交的空洞跑到奶酪上表面。

若存在一条由空洞构成的“连通路径”，使 Jerry 能从下表面到达上表面，则认为 Jerry 可以成功逃亡。


### 解题思路

1. 空间几何关系建模
* 每个空洞可抽象为一个图中的节点；
* 若两个空洞相切或相交，则在两个节点之间建立一条无向边；
* 若空洞与下表面相切或相交，则该空洞可作为起始节点；
* 若空洞与上表面相切或相交，则该空洞可作为终止条件。
> 本质上，这是一个 三维空间几何约束下的图连通性判定问题。

2. 相切或相交的判定条件

对于两个半径相同为 (r) 的球，其球心坐标分别为
(<i>x</i><sub>1</sub>, <i>y</i><sub>1</sub>, <i>z</i><sub>1</sub>)、(<i>x</i><sub>2</sub>, <i>y</i><sub>2</sub>, <i>z</i><sub>2</sub>)，若满足：

(<i>x</i><sub>1</sub> - <i>x</i><sub>2</sub>)<sup>2</sup> + (<i>y</i><sub>1</sub> - <i>y</i><sub>2</sub>)<sup>2</sup> + (<i>z</i><sub>1</sub> - <i>z</i><sub>2</sub>)<sup>2</sup> ≤ (2<i>r</i>)<sup>2</sup>

则两个球相交或相切，Jerry 可以在这两个空洞之间移动。

代码中通过比较平方距离避免了不必要的开方运算，提高效率。

### 参考代码

深度优先搜索（DFS）算法：

```cpp
#include <iostream>
#include <fstream>

struct point3D {
    double x, y, z;         // 球形洞中心点坐标
};

/**
 * @brief      判断两个空洞是否相切或相交
 * @param a,b  球形洞中心点坐标
 * @param r    球半径
 * @return     两个空洞相切或相交返回true，否则false
**/
bool judge(point3D a, point3D b, double r){
    double d;
    d=(a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z-b.z);
    if(d <= 4 * r * r){ 
	    return true;
    }
    else{ 
	    return false;
    }
}

/**
 * @brief           使用回溯算法判断是否存在逃亡路线,判断从x空洞是否可以找到通道
 * @param p                 一组球形洞中心点坐标
 * @param hnum              球形洞个数
 * @param r                 球半径
 * @param h                 奶酪厚度
 * @param visited           访问标识，已访问为true，否则为false
 * @param bachtrackpath     记录回溯路径（栈结构）
 * @param bnum              回溯节点个数
 * @return          可以找到通道，返回true，否则false
**/
bool way_out_dfs(int x, point3D p[], int hnum, double r, double h, bool visited[], int bachtrackpath[], int& bnum)
{
    // 终止递归：当前位置的空洞和上表面相切或相交
    if (p[x].z + r >= h) {
        bachtrackpath[bnum++] = x;
        return true;
    }
    for (int i = 0; i < hnum && bnum != 0; i++) {
        //已经搜索过了
        if (visited[i]) {
            continue;
        }
        //如果两个空洞相切或相交 那么构成一个连通块
        if (judge(p[x], p[i], r)) {
            visited[i] = true;
            bachtrackpath[bnum++] = i;
            if (way_out(i, p, hnum, r, h, visited, bachtrackpath, bnum))
                return true;
            else {
                // 撤销选择当前坐标(回溯)
                visited[i] = false;
                bnum--;
            }
        }
    }
    return false;
}

int main() {
    const int MAXHOLENUM = 1000;

    std::ifstream ifile("Jerry2.in");               // 测试时修改文件名
    if (!ifile) {
        std::cout << "file open fail!\n";
        return 1;
    }
    int T;                  // 测试数据组数
    ifile >> T;

    for(int j = 0; j < T; j++) {
        int n, h, r ;   // 空洞的数量，奶酪的高度和空洞的半径
        ifile >> n >> h >> r;
        
        point3D p[MAXHOLENUM]{};        
        for(int i = 0; i < n; i++){ // 读取空洞中心点坐标
			ifile >> p[i].x >> p[i].y >> p[i].z;
		}        
               
		//寻找所有符合要求的起始点，即和下表面相切或相交
        bool bRes = false;
        int backtrackpath[MAXHOLENUM]{};            // 回溯路径栈
        int bnum{};                                 // 回溯路径栈元素个数
        for(int i = 0; i < n && (!bRes); i++){	
			if (p[i].z <= r){
                bool visited[MAXHOLENUM]{};                                 // 访问标志                
                for (int i = 0; i < MAXHOLENUM; i++) visited[i] = false;    // 初始化访问标志
                visited[i] = true;
                backtrackpath[0] = i;               // 存储起始点
                bnum = 1;
	            bRes = way_out_dfs(i, p, n, r, h, visited, backtrackpath, bnum);
                if (bRes) break;                    // 找到一条路径即可
			}
		}      
        if(bRes){
			std::cout << "Yes\n" ;
		}
        else{
			std::cout << "No\n";
		}
    }
    ifile.close();
    return 0;
}
```

也可以用广度优先搜索（BFS）算法实现，思路类似。下面给出BFS的核心函数。
```cpp
/**
 * @brief           使用 BFS 判断是否存在逃亡路线
 * @param start             起始空洞编号
 * @param p                 一组球形洞中心点坐标
 * @param hnum              球形洞个数
 * @param r                 球半径
 * @param h                 奶酪厚度
 * @return                  可以找到通道返回 true，否则 false
 **/
bool way_out_bfs(int start, point3D p[], int hnum, double r, double h)
{
    bool visited[1000] = {false};

    // 使用顺序队列模拟 BFS
    int queue[1000];
    int front = 0, rear = 0;

    // 起点入队
    queue[rear++] = start;
    visited[start] = true;

    while (front < rear) {
        int x = queue[front++];

        // 若当前空洞与上表面相切或相交
        if (p[x].z + r >= h) {
            return true;
        }

        // 扩展相邻空洞
        for (int i = 0; i < hnum; i++) {
            if (!visited[i] && judge(p[x], p[i], r)) {
                visited[i] = true;
                queue[rear++] = i;
            }
        }
    }

    return false;
}
```

### 提醒

本题将**三维几何问题**与**图论连通性搜索**相结合：

* 几何条件决定图的边；
* DFS / 回溯用于连通性判定；
* 本质是一个“是否存在从下到上的连通路径”的问题。

这道题类似于数学建模中的空间路径规划问题，考察了空间几何关系的建模能力和图论算法的应用能力。难度较高，做对的同学较少，大家可以在空闲时多思考一下。

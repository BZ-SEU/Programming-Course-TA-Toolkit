# Proj03 参考答案

## 题目 1

### 题目描述

计算数列前 18 项之和：

其中分子与分母均满足斐波那契数列的性质：第 N（N>1）个数的分母是前一个数的分子；第 N 个数的分子是前一个数的分子与分母之和。

编写程序，计算并输出前 1~18 项的分数值之和。

要求：每行输出 6 个结果；每个结果保留 6 位小数。

### 解题思路

1. 分析规律：数列的第 1 项为 2/1。之后每一项的分子、分母进行递推。
2. 计算与输出：使用 `double` 类型存储分数值，每计算一项后累加，每 6 个结果换一行，使用 iomanip 控制输出格式（`fixed`、`setprecision(6)`）。
3. 循环设计：使用 `for` 循环从第 1 项到第 18 项；在循环中更新分子与分母的值并计算分数值。

### 参考代码

```cpp
#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    double numerator = 2, denominator = 1;  // 初始分子分母
    double sum = 0;                         // 累加和

    cout << fixed << setprecision(6);        // 设置小数位数

    for (int i = 1; i <= 18; i++) {
        double term = numerator / denominator;
        sum += term;
        cout << setw(12) << sum;             // 对齐输出

        if (i % 6 == 0) cout << endl;        // 每6个结果换行

        // 更新分子分母
        double temp = numerator;
        numerator = numerator + denominator;
        denominator = temp;
    }

    return 0;
}
```

### 结果示例

```bash
    2.000000    3.500000    5.166667    6.766667    8.358974    9.949357
   11.545692   13.142858   14.739603   16.336002   17.932578   19.529143
   21.125710   22.722276   24.318843   25.915409   27.511976   29.108542
```

这道题大部分同学做得很好。

需要注意的是，在Proj03的大部分题目中，采用递推技术，可以不用数组。当使用数组并没有给代码运行带来便利时，建议不要使用数组，以免增加代码复杂度和内存占用。

## 题目 2

### 题目描述

编程打印对称的字母金字塔图案，中间一行由键盘输入的字母决定。例如输入D（或d），则打印如下图形：

```
      A   
    B   B   
  C   C   C
D   D   D   D
  C   C   C
    B   B
      A
```


### 解题思路

设 <i>n</i> 为首尾字母的“距离”。例如输入 `D`，则 <i>n</i>=3。共有 <i>2n+1</i> 行。对第 <i>i</i> 行（<i>0 &le; i &le; 2n</i>），令 <i>k = n - |i-n|</i>，该行前导空格个数为 <i>2(n-k)</i>，接着打印 <i>k+1</i> 个字母，字母为 `65+k`（即 `'A'+k`）。按此方式，一个 for 循环即可。

也可以用两个 for 循环实现。

- 前导空格可用循环打印，也可用 `cout.width(...)` 或 `setw(...)`；记得随后输出空字符串使其生效。
- 每行末尾的尾随空格无关紧要。

### 参考代码

```cpp
#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    char c;
    cout << "请输入一个字母：";
    cin >> c;
    
    if (islower(c))
        c = toupper(c);
    else if (!isupper(c)) {
        cout << "Invalid input\n";
        return 0;
    }
    
    int n = c - 'A';
    
    // 上半部分（从A到输入字母）
    for (int i = 0; i <= n; i++) {
        // 输出前导空格
        cout << setw((n - i) * 2) << "";
        
        // 输出当前行的字母
        for (int j = 0; j <= i; j++) {
            cout << char('A' + i) << "   ";
        }
        cout << '\n';
    }
    
    // 下半部分（从输入字母到A）
    for (int i = n - 1; i >= 0; i--) {
        // 输出前导空格
        cout << setw((n - i) * 2) << "";
        
        // 输出当前行的字母
        for (int j = 0; j <= i; j++) {
            cout << char('A' + i) << "   ";
        }
        cout << '\n';
    }
    
    return 0;
}
```

根据图形上下三角形的特点，计算出空格和打印字符的个数，再利用abs函数，可优化代码，一个循环就可实现。

```cpp
#include <cmath>
#include <iomanip>
#include <iostream>
int main() {
    using namespace std;
    char c = 'd';
    cin >> c;
    if (islower(c))
        c = toupper(c);
    else if (!isupper(c)) {
        cout << "Invalid input\n";
        return 0;
    }
    int n = c - 'A';
    for (int i = 0; i <= n * 2; i++) {
        int k = n - abs(i - n);
        cout << setw((n - k) * 2) << ""; // Or using a for-loop
        for (int j = 0; j <= k; j++)
            cout << char('A' + k) << "   ";
        cout << '\n';
    }
    return 0;
}
```

### 程序优化

程序应该能接受大小写字母输入，并对非法输入进行提示。示例如下：

```cpp
if (islower(c))
    c = toupper(c);
else if (!isupper(c)) {
    cout << "Invalid input\n";
}
```

对于程序的大小写转换，有以下几种常见的方法。

1. 使用 `toupper` 函数（如上所示）。
2. 使用 ASCII 码值转换：
   ```cpp
   if (c >= 'a' && c <= 'z')
       c = c - ('a' - 'A');
   ```
3. 使用条件表达式：
   ```cpp
   c = (c >= 'a' && c <= 'z') ? (c - ('a' - 'A')) : c;
   ```
4. 使用位运算（仅限 ASCII）：
   ```cpp
    c = c & 0xDF; // 将小写字母转换为大写
    ```

---

## 题目 3

### 题目描述

从键盘输入一组整数，统计非正整数的个数和最小的两个数。当输入1时结束输入，然后输出统计结果。

要求：

- 统计输入的非正整数个数
- 找出最小的两个非正整数
- 当输入1时结束程序
- 处理各种边界情况（无输入、只有一个数等）

### 解题思路

数据结构设计：

- 计数器变量：记录非正整数的个数
- 最小值变量：存储当前最小的非正整数
- 次小值变量：存储当前第二小的非正整数

算法流程：

- 初始化阶段：设置计数器和最小值变量的初始值
- 输入循环：持续读取输入，直到遇到1为止
- 条件判断：
  - 如果是非正整数（≤0），则增加计数
  - 更新最小值和次小值
- 结果输出：根据统计结果格式化输出

### 伪代码示例

```
开始程序
    初始化 count = 0                      // 非正整数的计数器
    初始化 smallest = +∞                  // 最小值，初始为一个极大数（相当于 INT_MAX）
    初始化 secondSmallest = +∞            // 次小值
    定义变量 num                         // 当前输入的整数

    输出 “Enter an integer <= 0, use 1 to stop: ”

    循环
        输入 num

        如果 num 等于 1，则
            跳出循环
        结束如果

        如果 num 小于等于 0，则
            count = count + 1              // 计数 +1

            // 更新最小值和次小值
            如果 num 小于 smallest，则
                secondSmallest = smallest
                smallest = num
            否则如果 num 小于 secondSmallest，则
                secondSmallest = num
            结束如果
        结束如果

        输出 “Enter an integer <= 0, use 1 to stop: ”
    结束循环

    // 输出统计结果
    如果 count 大于 0，则
        输出 count，“ non-positive numbers were entered.”
        输出 “The smallest number is ”，smallest
        如果 count 大于 1，则
            输出 “The second smallest number is ”，secondSmallest
        结束如果
    否则
        输出 “No non-positive numbers were entered.”
    结束如果
结束程序
```


### 参考代码

```cpp
#include <iostream>
#include <climits>
using namespace std;

int main() {
    int count = 0;           // 非正整数计数器
    int smallest = INT_MAX;   // 最小值（初始化为最大整数）
    int secondSmallest = INT_MAX;  // 次小值
    
    cout << "Enter an integer <= 0, use 1 to stop: ";
    
    int num;
    while (true) {
        cin >> num;
        
        // 检查是否为结束标志
        if (num == 1) {
            break;
        }
        
        // 检查是否是非正整数
        if (num <= 0) {
            count++;
            
            // 更新最小值和次小值
            if (num < smallest) {
                secondSmallest = smallest;
                smallest = num;
            } else if (num < secondSmallest) {
                secondSmallest = num;
            }
        }
        
        cout << "Enter an integer <= 0, use 1 to stop: ";
    }
    
    // 输出统计结果
    if (count > 0) {
        cout << endl << count << " non-positive numbers were entered." << endl;
        cout << "The smallest number is " << smallest << endl;
        if (count > 1) {
            cout << "The second smallest number is " << secondSmallest << endl;
        }
    } else {
        cout << endl << "No non-positive numbers were entered." << endl;
    }
    
    return 0;
}
```
 这道题目只需要理解程序的流程，大部分同学都能正确完成。

 ## 题目 4

## 题目分析

选做题要求对第1题中的数列进行分数运算，避免实数运算带来的误差。具体要求：
1. 结果化简为最简分数
2. 每行输出2个结果
3. 避免计算过程中的溢出问题

## 解题思路

1. **数据结构设计**：
   - 使用结构体或类表示分数，包含分子和分母
   - 使用大整数类型（如`unsigned long long`）避免溢出

2. **算法设计**：
   - 使用辗转相除法求最大公约数（GCD）进行分数化简
   - 使用递推关系计算数列各项
   - 累加各项得到前n项和

3. **输出格式**：
   - 每行输出2个分数结果
   - 分数格式为"分子/分母"

<div STYLE="page-break-after: always;"></div>

## 参考代码

```cpp
#include <iostream>
#include <iomanip>
#include <climits>
using namespace std;

// 求最大公约数（GCD）
unsigned long long gcd(unsigned long long a, unsigned long long b) {
    while (b != 0) {
        unsigned long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// 化简分数
void simplify(unsigned long long &num, unsigned long long &den) {
    unsigned long long g = gcd(num, den);
    num /= g;
    den /= g;
}

// 分数相加（带溢出检测）：a/b + c/d = (a*d + b*c) / (b*d)
bool addFractionSafe(unsigned long long a, unsigned long long b,
                     unsigned long long c, unsigned long long d,
                     unsigned long long &num, unsigned long long &den) {
    // 检查分母乘法是否溢出
    if (b != 0 && d > ULLONG_MAX / b) return true;
    unsigned long long new_den = b * d;

    // 检查分子乘法是否溢出
    if (a != 0 && d > ULLONG_MAX / a) return true;
    unsigned long long ad = a * d;

    if (b != 0 && c > ULLONG_MAX / b) return true;
    unsigned long long bc = b * c;

    // 检查分子加法是否溢出
    if (ad > ULLONG_MAX - bc) return true;
    unsigned long long new_num = ad + bc;

    simplify(new_num, new_den);
    num = new_num;
    den = new_den;
    return false;
}

int main() {
    const int N = 100;  // 最多尝试100项
    unsigned long long num = 2;   // 当前分子
    unsigned long long den = 1;   // 当前分母
    unsigned long long sumNum = 0;
    unsigned long long sumDen = 1;

    cout << "前若干项数列之和（分数形式）：" << endl << endl;

    bool overflow = false;

    for (int i = 1; i <= N; ++i) {
        // sum += num/den （检测溢出）
        overflow = addFractionSafe(sumNum, sumDen, num, den, sumNum, sumDen);
        if (overflow) {
            cout << "\n检测到溢出，已在第 " << i << " 项停止计算。" << endl;
            break;
        }

        // 输出，每行两个结果（原样保留你的对齐逻辑）
        cout << setw(18) << sumNum << "/"  << sumDen << setw(18);
        if (i % 2 == 0) cout << endl;
        else if (i<8) cout << "\t\t";
        else if (i<12)  cout << "\t";
        else if (i<15) cout<< "";

        // 生成下一项，检测 num+den 是否溢出
        if (num > ULLONG_MAX - den) {
            cout << "\n检测到分子相加溢出，已在第 " << i << " 项停止计算。" << endl;
            overflow = true;
            break;
        }

        unsigned long long nextNum = num + den;
        unsigned long long nextDen = num;
        simplify(nextNum, nextDen);
        num = nextNum;
        den = nextDen;
    }

    cout << endl;
    return 0;
}
```

<div STYLE="page-break-after: always;"></div>

## 输出结果示例

根据题目要求，前18项数列之和的分数形式输出如下：

```
前若干项数列之和（分数形式）：

                 2/1                                             7/2
                31/6                                           203/30
              1007/120                                       15611/1560
             42319/3640                                     819523/61880
          10116217/680680                                998361233/60580520
       19734909839/1090449360                        5009333401207/254074700880
   157192635368603/7368166325520                   10315988773813607/449458145856720
519031694223200569/21124532855265840
检测到溢出，已在第 16 项停止计算。
```
这道题的主要难点在于输出格式的控制和溢出的检测，大部分同学的格式和示例并不完全一样。同学们可以参考上述代码进行调整。

## 程序改进

程千和通过自定义一个 BigInteger 类 来实现“大整数”运算，用以解决普通整型在计算较大分数时出现溢出的问题。程序通过类封装了加、减、乘、除、取模、比较、最大公约数（GCD）等运算，使得分子和分母可以用任意位数的整数进行精确计算。以下是他的具体方案：

- 使用 vector<int> 存储每一位数字，实现任意长度整数（这里可以进行简化，用一个`int`表示只一位数字太浪费资源了）；

- 通过类的成员函数定义加法、减法、乘法、除法等基本运算；

- 在分数相加前后进行化简（通过计算 GCD），保证结果为最简分数；

- 用循环输出前若干项的分数和，避免溢出问题。

他的方案成功避免了溢出问题，并且实现了高精度的分数运算，值得参考学习。但是用到了比较复杂的数据结构和算法，超出了本次作业的要求范围。因此这里只做简要介绍，感兴趣的同学可以参考程千和的代码实现。

<div STYLE="page-break-after: always;"></div>

输出情况：

```
2/1     7/2
31/6    203/30
1007/120        15611/1560
42319/3640      819523/61880
10116217/680680 998361233/60580520
19734909839/1090449360  5009333401207/254074700880
157192635368603/7368166325520   10315988773813607/449458145856720
519031694223200569/21124532855265840    883479408572458239253/33735878969859546480
17823238983266285691637/640981700427331383120   78855203392427237283541097/2679944489486672512824720
```

---

## 简答题1：阅读程序，回答问题

程序代码：
```cpp
#include<iostream>
int main() {
    using namespace std;
    int n1, n2, nr;
    char opt;
    cin >> n1;
    opt = cin.get();
    while (opt != '=') {
        cin >> n2;
        switch (opt) {
            case '+': nr = n1 + n2; break;
            case '-': nr = n1 - n2; break;
            case '*': nr = n1 * n2; break;
            case '/': nr = n1 / n2; break;
        }
        n1 = nr; // A
        cout << nr << endl;
        opt = cin.get();
    }
}
```

### 问题1: 若运行程序时输入：2+5*3/2= 给出程序的运行结果
**参考答案：**  
程序输出结果为：  
7  
21  
10  

**分析：**  
程序采用从左到右的顺序计算，不考虑运算符优先级。输入序列为`2+5*3/2=`时，执行步骤如下：
- 读取`n1=2`，然后读取运算符`opt='+'`（通过`cin.get()`读取）。
- 进入循环：读取`n2=5`，计算`nr=2+5=7`，执行语句A（`n1=nr`）将`n1`更新为7，输出`7`。
- 读取下一个运算符`opt='*'`（从输入流中读取，紧随`5`之后）。
- 循环继续：读取`n2=3`，计算`nr=7*3=21`，更新`n1=21`，输出`21`。
- 读取下一个运算符`opt='/'`（从输入流中读取，紧随`3`之后）。
- 循环继续：读取`n2=2`，计算`nr=21/2=10`（整数除法），更新`n1=10`，输出`10`。
- 读取运算符`opt='='`，循环结束。
因此，输出三个结果：7、21、10。

### 问题2: 若运行程序时输入：5*3/2+2= 给出程序的运行结果
**参考答案：**  
程序输出结果为：  
15  
7  
9  

**分析：**  
同样采用从左到右顺序计算。输入序列为`5*3/2+2=`时，执行步骤如下：
- 读取`n1=5`，然后读取运算符`opt='*'`。
- 进入循环：读取`n2=3`，计算`nr=5*3=15`，更新`n1=15`，输出`15`。
- 读取下一个运算符`opt='/'`（从输入流中读取，紧随`3`之后）。
- 循环继续：读取`n2=2`，计算`nr=15/2=7`（整数除法），更新`n1=7`，输出`7`。
- 读取下一个运算符`opt='+'`（从输入流中读取，紧随`2`之后）。
- 循环继续：读取`n2=2`，计算`nr=7+2=9`，更新`n1=9`，输出`9`。
- 读取运算符`opt='='`，循环结束。
因此，输出三个结果：15、7、9。

### 问题3: 语句A的作用是什么？若删除该语句，程序运行结果如何？
**参考答案：**  
语句A（`n1 = nr`）的作用是将当前运算结果`nr`保存为下一次运算的左操作数（即更新`n1`），确保后续运算基于前一次结果进行。如果删除语句A，则`n1`始终保持初始输入值，不会随运算更新，导致程序错误地重复使用初始值进行计算。

**分析：**  
- 删除语句A后，对于输入`2+5*3/2=`：
  - 第一次运算：`n1=2`, `n2=5`, `opt='+'`, 计算`nr=7`，输出`7`，但`n1`未更新（仍为2）。
  - 第二次运算：`opt='*'`, 读取`n2=3`, 计算`nr=2*3=6`（因为`n1`仍为2），输出`6`。
  - 第三次运算：`opt='/'`, 读取`n2=2`, 计算`nr=2/2=1`，输出`1`。
  - 最终输出变为：7、6、1。这违背了顺序计算的原则，结果错误。
因此，语句A是必要的，它实现了连续运算的累积效果。

<div STYLE="page-break-after: always;"></div>

## 简答题2：阅读程序，回答问题

程序代码：
```cpp
#include<iostream>
int main() {
    int n;
    std::cout << "Input n(n<50):";
    std::cin >> n;
    int sum = 0;
    int t = 1;
    std::cout << "sum=";
    for (int i = 1; i <= n; ++i) {
        t = 1;
        for (int j = 1; j <= i; ++j)
            t = t * j;
        std::cout << i << "!+";
        sum = sum + t;
    }
    std::cout << "=" << sum << std::endl;
    return 0;
}
```

### 问题1: 若键盘输入4，程序运行结果是什么？
**参考答案：**  
程序输出结果为：  
`sum=1!+2!+3!+4!+=33`

**分析：**  
程序计算1!到n!的累加和。当输入`n=4`时：
- i=1: 计算t=1! =1，输出"1!+"，sum=1。
- i=2: 计算t=2! =2，输出"2!+"，sum=1+2=3。
- i=3: 计算t=3! =6，输出"3!+"，sum=3+6=9。
- i=4: 计算t=4! =24，输出"4!+"，sum=9+24=33。
循环结束后输出"=33"，因此最终输出字符串为`sum=1!+2!+3!+4!+=33`。注意输出中最后一个阶乘后多了一个"+"号，格式不理想。

### 问题2: 给出上述代码的功能说明
**参考答案：**  
代码的功能是计算阶乘和（即1! + 2! + ... + n!），并输出求和表达式及结果。程序提示用户输入整数n（n<50），然后通过双重循环计算每个阶乘并累加，最后输出总和。

### 问题3: 从代码正确性、效率、输出格式角度看，上述代码存在什么问题？阐述原因，给出你的修改结果
**参考答案：**  
代码存在以下问题：
- **正确性**：为避免溢出，采用表示范围更大的数据类型(如：`unsigned long long`)更合理。
- **效率**：内层循环每次从头计算阶乘（如计算i!时重复计算1到i的乘积），效率低下。当n较大时，存在重复计算，时间复杂度为O(n^2)。
- **输出格式**：输出字符串中最后一个阶乘后不应有"+"号，否则表达式语法错误。

**修改建议**：
1. **正确性**：避免溢出，使用`unsigned long long`类型存储阶乘和总和。
2. **输出格式**：在循环中判断是否为最后一项，避免输出多余"+"。
3. **效率**：利用阶乘的递推关系（i! = (i-1)! * i），避免内层循环，将时间复杂度优化为O(n)。

修改后的代码：
```cpp
int main(){
    int n;
    cout << "Input n (n<50):";
    std::cin >> n;
    unsigned long long sum = 0;
    unsigned long long t = 1;
    std::cout << "sum = ";
    for (int i = 1; i <= n; ++i)
    {
        t = t * i;
        if (i != 1) cout << " + ";
        std::cout << i << "!";
        sum = sum + t;
    }
    std::cout << " = " << sum << std::endl;
    return 0;
}
```


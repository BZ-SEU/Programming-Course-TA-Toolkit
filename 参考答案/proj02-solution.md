# Proj02 参考答案

## 题目 1

### 题目描述

输入三个整数，输出它们的相等关系。

### 解题思路

- 使用若干个 if 分支覆盖所有情况即可。

示意流程图：

<img src="img/Proj02-flow1.jpg" width="400" height="600">

<div STYLE="page-break-after: always;"></div>

### 参考代码

```cpp
#include <iostream>
using namespace std;
int main() {
    cout << "Please input three integers a, b, and c: ";
    int a, b, c;
    cin >> a >> b >> c;
    if (a == b && b == c) {
        cout << "a = b = c\n";
    } else if (a == b) {
        cout << "a = b\n";
    } else if (a == c) {
        cout << "a = c\n";
    } else if (b == c) {
        cout << "b = c\n";
    } else {
        cout << "None of them are equal\n";
    }
    return 0;
}
```

以上采用了一个if，但出现了五次比较。也可以减少比较次数（四次比较足够，但出现两层if）：

```cpp
if (a == b) {
    if (a == c) {
        cout << "a = b = c\n";
    } else {
        cout << "a = b\n";
    }
} else if (a == c) {
    cout << "a = c\n";
} else if (b == c) {
    cout << "b = c\n";
} else {
    cout << "None of them are equal\n";
}
```

### 测试用例

| 输入 | 输出 |
|---|---|
| `1, 1, 1` | `a=b=c` |
| `1, 1, 2` | `a=b` |
| `2, 1, 1` | `b=c` |
| `1, 2, 3` | `Not equal` |

> 提示：
> - 一共 5 种情况，4 个简单条件判断足以判别。鼓励尽可能减少判断次数和比较次数。
> - 由相等的传递性：`a == b` 且 `b == c` 推出 `a == c`。
> - 但 `a != b` 与 `b != c` 不能推出 `a != c`（例如 `1 2 1`）。
> - 由于这道题涉及到输入与输出，同学们需要对输入输出作一些提示，不要打开程序没有任何提示就让用户输入，用户并不知道该输入什么。

### 提升：鲁棒问题

流程图中提到输入的三个数应该是整数，因此在输入时，可以对输入进行一定的判断，如果不是整数，可以输出错误提示，结束程序或者让用户重新输入。以下是一个示例：

```cpp
#include <iostream>
#include <limits>
using namespace std;

int main() {
    int a, b, c;
    
    while (true) {
        cout << "Please input three integers a, b, and c: ";
        
        // 检查输入是否成功
        if (cin >> a >> b >> c) {
            // 输入成功，跳出循环
            break;
        } else { // 如果输入非整数（如字母、符号等）
            // 清除错误状态
            cin.clear();
            // 忽略错误的输入
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter integers only." << endl;
        }
    }

    if (a == b && b == c) {
        cout << "a = b = c\n";
    } else if (a == b) {
        cout << "a = b\n";
    } else if (a == c) {
        cout << "a = c\n";
    } else if (b == c) {
        cout << "b = c\n";
    } else {
        cout << "None of them are equal\n";
    }
    
    return 0;
}
```

至于为什么是输入“整数”，可不可以判断三个小数是否相等，理论上说是不可以的，因为`double`类型和`float`类型的数都会出现数据精度的问题，同学们可以自行尝试一下。

---

## 题目 2

### 题目描述

将直角坐标转换为极坐标，并判断点所处的位置（坐标轴/象限/原点）。

### 解题思路

- 两个子任务彼此独立，可分别求解。
- 计算极径和极角：
  - 极径 <i>r</i>：<i>r</i> = <span>&radic;(</span><i>x</i><sup>2</sup> + <i>y</i><sup>2</sup><span>)</span>，可用 `hypot(x, y)` 或 `sqrt(x*x + y*y)`。
  - 极角 &theta;：推荐使用 `atan2(y, x)`，返回范围在 [-&pi;, &pi;]。若需要 [0, 2&pi;]，可对负角加 2&pi;；若使用角度制，可在转为角度后再处理。
- 判断象限/轴：
  - 建议根据 x、y 的符号直接判断，更稳健（避免以 &theta; 为准的浮点误差）。
  - 使用 &theta; 分类在接近 -&pi; 与 &pi; 的边界处可能因近似误差而误判。

### 参考代码

```cpp
#include <cmath>
#include <iostream>

using namespace std;
int main() {
    const double pi = 3.1415926;
    cout << "Please input Cartesian coordinate (x, y):";
    double x, y;
    cin >> x >> y;
    double r = hypot(x, y); // sqrt(x * x + y * y)
    double theta = atan2(y, x) * 180 / pi;
    if (theta < 0)
        theta += 360;
    cout << "(" << r << ", " << theta << ")" << endl;
    if (x == 0 && y == 0)
        cout << "Origin\n";
    else if (x == 0)
        cout << "Y axis\n";
    else if (y == 0)
        cout << "X axis\n";
    else if (x > 0 && y > 0)
        cout << "First quadrant\n";
    else if (x < 0 && y > 0)
        cout << "Second quadrant\n";
    else if (x < 0 && y < 0)
        cout << "Third quadrant\n";
    else if (x > 0 && y < 0)
        cout << "Fourth quadrant\n";

    return 0;
}
```

你也可以减少 if 条件的数量：

```cpp
if (x == 0) {
    if (x == y)
        cout << "Origin" << endl;
    else
        cout << "Y axis" << endl;
} else if (y == 0) {
    cout << "X axis" << endl;
} else {
    if (x > 0) {
        if (y > 0)
            cout << "I quadrant" << endl;
        else
            cout << "IV quadrant" << endl;
    } else {
        if (y < 0)
            cout << "III quadrant" << endl;
        else
            cout << "II quadrant" << endl;
    }
}
```

使用 `atan` 的正确写法（注意 (0,0) 的处理；但用 &theta; 判断位置在边界处可能出错）：

```cpp
const double PI = acos(-1);
double x, y, theta;
cin >> x >> y;
double r = sqrt(x * x + y * y);
double p = atan(y / x);
if (x >= 0 && y >= 0)
    theta = 180 * p / PI;
else if (x < 0)
    theta = 180 * p / PI + 180;
else if (x >= 0 && y < 0)
    theta = 180 * p / PI + 360;
if (x == 0 && y == 0) {
    cout << "极坐标为："
         << "(" << 0 << "," << 0 << ")@"
         << "原点";
} else {
    cout << "极坐标为："
         << "(" << r << "," << theta << ")@";
    if (theta == 0 || theta == 180)
        cout << "x轴";
    else if (theta == 90 || theta == 270)
        cout << "y轴";
    else if (0 < theta && theta < 90)
        cout << "第一象限";
    else if (90 < theta && theta < 180)
        cout << "第二象限";
    else if (180 < theta && theta < 270)
        cout << "第三象限";
    else if (270 < theta && theta < 360)
        cout << "第四象限";
}
cout << endl;
```

潘岩同学将要输出的字符串放入数组，用索引选择：

```cpp
double f = theta / 90;
int m = floor(f);
if (r == 0)
{
	cout << "原点" << endl;
	return 0;
}
string s1[4] = { "x正","x负","y正","y负" };
string s2[4] = { "第一象限","第二象限","第三象限","第四象限" };
if (f == m)
	cout << s1[m] << endl;
else
	cout << s2[m] << endl;
```

一种“好看但不易看”的方法：

```cpp
string loc[9] = {"原点", "x轴", "x轴", "y轴", "第一象限", "第二象限", "y轴", "第四象限", "第三象限"};
int p = x > 0 ? 1 : x < 0 ? 2 : 0;
int q = y > 0 ? 3 : y < 0 ? 6 : 0;
cout << loc[p + q];
```

> 易错提醒：
> - 不要写成 `x ^ 2 + y ^ 2`。在 C++ 中 `^` 是按位异或而非乘方，且其优先级低于 `+`，表达式会被解释为 `x ^ (2 + y) ^ 2`。当 `x=1, y=1` 时该式结果为 `0` 而不是 `2`。
> - 注意不要通过判断`theta == 90`这种方式判断是否在坐标轴上，正如题目1所说，`double`类型的数据具有一定的误差，不能完全相等。

<div STYLE="page-break-after: always;"></div>

### 测试用例

| 输入 | 输出 |
|---|---|
| `114.514 0` | `(114.514, 0) X axis` |
| `114.514 114.514` | `(161.947, 45) First quadrant` |
| `0 114.514` | `(114.514, 90) Y axis` |
| `-114.514 114.514` | `(161.947, 135) Second quadrant` |
| `-114.514 0` | `(114.514, 180) X axis` |
| `-114.514 -114.514` | `(161.947, 225) Third quadrant` |
| `0 -114.514` | `(114.514, 270) Y axis` |
| `114.514 -114.514` | `(161.947, 315) Fourth quadrant` |
| `0 0` | `(0, 0) Origin` |
| `1e-9 1e-9` | `(1.41421e-09, 45) First quadrant` |
| `1e9 1e-9` | `(1e+09, 5.72958e-17) First quadrant` |
| `1e9 -1e-9` | `(1e+09, 360) Fourth quadrant` |
| `-1e9 1e-9` | `(1e+09, 180) Second quadrant` |
| `-1e9 -1e-9` | `(1e+09, 180) Third quadrant` |

> 提示：
> - 共 14 组用例；1..8 检查极角与位置判断；第 9 组检查原点（若用 `atan` 可能输出 `nan`）。第 10 组考察很小极径。11..14 为靠近 x 轴的极端情况，若以 &theta; 判位置，最后两点可能过不了。
> - &pi; 的近似必须足够精确；若只有 4~5 位小数，可能本应输出 90 却变为 90.0001，属于扣分点。
> - 根据 &theta; 分类时，若假设 &theta; < 360 忽略浮点误差，可能无法通过 (10<sup>9</sup>, -10<sup>-9</sup>)。
> - 分支较多时，务必保证任意输入都能进入某个分支。

---

## 题目 3

### 题目描述

给出形如 `a op b` 的简单表达式结果；对负数加上括号（圆括号）。

### 解题思路

- 关于输入：写成 `cin >> a >> op >> b;` 是安全的。读取整数时，`cin` 会先读可选负号，再读连续数字；读取 `op` 前会跳过空格，之后若有负数也能正常读入。
- 通过 `if` 或 `switch` 计算结果。
- 条件加括号：`a`、`b`、`c` 独立处理即可。可写一个函数 `put_num` 减少重复；或用 `num_str` 先得到带可选括号的字符串。


### 参考代码（内联版）

```cpp
#include <iostream>
#include <string>
using namespace std;

int main() {
    int a, b;
    char op;
    cin >> a >> op >> b;
    int c = 0;
    switch (op) {
    case '+': c = a + b; break;
    case '-': c = a - b; break;
    case '*': c = a * b; break;
    case '/':
        if (b == 0) {
            cout << "Divider cannot be zero!";
            return 0;
        }
        c = a / b;
        break;
    }
    if (a < 0) cout << '(' << a << ')';
    else cout << a;
    cout << op;
    if (b < 0) cout << '(' << b << ')';
    else cout << b;
    cout << '=';
    if (c < 0) cout << '(' << c << ')';
    else cout << c;
    cout << endl;
    return 0;
}
```

在不定义函数时，“操作数1、操作数2、计算结果”对负数的处理是相似的，但需要写3个类似的代码，而“自定义函数”可以简化代码。

### 参考代码（函数版）

```cpp
#include <iostream>
#include <string>
using namespace std;

void put_num(int x) {
    if (x < 0)
        cout << '(' << x << ')';
    else
        cout << x;
}

string num_str(int x) {
    return x > 0 ? to_string(x) : '(' + to_string(x) + ')';
}

int main() {
    int a, b;
    char op;
    cin >> a >> op >> b;
    if (op == '/' && b == 0) {
        cout << "Divider cannot be zero!";
        return 0;
    }
    int c = 0;
    switch (op) {
    case '+': c = a + b; break;
    case '-': c = a - b; break;
    case '*': c = a * b; break;
    case '/': c = a / b; break;
    }
    put_num(a);
    cout << op;
    put_num(b);
    cout << '=';
    put_num(c);
    cout << endl;
    return 0;
}
```

有些同学的输入方式和题目中要求的不一致，需要自行修改一下。

当对用户的输入有特定的要求，如特定顺序、需要空格等，需要在输入前输出一些提示，让用户明白如何输入。

### 测试用例

| 输入 | 输出 |
|---|---|
| `11+22` | `11+22=33` |
| `11-22` | `11-22=(-11)` |
| `11+-6` | `11+(-6)=5` |
| `11+-20` | `11+(-20)=(-9)` |
| `14--5` | `14-(-5)=19` |
| `-4*5` | `(-4)*5=(-20)` |
| `-11/3` | `(-11)/3=(-3)` |
| `-50 / 3` | `(-50)/3=(-16)` |
| `100 / 0` | `Divider cannot be zero!` |
| `0 / 0` | `Divider cannot be zero!` |

## 题目 4（选做）

### 题目描述

输入随机种子，生成一张随机扑克牌的编号，输出其点数与花色。

### 解题思路

- 随机数功能仅作演示标准库调用。
- 用 (x, y) 表示牌：例如 x=0 表示 "Heart"，y=12 表示 "King"。所有牌可看作二维数组，打印对应字符串即可。

### 参考代码（方案 1：数组最简洁）

```cpp
#include <cstdlib>
#include <iostream>

using namespace std;

int main() {
    int seed;
    cout << "Enter a random seed: ";
    cin >> seed;
    srand(seed);
    int num = rand() % 52;
    const char *card_suits[] = {"Heart", "Club", "Diamond", "Spade"};
    const char *card_numbers[] = {"Ace", "2", "3",  "4",    "5",     "6",   "7",
                                  "8",   "9", "10", "Jack", "Queen", "King"};
    cout << "Card: " << num << "\n";
    cout << card_numbers[num % 13] << " of " << card_suits[num / 13] << endl;
    return 0;
}
```

### 参考代码（方案 2：if-else 分类）

```cpp
int card_number = num % 13;
if (card_number == 0)
    cout << "Ace";
else if (card_number <= 9)
    cout << card_number + 1;
else if (card_number == 10)
    cout << "Jack";
else if (card_number == 11)
    cout << "Queen";
else if (card_number == 12)
    cout << "King";
cout << " of ";
int card_suit = num / 13;
if (card_suit == 0)
    cout << "Heart";
else if (card_suit == 1)
    cout << "Club";
else if (card_suit == 2)
    cout << "Diamond";
else if (card_suit == 3)
    cout << "Spade";
```

### 参考代码（方案 3：switch 分类）

```cpp
int card_number = num % 13;
switch (card_number) {
    case 0: cout << "Ace"; break;
    case 10: cout << "Jack"; break;
    case 11: cout << "Queen"; break;
    case 12: cout << "King"; break;
    default: cout << card_number + 1; break;
}
cout << " of ";
int card_suit = num / 13;
switch (num / 13) {
    case 0: cout << "Heart"; break;
    case 1: cout << "Club"; break;
    case 2: cout << "Diamond"; break;
    case 3: cout << "Spade"; break;
    default: break;
}
```

### 参考代码（方案 4：分离点数字符串）

```cpp
int cardnum;
int num = cardnum % 13;
string numchar;
if (num == 0) numchar = "Ace";
if (num == 10) numchar = "Jack";
if (num == 11) numchar = "Queen";
if (num == 12) numchar = "King";
if (num >= 1 && num <= 9) cout << num + 1;
else cout << numchar;
```

> 提示：可用 if/switch 或数组处理输出，其中数组最简洁。若使用 switch，合理用 default，避免逐个列举 1..9。

<div STYLE="page-break-after: always;"></div>

### 测试用例

| 输入 | 输出 |
|---|---|
| `0` | `38  King of Diamond` |
| `2` | `41  3 of Spade` |
| `6` | `6   7 of Heart` |
| `12` | `25  King of Club` |

---

## 练习题 1.1

### 题目：写出程序运行结果

```cpp
int main() {
    int a = 5, b = 10, c = 20, iExp = 4;
    short d = -6;
    // Section 1:
    cout << "a=" << a << "\tb=" << b << endl;
    a ^= b;
    b ^= a;
    a ^= b;
    cout << "a=" << a << "\tb=" << b << endl << endl;
    // Section2：
    cout << "c=" << c << endl;
    c = ~c + 1;
    cout << "c=" << c << endl << endl;
    // Section3：
    cout << "d=" << hex << d << endl;
    d = d << iExp; // A
    cout << "d=" << hex << d << endl;
    return 0;
}
```

程序输出：

```
a=5 b=10
a=10 b=5

c=20
c=-20

d=fffa
d=ffa0
```

#### 问题 2 解析

- 小节 1：按位异或交换 <i>a</i> 和 <i>b</i>。
  - 记 `a1 = a xor b`、`b1 = b xor a1`、`a2 = a1 xor b1`，
    则 `b1 = b xor (a xor b) = a`，`a2 = (a xor b) xor a = b`，实现交换。
- 小节 2：模拟从“原码”到“二的补码”的过程（对补码的直观理解）。按位运算把操作数视作无符号位串。
- 小节 3：左移。二进制左移 4 位等价于十六进制左移 1 位，右端以 0 补齐。

> 提示：
> - 很多同学表述成“把 16 进制数移了 1 位”，本质上是“存储的二进制数移了 4 位”。另外，对数值 `d` 的操作不涉及进制转换，仅仅是输出使用了 `cout << hex` 以 16 进制显示。
> - 有同学提到了Section 1 是在不借助另一个空间的基础上进行两个数据的交换，这是与之前的交换代码进行了比较，非常好。之前的交换代码创建了一个临时的变量，当需要交换的变量内存占用非常大时，避免临时变量的创建是非常必要的。但是本例的方法只能应用于整数，也存在一定的限制。

#### 问题 3 结果

```
d=fffa
d=ffff
```

- 在本实现中，`>>` 为算术右移，保留符号位（更直观）。

---

## 练习题 1.2

### 问题 1 答案

| num | Code 1 | Code 2 | Code 3 |
|:---:|:------:|:------:|:------:|
| 0 | `Delta` | `Delta` | `AlphaDelta` |
| 1 | `Alpha` | `AlphaDelta` | `AlphaDelta` |
| 2 | `Beta` | `BetaDelta` | `AlphaDelta` |
| 3 | `Gamma` | `Gamma` | `AlphaDelta` |

> 说明：Code 3 的第一个 `if` 用了赋值号 `=` 而不是相等判断 `==`，使得 `num` 被改为 1，因而第一个 `if` 永远为真，随后无论 `num` 为何都会输出 `Alpha`，并且最后的 `cout << "Delta";` 与前面条件无关，也总会输出。

- Code 2：最后一个 `if-else` 与前面的 `if` 独立，因此凡是 `num != 3` 的情况还会额外输出 `Delta`。
- Code 3：第一个 `if (num = 1)` 把 `num` 变成 1，使条件恒真；最后的 `Delta` 独立输出，因而必定出现。
- 有同学认为是老师写错了代码，之后遇到这种疑问，可以在群里指出，如果题目中出现了错误也方便及时改正。

<div STYLE="page-break-after: always;"></div>

### 问题 2（改写为 switch）

```cpp
switch (num) {
    case 1:  cout << "Alpha"; break;
    case 2:  cout << "Beta" ; break;
    case 3:  cout << "Gamma"; break;
    default: cout << "Delta";
}
```

这道题绝大部分同学都做对了。

---

## 练习题 2

### x&(x-1)

 | x(十进制) | x(补码 8 bits) |  x−1(补码)  |  x&(x−1)  |          说明          |
| :----: | :----------: | :-------: | :-------: | :------------------: |
|   12   |   0000 1100  | 0000 1011 | 0000 1000 |      清除最低位（右3）1      |
|    9   |   0000 1001  | 0000 1000 | 0000 1000 |      清除最低位（右1）1      |
|   −9   |   1111 0111  | 1111 0110 | 1111 0110 |      清除最低位（右1）1      |
|    8   |   0000 1000  | 0000 0111 | 0000 0000 | 清除最低位（右4）1，仅一位1，结果为0 |

表达式 `x & (x - 1)` 会清除 x 中最右边的 1 位，其余各位保持不变。

### x&(-x)

| x(十进制) | x(补码 8 bits) |   −x(补码)  |   x&(−x)  |      说明     |
| :----: | :----------: | :-------: | :-------: | :---------: |
|   12   |   0000 1100  | 1111 0100 | 0000 0100 |  提取最低位（右3）1 |
|    9   |   0000 1001  | 1111 0111 | 0000 0001 |  提取最低位（右1）1 |
|   −9   |   1111 0111  | 0000 1001 | 0000 0001 |  提取最低位（右1）1 |
|    8   |   0000 1000  | 1111 1000 | 0000 1000 | 只有一个1，结果为自身 |

表达式 `x & (-x)`会提取 x 中最右边的 1 位，结果中只保留该位为 1，其余全为 0。

### 小结

|      表达式      |    作用    | 规律描述               |
| :-----------: | :------: | :----------------- |
| `x & (x - 1)` | 清除最低位的 1 | 把 x 的最右侧 1 变为 0    |
|   `x & (-x)`  | 提取最低位的 1 | 只保留 x 的最右侧 1，其余为 0 |

很多同学在`说明`这一栏中的表述不太好，没有抓住本质问题，可以参考一下这里的表达。

### 判断x是否为2的非负整数幂

思路分析：

一个正整数是 2 的幂 ⇔ 它的二进制中只有一位是 1

可利用以下两个等价表达式：

```cpp
x > 0 && (x & (x - 1)) == 0
// 或
x > 0 && (x & (-x)) == x
```

> 解释：
> - 对于 2 的幂，形如 0001 0000，仅一位为 1；
> - 减 1 后：0000 1111；
> - 按位与：结果为 0；
> - 或等价地，x & (-x) 直接得到原数自身。

---

## 练习题 3

答案：

|     集合运算    |            位运算表达式            | 说明                         |                    |
| :---------: | :--------------------------: | :------------------------- | ------------------ |
|   交 (A∩B)   |            `x & y`           | 只有在 A、B 同时包含的元素位为 1        |                    |
|   并 (A∪B)   |              `x\|y`              | 在 A 或 B 中出现的元素位为 1 |
|    补 (A')   | `~x`  或 `((1 << n) - 1) ^ x` | 翻转集合中每一位；第二种写法限制在 n 位有效范围内 |                    |
|  差 (A - B)  |           `x & ~y`           | 属于 A 且不属于 B 的位保留           |                    |
| 对称差 (A ⊕ B) |            `x ^ y`           | 属于 A 或 B 但不同时属于两者的位为 1     |                    |


也有同学将差写为`(x|y)^y`，将对称差写为`(x|y)^(x&y)`，也是正确的。在写表达式的时候，需要尽可能得采用较为简单的表达式，这可以显著加快程序的运行速度。




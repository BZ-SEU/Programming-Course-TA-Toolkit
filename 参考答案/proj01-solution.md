# Proj01 参考答案

## Tips

### 避免warning
在程序编写时，希望同学“关注编译的warning”，有时可能是导致运行错误的关键，尽量消除warning。


### 代码风格规范

请在提交前做好代码格式化（VS 提供格式化工具和快捷键 Ctrl+K, Ctrl+D），具体包括：
- 无误导性的缩进或大量多余空行；
- 适当插入空行以分隔不同功能的代码块，使代码行不过于密集；
- 适当使用注释描述实现思路。

希望大家养成好习惯！

---

## 题目一（Problem 1）

按题目要求自行编写程序即可。

## 题目二（Problem 2）

下面给出示例程序及若干问答。

```cpp
#include <iostream>
using namespace std;
int main() {
    int a, b, t;
    cout << "Input a, b:";
    cin >> a >> b;
    t = a;
    a = b;
    b = t;  // 交换
    cout << "a:" << a << " b:" << b << endl;
    return 0;
}
```


### 1）预处理

#### a）删除 L2 的 #include <iostream\> 指令


编译错误。iostream头文件提供了cout、cin和endl的定义，删除后编译器无法识别这些标识符。错误信息可能包括：error: 'cout' was not declared in this scope等。

#### b）在 L2 行末加分号（ ; ）： #include <iostream\>;

编译错误或警告。预处理指令不应以分号结束，分号会被视为文件名的一部分。编译器尝试包含名为iostream;的文件，但该文件不存在，导致编译失败。错误信息可能包括：error: #include expects "filename" or <filename\>。

但有些同学反映这里可以编译成功，这可能是因为C++的编译器更新之后可以容忍这个问题。但我们需要明确：这种写法是不规范的。

#### c）将 L2 和 L3 放到同一行： #include <iostream\> using namespace std;

编译错误。预处理指令必须单独成行，不能与C++语句混合。编译器会将using namespace std;视为文件名的一部分，导致包含失败。错误信息可能包括：error: #include expects "filename" or <filename\>。

### 2）词法

#### a） 将 L3 行末的分号（ ; ）改为全角分号（ ；，即中文下的分号）
​​
编译错误。C++只识别ASCII分号（;），全角分号（；）是无效字符。错误信息可能包括：error: expected ';' before '}' token或 error: stray '\uff1b' in program。

全角符号和半角符号并不等同于中文和英文，可以在网上查查这些符号有什么区别。

#### b）将 L7 的双引号（ " ）换成单引号（ ' ）

行为未定义或编译警告。单引号用于字符字面量，但'输入a,b:'是多字符字符字面量，其值由实现定义。中文字符可能导致编码问题，且cout无法直接输出多字符字面量作为字符串。程序可能编译成功但输出乱码，或编译警告（如warning: multi-character character constant）。

### 3）语法

#### a）将 L6 ~ L13 的空格缩进改成分号（ ; ），例如： ;;;;a = b;

编译和运行正常。分号在C++中表示空语句，多个分号不影响程序逻辑。缩进仅用于可读性，语法上无关紧要。程序行为不变，但代码可读性降低。

### 4）语义 - namespace

#### a）删除 L3 的 using namespace std;语句

编译错误。所有标准库符号（如cout、cin、endl）需要显式使用std::前缀。错误信息可能包括：error: 'cout' was not declared in this scope。

#### b）将 L3 剪切到 L5 行末： int main() \{ using namespace std;
编译和运行正常。using namespace std;被移至main函数内部，使std命名空间仅在函数内有效。程序行为不变，因为所有使用标准库符号的语句都在main函数内。

### 5) 语义 - 变量声明

#### a）将 L6 语句 int a, b, t;改为 int a, b;，即去掉 t

编译错误。变量t在交换代码（L9）中被使用但未声明。错误信息可能包括：error: 't' was not declared in this scope。

#### b）将 L6 分别移到 L7、L8后

​​具体影响取决于移动位置​​：
如果移到L7后（即cout语句后、cin语句前）：编译和运行正常。变量在使用前声明，符合C++语法。
如果移到L8后（即cin语句后）：编译错误。cin >> a >> b;中的a和b未声明。错误信息可能包括：error: 'a' was not declared in this scope。

#### c）在 L6 后加入： cout << a << " " << b << " " << t << '\n';

编译成功，但运行时输出未定义。变量a、b、t未初始化，输出的是垃圾值。之后程序正常执行交换并输出正确结果。用户会先看到随机数字，然后看到提示输入。

### 6）语义 - 变量交换

#### a）将 L9~L11 的3 条语句 t = a; a = b; b = t;改为 a = b; b = a;

编译成功，但逻辑错误。交换失败，因为 after a = b;, both aand bhave the same value (original b). 程序输出时a和b的值相同，都是原b的值。

#### b）将 L9~L11 的3 条语句改为 (a, b) = (b, a);

编译错误。C++不支持这种元组赋值语法（除非使用std::tie或类似库功能）。错误信息可能包括：error: expected primary-expression before ',' token。

### 7）语义 - 主函数

#### a）将 L13 的 return 0;语句删去

编译和运行正常。C++标准规定，如果main函数没有显式return语句，编译器会自动在末尾添加return 0;。程序行为不变。

#### b）将 return 0改成 return 1、return 0721、return 99999999999999或其他数

return 1：编译成功，但主函数返回1，表示程序异常结束（但交换操作仍正常执行）。

return 0721：编译成功，返回八进制数0721（十进制465）。

return 99999999999999：编译警告或错误。如果int是32位，该值超出范围（最大约2147483647），可能导致截断或溢出。错误信息可能包括：warning: overflow in conversion from 'long long int' to 'int'。返回值不确定。

几乎所有同学都没有指出这一点，这很令人困惑。可能大家的编译器/数据类型不一样。如果99999999999999不会报错，可以尝试一下9999999999999999999999999999，理论上来说是会发生溢出的。

注意：返回值通常由操作系统使用，但不影响程序本身的交换逻辑。

### c）删除 L5 的 int，使之成为 main() \{

编译错误。C++要求main函数必须明确返回类型（int）。错误信息可能包括：error: C++ requires a type specifier for all declarations或 error: 'main' must return 'int'。

有同学可能编译成功了，也是编译器进化的原因。



> 提示：
> 1) 当编译失败时，请先查看编译器给出的详细提示，这有助于你定位问题。
> 2) 当你遇到类似的报错时，可以参考此类案例，以便快速定位。
> 3) 由于编译器版本不同，很可能有些旧版本编译器中的“错误”已经不再影响了。但是作为一个程序设计的初学者，我们尽量保持代码编写的“规范”，即保证写出来的代码在任何编译器中都能够编译通过，因为你并不知道你的甲方用的是哪个版本的编译器！
> 4) 对于这种类型的题目，同学们应该编一些代码实际测试一下，这样才能获得更真实的体验。


## 题目三（Problem 3）

### 示例代码

```cpp
#include <iostream>
using namespace std
const double PI = 3.1415926535;
const double density = 7.8;
int main() {
    double r;
    cin >> r;
    double S = 4 * PI * r * r, V = 4.0 / 3 * PI * r * r * r, m = V * density;
    cout << "Radius r: " << r << "\nBall surface area: " << S
         << "\nBall volume: " << V << "\nBall mass: " << m << "\n";
    return 0;
}
```

#### 测试用例

- 输入：`1`
  
  期望输出：
  
  ```
  Radius r: 1
  Ball surface area: 12.5664
  Ball volume: 4.18879
  Ball mass: 32.6726
  ```

- 输入：`2.5`
  
  期望输出：
  
<div style="page-break-before:always"></div>
  
  ```
  Radius r: 2.5
  Ball surface area: 78.5398
  Ball volume: 65.4498
  Ball mass: 510.509
  ```

> 建议：
> - 优先用 `const`（或 C++11 之后的 `constexpr`）声明常量，而不是在表达式中直接使用字面量。这样当常量在多处使用时更易维护。
> - 不建议使用 C 风格的 `#define` 定义常量，除非确有需要。
> 有的同学编写的代码乱码了，为了方便请大家尽量用UTF-8编码格式。
>
> - 如果熟悉cmath库，可以用如下方法定义PI：
>   ```cpp
>   #include <cmath>
>   const double PI = std::acos(-1);
>   // 之后可直接使用 pi，而且是非常精准的
>   ```
> - 如果熟悉现代C++（如 C++20），可以使用 `std::numbers::pi`：
>
>   ```cpp
>   #include <numbers>
>   using std::numbers::pi;
>   // 之后可直接使用 pi
>   ```
> - 有同学提到了输出精度只有4-5位小数，这是因为c++默认是这样的。如果想要得到更高精度的结果，可以参考以下写法。
>
>   ```cpp
>   #include <iomanip>  // 需要包含这个头文件提升输出精度
>   // 以下内容写在主函数里
>   cout << fixed << setprecision(10);
>   cout << "Radius r: " << r << endl;  // 设置输出为固定小数点格式，且保留10位小数
>   cout << "Ball Surface Area: "<< Area << endl;
>   cout << "Ball Volume: " << Volume << endl;
>   cout << "Ball Mass: " << Mass << endl;
>   ```
>
> 常见错误：
> 1) 面积、体积和质量都是实数，应使用 `float` 或 `double`，很多同学在这里使用了int导致截断误差。
> 2) “<span>4</span>/<span>3</span>”陷阱：若两者均为整数，结果为整数 <span>1</span> 而不是小数。应写成 `<span>4.0</span>/<span>3</span>`、`<span>4.0f</span>/<span>3</span>`、`<span>4</span>/<span>3.0f</span>`，或最后再除以 <span>3</span>。
> 3) 建议把 <span>&pi;</span> 作为常量，而不是在表达式里直接写 `3.14 * r * r`。在编程中我们需要尽可能高的精度，常见做法是通过 `arccos(-1)` 得到 <span>&pi;</span>。
> 4) 输出需要清晰：注意空格、换行与提示信息。
> 
> 额外提示：
> 1) 尽量在声明时就为变量赋初值，如 `int a = 5;` 比 `int a; a = 5;` 更清晰。
> 2) 密度的符号是 <span>&rho;</span>，英文写作 `rho`，读作 /rəʊ/。多数编译器支持非 ASCII 字母，你也可以在代码里直接用 `ρ`（不推荐）。也可以为该常量添加更多信息（如 `BALL_DENSITY`、`ball_density`、`rho_ball`、`rho_iron`）。


## 题目四（Problem 4）

### 示例代码

```cpp
#include <iostream>
using namespace std;
int main() {
    int x, y; // 定义两个整数
    cout << "Input x, y:";
    cin >> x >> y; // 从键盘输入两个整数
    if (x > y)
        cout << "The second integer is smaller, with a value of " << y << endl;
    else
        cout << "The first integer is smaller, with a value of " << x << endl;
    return 0;
}
```

这道题目绝大部分同学都写对了。

值得注意的是，原代码中没有x=y情况的处理，这会导致即使x=y，也会输出The first integer is smaller。以下是一个例子考虑了相等的问题。

```cpp
#include <iostream>
using namespace std;
int main() {
    int x, y; // 定义两个整数
    cout << "Input x, y:";
    cin >> x >> y; // 从键盘输入两个整数
    
    if (x > y)
        cout << "The second integer is smaller, with a value of " << y << endl;
    else if (x < y)
        cout << "The first integer is smaller, with a value of " << x << endl;
    else
        cout << "The two integers are equal, both with a value of " << x << endl;
    
    return 0;
}
```

## 题目五（Problem 5，可选）

### 示例代码一

```cpp
#include <iostream>
using namespace std;
int main() {
    // 你可以为变量起更有意义的名字
    int a, b, c, d, e; // 也可以用 float/double
    cout << "(Here is your prompt)\n";
    cin >> a >> b >> c >> d >> e;
    float avg = (a + b + c + d + e) / 5.0f; // 平均值不应为整数
    cout << "Average score: " << avg << endl;
    return 0;
}
```


### 示例代码二

更好的做法是使用数组和循环：

```cpp
#include <iostream>
using namespace std;
int main() {
    const int n = 5;
    float a[n], sum = 0;
    cout << "(Here is your prompt)\n";
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        sum += a[i];
    }
    float avg = sum / n;
    cout << "Average score: " << avg << endl;
    return 0;
}
```

### 示例代码三

```cpp
#include <iostream>
using namespace std;
int main() {
    const int n = 5;
    float sum = 0;
    cout << "(Here is your prompt)\n";
    for (int i = 0; i < n; i++) {
        float a;
        cin >> a;
        sum += a;
    }
    float avg = sum / n;
    cout << "Average score: " << avg << endl;
    return 0;
}
```

### 示例代码四

还可以加入输入范围的检查，避免输入奇怪的东西。

```cpp
#include <iostream>
using namespace std;

int main() {
    int a, b, c, d, e;
    
    // 输入提示
    cout << "Please enter 5 scores between 0 and 100: ";
    
    // 验证每个输入
    cin >> a >> b >> c >> d >> e;
    
    // 检查所有输入是否在有效范围内
    if (a >= 0 && a <= 100 && 
        b >= 0 && b <= 100 && 
        c >= 0 && c <= 100 && 
        d >= 0 && d <= 100 && 
        e >= 0 && e <= 100) {  
        // 计算平均值
        float avg = (a + b + c + d + e) / 5.0f;
        cout << "Average score: " << avg << endl;
    }
    else
    {
        cout << "Please input the correct scores." << endl;
    }

    
    return 0;
}
```



常见错误：
1) 把五个数都声明为整数，但忘了平均值是小数，并且做了整型除法。
2) 为了更好的交互体验，建议提示用户需要输入多少个数。

提示：
1) 本题鼓励使用“数组”和“循环”，这样程序更易扩展。
2) 可进行输入合法性校验，例如要求每个数 <span>x</span> 满足 <span>0</span> &le; <span>x</span> &le; <span>100</span>。
3) `float avg = (a + b + c + d + e) /5.0;`如果这样，a等数据为int，5.0为double，这样除法运算的结果将是double，avg定义为float，会导致“高精度向低精度的转换”，编译会有warning，可以把`5.0`改成`5.0f`来避免警告。

---

## 练习题

大部分同学的练习题都做得很好。下面直接给出答案。

### 1. 无符号整数类型

在C++中，定义无符号整数(unsigned integers)时，可以使用不同的类型，主要取决于所需的存储范围和精度。对于一个64bits系统的环境，填写下面表格。

| 类型名 | 内存字节 | 范围 | 范围（数量级） |
|--------|------------|-------------------|-------------------|
| unsigned char | 1B | 0 ~ 2<sup>8</sup>-1 | 0 ~ 255 (10<sup>2</sup>) |
| unsigned short | 2B | 0 ~ 2<sup>16</sup>-1 | 0 ~ 65535 (10<sup>4</sup>) |
| unsigned int | 4B | 0 ~ 2<sup>32</sup>-1 | 0 ~ 4294967295 (10<sup>9</sup>) |
| unsigned long long | 8B | 0 ~ 2<sup>64</sup>-1 | 0 ~ 1.84e19 (10<sup>19</sup>) |
| uint16_t | 2B | 0 ~ 2<sup>16</sup>-1 | 0 ~ 65535 (10<sup>9</sup>) |
| uint32_t | 4B | 0 ~ 2<sup>32</sup>-1 | 0 ~ 4294967295 (10<sup>19</sup>) |
| size_t | 8B | 0 ~ 2<sup>64</sup>-1 | 0 ~ 1.84e19 (10<sup>19</sup>) |

## 2. 字符变量

若 `char c = 's';` 回答问题：

1) 给出变量c内存表示；
2) 给出下面代码的执行结果：
   ```cpp
   char c = 's';
   std::cout << "c: " << c++ << "\t";
   std::cout << (int)c << '\t' << c + 1 << '\t' << static_cast<char>(c + 1) << '\n';
   ```
3) 给出2)代码运行后变量c的内存表示。

**答案：**

1) c内存表示：`0x73`，即二进制 `01110011`
2) 结果：`c: s	116	117	u`
3) 代码运行后变量c的内存表示：`01110100`（即116的补码，对应字符't'）
   
   这里有同学写了`01110101`，可能是认为c在c+1之后变成了c+1。c+1只是进行了运算，并没有改变c的值，因此c的内存依旧是`01110100`。

## 3. 浮点数运算误差

对于下面代码：

```cpp
#include <iostream>
#include <cmath>
using namespace std;
int main() {
    double x = 2 - sqrt(2.0) * sqrt(2.0); // sqrt函数用于开平方根，在<cmath>中定义
    cout << x << endl;
}
```

a) 上面代码 `2 - sqrt(2.0) * sqrt(2.0)` 表达的数学表达式是什么？  
b) 给出代码运行结果，并分析原因。

**答案：**

a) 数学表达式：
<math xmlns="http://www.w3.org/1998/Math/MathML">
  <mn>2</mn>
  <mo>-</mo>
  <msqrt>
    <mn>2</mn>
  </msqrt>
  <mo>&#xB7;</mo>
  <msqrt>
    <mn>2</mn>
  </msqrt>
</math>

b) 结果：`-4.44089e-16`，一个非常接近0的实数。原因：实数运算、存储存在误差（浮点数精度问题）

有的同学认为是0，有的同学回答非常小的数，还是应该用代码跑一下看看结果再作出回答。

有的同学不会输入根号，可以在word文档的“插入”模块中插入“公式”，使文档更美观。

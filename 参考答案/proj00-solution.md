# Proj00 参考答案

## 术语表

| 术语 | 说明 |
|---:|:---|
| 原码 | 正数直接按绝对值二进制表示；负数符号位为 1，其余位为数值的绝对值 |
| 反码 | 正数与原码相同；负数为原码 |
| 补码 | 正数与原码相同；负数 = 反码 + 1（机器内部统一使用） |

---

## 问题 1

<span>+87 = 2<sup>6</sup> + 2<sup>4</sup> + 2<sup>2</sup> + 2<sup>1</sup> + 2<sup>0</sup></span>

因此 [<sub>-87</sub>]<sub>原</sub> = [<sub>-87</sub>]<sub>补</sub> = `0000 0000 0101 0111`。左侧补 0 以补足 16 位。

按 4 位一组转为十六进制：<sub>(+87)</sub><sub><sub>10</sub></sub> = <sub>(+0057)</sub><sub><sub>16</sub></sub>。

另一种思路：<span>+87 = 5 × 16<sup>1</sup> + 7 × 16<sup>0</sup></span>，因此 <span>(+87)<sub>16</sub> =</span> `0x57`。

<span>[-87]<sub>原</sub> =</span> `1000 0000 0101 0111` <span>=</span> `0x8057`。

<span>[-87]<sub>反</sub> =</span> `1111 1111 1010 1000`。

<span>[-87]<sub>补</sub> =</span> `1111 1111 1010 1001` <span>=</span> `0xFFA9`。

> 建议：写十六进制时使用前缀 `0x`，这是计算机的标识符。也可以在末尾写下表16，这是人类的读取方式。
> 
> 二进制每 4 位加一个空格能显著提升可读性（多数同学容易忽略）。
>
> 题中给出了“机器字长为16位(16 binary bits)”，因此二进制应为16位，十六进制应为4位。显示长二进制串时（例如 16 位、32 位）请保持对齐，千万不要缺前导 0。

### 常见错误示例

```
00000000 00000057, 0FFFFFFF FFFFFFA9, 1FFFFFFF FFFFFFA9, 00000057, FFFFFFA9   <-- 位数不匹配或高位乱填
+0000000001010111, 1000000001010111, +0057, -FFA9                               <-- 不需要显式正负号
-87 = 0xFFA8                                                                    <-- 0xFFA8 是偶数，低位判断错误
C09D                                                                            <-- 随机/进制转换错误
57, D7, A9                                                                      <-- 没补足到 4 位十六进制宽度
```

---

## 问题 2

两个数 <span>X<sub>1</sub>, X<sub>2</sub></span> 的最高位都为 1，因此它们都是负数。

<span>X<sub>1</sub> = -(0010 1010)<sub>2</sub> = -0x2A</span>，故 <span>X<sub>1</sub> = -(2 × 16 + 10) = -42</span>。

<span>[X<sub>2</sub>]<sub>补</sub> = 1010 1010</span>。若暂按无符号解释：<span>1010 1010<sub>2</sub> = 170</span>，再按补码规则减去 <span>2<sup>8</sup></span> 得 <span>X<sub>2</sub> = 170 - 256 = -86</span>。

这道题大家做得都非常好，只有少数同学出错。

---

## 问题 3

### (1) 基本移位 / 乘除实例
x<sub>补</sub> = 0001 0011 = x<sub>原</sub> = 19

4x = 76<sub>10</sub> = 0100 1100<sub>2</sub>

8x = 152<sub>10</sub> = 1001 1000<sub>2</sub>

x / 4 = 4<sub>10</sub> = 0000 0100<sub>2</sub>

得到：

* [4x]<sub>补</sub> = 0100 1100
* [8x]<sub>补</sub> = 1001 1000 （符号位变为 1，结果为负，说明溢出/越界）
* [x/4]<sub>补</sub> = 0000 0100 （低位截断）

对 8x 也可用“竖式”乘法（本质是左移 3 位并补 3 个 0）。

示意（伪排版）：
```
  0001 0011
× 0000 1000
------------
  1001 1000
```

除法 / 右移时要注意：算术右移需要符号扩展；逻辑右移填 0 会改变负数值。

若在补码运算中发生数据超范围，可在解答中标注“溢出”以示说明。对于错误的标注对后续程序的编写是有利的。

### (2) 负数移位示例

<span>y<sub>补</sub> = 1111 0100 = (-12)<sub>10</sub></span>

<span>4y = (-48)<sub>10</sub></span>

<span>[4y]<sub>补</sub> =</span> `1101 0000`

<span>8y = (-96)<sub>10</sub></span>

<span>[8y]<sub>补</sub> =</span> `1010 0000`

<span>y/4 = (-3)<sub>10</sub></span>

<span>[y/4]<sub>补</sub> =</span> `1111 0100`（算术右移保留符号位 1）

### 常见错误

```
1. 只做位移但没核对结果符号或是否溢出。
2. 写出 0100.11 之类含小数点的结果（整数移位不产生小数）。
3. 未补足 8 位或 16 位，导致宽度不一致。
```

### (3) 规则总结

1. 补码乘以 <span>2<sup>k</sup></span> 相当于左移 <span>k</span> 位并丢弃（溢出）高位，<span>k ≥ 0</span>。
2. 补码除以 <span>2<sup>k</sup></span>（或乘以 <span>2<sup>-k</sup></span>）相当于算术右移 <span>k</span> 位：正数左侧补 0，负数左侧补 1（即符号位复制），<span>k ≥ 0</span>。

> 注意：逻辑右移一律补 0，只适用于无符号场景；算术右移才保持符号。


### (4) 结论证明

#### 结论 1：补码乘以 <span>2<sup>k</sup></span> 相当于左移 <span>k</span> 位并丢弃高位

设 <span>A</span> 是一个 <span>n</span> 位补码整数，其值表示为：
<div style="text-align: center;">
<span>A = -a<sub>n-1</sub> · 2<sup>n-1</sup> + ∑<sub>i=0</sub><sup>n-2</sup> a<sub>i</sub> · 2<sup>i</sup></span>
</div>
其中 <span>a<sub>i</sub></span> 是二进制位（0 或 1），<span>a<sub>n-1</sub></span> 是符号位。

乘以 <span>2<sup>k</sup></span> 后：
<div style="text-align: center;">
<span>A · 2<sup>k</sup> = -a<sub>n-1</sub> · 2<sup>n-1+k</sup> + ∑<sub>i=0</sub><sup>n-2</sup> a<sub>i</sub> · 2<sup>i+k</sup></span>
</div>

左移 <span>k</span> 位操作将每个位向左移动 <span>k</span> 位，低位补 0，但只保留 <span>n</span> 位，因此高位被丢弃。这相当于计算：
<div style="text-align: center;">
<span>(A · 2<sup>k</sup>) mod 2<sup>n</sup></span>
</div>
在补码表示中，左移 <span>k</span> 位并丢弃高位正好得到该结果，因此与乘以 <span>2<sup>k</sup></span> 等价（忽略溢出）。

#### 结论 2：补码除以 <span>2<sup>k</sup></span>（或乘以 <span>2<sup>-k</sup></span>）相当于算术右移 <span>k</span> 位

算术右移 <span>k</span> 位时，正数左侧补 0，负数左侧补 1（符号位复制），以保持符号。

对于正数（符号位为 0），算术右移 <span>k</span> 位相当于整数除法除以 <span>2<sup>k</sup></span>（向下取整），因为右移后值减小。

对于负数（符号位为 1），补码值可表示为：
<div style="text-align: center;">
<span>A = -2<sup>n</sup> + B</span>
</div>
其中 <span>B</span> 是无符号值（<span>0 ≤ B < 2<sup>n-1</sup></span>)。除以 <span>2<sup>k</sup></span> 时：
<div style="text-align: center;">
<span>⌊A/2<sup>k</sup>⌋ = ⌊(-2<sup>n</sup> + B)/2<sup>k</sup>⌋ = -2<sup>n-k</sup> + ⌊B/2<sup>k</sup>⌋</span>
</div>
算术右移 <span>k</span> 位操作相当于：
- 将 <span>B</span> 右移 <span>k</span> 位（低位丢弃），左侧补符号位（1），这正好得到 <span>-2<sup>n-k</sup> + ⌊B/2<sup>k</sup>⌋</span>，与除以 <span>2<sup>k</sup></span> 结果一致。

因此，算术右移 <span>k</span> 位等价于除以 <span>2<sup>k</sup></span>（向下取整）。

---

## 问题 4

1）n 位有符号整数补码范围：[-2<sup>n</sup>, 2<sup>n</sup>-1]。32 位有符号整数补码范围：[-2<sup>31</sup>, 2<sup>31</sup>-1]。

常见错误：写成 [-2<sup>16</sup>, 2<sup>16</sup>-1] 或者描述为“-2<sup>31</sup> to 2<sup>31</sup>-1”但未说明区间端点包含。

2）两个算例需要9位补码表示，n = 8 时都产生溢出

69 + 96 = 0 1010 0101<sub>补</sub> 

--> 1010 0101<sub>补</sub>

(-111) + (-77) = 1 0100 0100<sub>补</sub> 

--> 0100 0100<sub>补</sub>

---


## 问题 5 —— 中点算法
根据上题加法运算可能导致溢出，关注对可能导致“溢出”问题的处理。

这道题大部分同学没有做出回答。下面请看答案。

算法思路：a,b异号采用 `(a+b)/2` 计算中点，a,b同号采用 `a + (b-a)/2` 计算中点

```pseudo
Function midpoint(a, b)
Input: a,b为两个有符号的数
Output：a,b 均值（向0取整）
  if ((a>=0) and (b<=0)) or ((a<=0) and (b>=0))     
      return (a+b)/2
  else
      return a + (b-a)/2
```

案例：

a,b 异号时：

`midpoint(a,b) = (a+b)/2`

`midpoint(69, -96) = (69 - 96)/2 = -13`

`midpoint(111, -77) = (111 - 77)/2 = 17`

a,b 同号时：

`midpoint(a,b) = a + (b-a)/2`

`midpoint(69, 96) = 69 + (96-69)/2 = 69 + 13 = 82`

`midpoint(-111, -77) = -111 + (-77 + 111)/2 = -94`

### 常见错误
部分同学先计算a/2和b/2，这样从思路上避免了更大的数字。但目前操作的数都是整数，对于奇数x，x/2会导致数值损失，如3/2=1而不是1.5。因此这种方法是不好的。

### 其他思路
有同学提出了一种方法，先进行计算，再判断当前状况。如果出现溢出，再通过一定方法进行补救。这种思路虽然较为复杂，步骤多，但也能完成问题。同学们可以思考一下如何实现这一思路。


---


## 问题 6 —— 伪代码示例

下面给出“求三个数最小值”和“求 n 个数最小值”的若干写法。可对比它们的比较次数与可读性。

问题1: 从键盘上输入三个整数，输出其中的最小数
方法1: 直接比较所有条件
```pseudo
INPUT a, b, c
IF a <= b AND a <= c THEN
    min = a
ELSE IF b <= a AND b <= c THEN
    min = b
ELSE
    min = c
PRINT min
```

<div STYLE="page-break-after: always;"></div>

方法2: 使用临时变量逐步比较
```pseudo
READ a, b, c
min = a
IF b < min THEN
    min = b
IF c < min THEN
    min = c
PRINT min
```
方法3: 使用嵌套条件（简化版）
```pseudo
READ a, b, c
IF a < b THEN
    min = a
ELSE
    min = b
IF c < min THEN
    min = c
PRINT min
```
问题2: 若有10个整数，求其中的最小数
方法1: 使用循环和变量（迭代比较）
```pseudo
// 假设从键盘输入10个整数
min = FIRST_INPUT  // 读取第一个整数并赋给min
FOR i FROM 2 TO 10
    READ num
    IF num < min THEN
        min = num
PRINT min
```
方法2: 使用数组和循环
```pseudo
DECLARE arr[10]
FOR i FROM 0 TO 9
    READ arr[i]
min = arr[0]
FOR i FROM 1 TO 9
    IF arr[i] < min THEN
        min = arr[i]
PRINT min
```
其他方法：还可以通过分治、递归、排序等算法完成本题要求，其中排序算法虽然能完成本题设计要求，但算法效率较低。感兴趣的同学可以在网上查阅。

> 提示：
> 1. 可以通过“跟踪变量变化”来检验逻辑正确性。
> 2. 避免无意义操作（例如 m = m）或无意义变量。
> 3. 若需要优化进一步减少比较，可研究分支预测和数据分布。

## 格式问题
部分同学反馈word格式难以编辑，熟练掌握各种办公软件是同学们上大学必备的技能。同学们可以学学word、ppt以及excel等的使用，从而**采用word、pdf完成简答题的解答**。尽量少用手写在纸上然后拍照贴进word的方法。

除了word，还有一些基于代码的排版工具，如markdown（本助教最喜欢的）、LaTex（理工科必备）、Typst（前任助教最喜欢的）。同学们也可以了解一下这些排版工具。

在本次作业中，李欣宇同学的word排版非常好，如果李欣宇同学愿意的话可以给大家分享一下。万淞婴同学反馈在word中很难打出短除法，但吕梦萱解决了这一问题，这是很有创新的尝试。

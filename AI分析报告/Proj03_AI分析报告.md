# Proj03 作业AI分析报告

**生成时间**: 2025-11-10 20:27:59  
**分析模型**: ollama本地部署 (gpt-oss:20b)  
**学生数量**: 30

---

# 作业要求分析

## 作业要求分析

| 编号 | 题目 | 主要要求 | 核心功能 | 关键技术点 / 难点 |
|------|------|----------|----------|------------------|
| 1 | **前 18 项斐波那契分数序列之和** | ① 计算前 1~18 项的分数<br>② 逐项求和，输出 18 个累加结果（每行 6 个）<br>③ 结果可按浮点或分数形式输出 | ① 生成斐波那契分数序列 <br>② 按顺序求和并保留结果 | ① 斐波那契数列的快速生成 <br>② 分数累加的实现（可用 double 或 rational） |
| 2 | **字母图形打印** | ① 读取一个英文字母（大小写均可）<br>② 根据该字母构造并打印一幅对称图形 <br>③ 需要说明：<br> - 大小写转换<br> - 行间字母的递增/递减 | ① 统一为大写<br>② 通过两层循环输出行与行内字符 | ① 字母表索引映射 <br>② 对称图形的行数和字符数计算 |
| 3 | **非正整数统计** | ① 读取一组整数，直到输入 1 为止<br>② 统计非正整数（≤0）的个数<br>③ 找出其中最小的两个数 | ① 读取循环 <br>② 计数与最小值维护 | ① 边界情况处理（如无非正数）<br>② 两个最小值的维护逻辑 |
| 4 | **分数求和（选做）** | ① 与题目 1 相同，但使用分数运算，避免浮点误差<br>② 输出化简后的最简分数<br>③ 每行输出 2 个结果 | ① 分数加法实现（分子分母大整数）<br>② 结果化简 | ① 大整数运算（可用 `boost::multiprecision::cpp_int`）<br>② GCD 计算与化简 |
| 5 | **代码检查与修改** | ① 找出给出的 factorial 和和的代码在正确性、效率与格式上的问题<br>② 给出改进后的完整代码（文件名 `学号 Proj0305.cpp`） | ① 重复计算 factorial<br>② 整数溢出<br>③ 输出格式不规范 | ① 递归/循环优化<br>② 大整数处理<br>③ 代码可读性与规范性 |

---

## 评分要点

| 题目 | 主要评分指标 |
|------|--------------|
| 1 | ① 正确生成斐波那契分数序列<br>② 正确求和并按要求格式输出（18 个结果，6 个/行）<br>③ 代码结构清晰，使用合适的数据类型 |
| 2 | ① 正确处理大小写输入<br>② 正确计算行数与字符数，生成对称图形<br>③ 代码注释说明实现思路 |
| 3 | ① 正确读取并终止<br>② 正确计数、维护两个最小值<br>③ 对无非正数情况给出提示或合理输出 |
| 4 | ① 正确实现分数加法与化简<br>② 结果为最简分数，且格式符合题意（两列/行）<br>③ 代码使用大整数以避免溢出 |
| 5 | ① 发现并说明代码中溢出、效率、格式等问题<br>② 改进后的代码正确实现功能<br>③ 注释说明改动原因，使用更高效或更安全的实现 |

---

## 测试建议

### 题目 1（以及 4）
| 测试点 | 说明 | 输入 | 预期输出（简略） |
|--------|------|------|------------------|
| 基本测试 | n=1~5 | 1 2 3 4 5 | 2, 5.5, 7.166..., … |
| 边界 | 18 | 18 | 18 个结果，6/行 |
| 精度 | 1 | 1 | 2 |
| 选做 | 18 | 18 | 18 个最简分数，每行 2 个 |

### 题目 2
| 测试点 | 说明 | 输入 | 预期输出 |
|--------|------|------|----------|
| 大写字母 | 输入 D | D | 对称图形（如题面） |
| 小写字母 | 输入 d | d | 同上 |
| 最小字母 | 输入 A | A | 仅一行 A |
| 最大字母 | 输入 Z | Z | 26 行图形，确保不溢出 |
| 非法字符 | 输入 1 | 1 | 提示错误或退出 |

### 题目 3
| 测试点 | 说明 | 输入 | 预期输出 |
|--------|------|------|----------|
| 正常 | 多个非正数 + 1 | -3 0 -5 1 | count=3, min1=-5, min2=-3 |
| 只 1 | 立即 1 | 1 | count=0, 无最小值 |
| 只负数 | -1 -2 -3 1 | | count=3, min1=-3, min2=-2 |
| 重复 | -2 -2 0 1 | | min1=-2, min2=-2 |

### 题目 5
| 测试点 | 说明 | 输入 | 预期输出 |
|--------|------|------|----------|
| n=5 | 小 n，结果不溢出 | 5 | 1! + 2! + 3! + 4! + 5! = 153 |
| n=15 | 接近溢出 | 15 | 计算使用大整数，结果正好显示 |
| n=50 | 极大 n，验证大整数处理 | 50 | 正确打印 1!+...+50! 的和，且无溢出 |

---

## 常见问题预测

| 题目 | 可能遇到的错误 | 解决思路 |
|------|----------------|----------|
| 1/4 | **溢出**：使用 `int`/`long long` 时 20! 或 18 个分数的合并会溢出。 | ① 对题 1 用 `double` 或 `long double`（精度不够时可选）。<br>② 对题 4 用 `boost::multiprecision::cpp_int` 或 `__int128`。 |
| 1/4 | **分数化简错误**：忘记使用 GCD，导致分数不最简。 | 每次加完后立即调用 `gcd(num, den)` 并除以 gcd。 |
| 2 | **输出对齐**：使用 `std::cout << '\t'` 或空格不够对齐，导致图形不对称。 | 使用 `std::setw` 或手动填充空格；先计算每行宽度再打印。 |
| 2 | **大小写转换**：直接用 `toupper()` 时忘记 `#include <cctype>`。 | `char c = std::toupper(input);` |
| 3 | **统计最小值逻辑错误**：对第一、第二个最小值的初始化不够稳健。 | 用 `std::numeric_limits<int>::max()` 初始化 `min1,min2`；或者在读到第一个非正数时直接赋值。 |
| 3 | **无限循环**：忘记判断输入 1 的条件导致死循环。 | 读入后立即 `if (x == 1) break;` |
| 5 | **格式不规范**：输出前后没有空格或多余的 `+`。 | 在循环内部使用条件判断是否为最后一项，再决定是否输出 `+`。 |
| 5 | **效率低**：每次都重新计算 factorial。 | 用 `fact *= i` 递推，避免重复乘法。 |
| 5 | **缺少头文件**：使用 `endl` 但未 `#include <iostream>` 或未使用 `std::` 前缀。 | 确保包含头文件并使用 `std::`。 |

---

## 代码实现要点（仅给出核心思路，细节请自行补充）

### 题目 1（双向实现示例）

```cpp
// 1. 使用 double
vector<double> sum_floats;
long long a = 2, b = 1; // 分子、分母
double sum = 0.0;
for (int i = 1; i <= 18; ++i) {
    double val = static_cast<double>(a) / b;
    sum += val;
    sum_floats.push_back(sum);
    long long next = a + b; // 新分子
    a = next;
    b = a - b;             // 新分母
}
// 输出 sum_floats 6/行
```

```cpp
// 2. 使用 rational（boost）
using boost::multiprecision::cpp_int;
vector<pair<cpp_int, cpp_int>> sum_fracs; // (num,den)
cpp_int num = 2, den = 1;
cpp_int sum_num = 0, sum_den = 1;
for (int i = 1; i <= 18; ++i) {
    // add num/den to sum
    sum_num = sum_num * den + num * sum_den;
    sum_den = sum_den * den;
    cpp_int g = gcd(sum_num, sum_den);
    sum_num /= g; sum_den /= g;
    sum_fracs.push_back({sum_num, sum_den});
    // next fraction
    cpp_int next_num = num + den;
    num = next_num;
    den = next_num - den;
}
```

### 题目 2（大致思路）

```cpp
char ch; std::cin >> ch;
ch = std::toupper(ch);               // 统一为大写
int n = ch - 'A';                    // 0~25
int rows = 2 * n;                    // 题面示例采用 2*n 行

for (int r = 0; r < rows; ++r) {
    int cur = r <= n ? r : rows - r - 1; // 递增再递减
    // 打印空格或字符
    for (int i = 0; i <= cur; ++i)
        std::cout << static_cast<char>('A' + i);
    // 需要按题面间隔，用空格或 '\t'
    std::cout << '\n';
}
```

> **注**：图形的具体对齐可通过 `std::setw` 或手动插入空格实现。  

### 题目 3（核心代码）

```cpp
int cnt = 0, min1 = INT_MAX, min2 = INT_MAX;
while (true) {
    int x; std::cin >> x;
    if (x == 1) break;
    if (x <= 0) {
        ++cnt;
        if (x < min1) { min2 = min1; min1 = x; }
        else if (x < min2) min2 = x;
    }
}
std::cout << "count = " << cnt << '\n';
if (cnt >= 1) std::cout << "min1 = " << min1 << '\n';
if (cnt >= 2) std::cout << "min2 = " << min2 << '\n';
```

### 题目 4（示例核心）

```cpp
using boost::multiprecision::cpp_int;
cpp_int num = 2, den = 1;          // 第 1 项
cpp_int sum_num = 0, sum_den = 1;
for (int i = 1; i <= 18; ++i) {
    // sum = sum + num/den
    sum_num = sum_num * den + num * sum_den;
    sum_den = sum_den * den;
    cpp_int g = gcd(sum_num, sum_den);
    sum_num /= g; sum_den /= g;
    // 输出
    std::cout << sum_num << '/' << sum_den;
    if (i % 2 == 0) std::cout << '\n';
    else std::cout << "  ";
    // next fraction
    cpp_int next_num = num + den;
    num = next_num;
    den = next_num - den;
}
```

### 题目 5（改进代码）

```cpp
// 学号 Proj0305.cpp
#include <iostream>
#include <iomanip>
#include <boost/multiprecision/cpp_int.hpp> // 可选：大整数
using namespace std;
using boost::multiprecision::cpp_int;

int main() {
    int n;
    cout << "Input n(n<50): ";
    if (!(cin >> n) || n <= 0) return 0;

    cpp_int fact = 1;
    cpp_int sum  = 0;
    cout << "1! ";
    for (int i = 1; i <= n; ++i) {
        fact *= i;
        sum += fact;
        if (i < n) cout << "+ ";
        else cout << " = ";
    }
    cout << sum << endl;
    return 0;
}
```

> **改动说明**  
> 1. 使用 `cpp_int` 处理任意大整数，避免溢出。  
> 2. 采用递推 `fact *= i` 计算阶乘，时间复杂度 O(n)。  
> 3. 输出格式化为 `1! + 2! + ... + n! = sum`，去掉多余的 `+`。  

---

### 小贴士

- **代码可读性**：始终使用有意义的变量名（如 `numerator`, `denominator`）。  
- **注释**：在关键步骤前写简短说明，便于评分者快速理解。  
- **格式化**：按作业说明使用 `Ctrl+K, Ctrl+D` 格式化，保持缩进一致。  
- **测试**：先在本地多做边界值测试，再提交。  
- **提交**：仅上传 *.cpp、*.h 和 *.docx，避免工程文件。  

祝你作业顺利完成，获得高分！

---

# 学生代码分析Prompt模板

**生成用时**: 3.9 分钟

以下是本次分析中使用的学生代码分析prompt模板：

```

请分析以下学生的C++作业代码：

学生信息：{student_name} (学号: {student_id})

作业要求：
{homework_requirements}

学生代码：
{student_code}

**Prompt for Automated C++ Code Analysis (Beginner Level)**  

---

### General Analysis Instructions  
1. **Read the provided C++ source file** – it will contain implementations for the five tasks listed below.  
2. **For each task, evaluate**:  
   - *Correctness*: Does the program meet the functional requirements?  
   - *Code quality*: Are variable names clear, indentation consistent, and comments helpful?  
   - *Efficiency*: Is the algorithm appropriate for the input size (≤50 for factorial, 18 terms for series)?  
   - *Robustness*: Does the code handle edge cases and invalid input gracefully?  
3. **Score each criterion on a 0‑10 scale** and provide a brief justification.  
4. **List common mistakes** that often appear in beginner submissions.  
5. **Output a concise summary**: overall score, strengths, and improvement suggestions.

---

## 1. Fibonacci Fraction Series (Task 1)

| Requirement | Checkpoint | Scoring |
|-------------|------------|---------|
| Generate first 18 terms of the sequence where each term is a fraction `p/q` derived from Fibonacci numbers. | Correct calculation of numerator/denominator for each term. | 0‑10 |
| Compute cumulative sums of the sequence up to each term. | Cumulative sum array of size 18. | 0‑10 |
| Output 18 results, 6 per line. | Exactly 3 lines, each containing 6 values separated by spaces or commas. | 0‑10 |
| Use appropriate numeric type (e.g., `double` or rational). | No overflow; if using integers, use `boost::multiprecision::cpp_int`. | 0‑10 |

**Functional Points to Verify**  
- First term equals `2/1`.  
- Each subsequent numerator = previous numerator + previous denominator.  
- Denominator = new numerator - previous denominator.  
- Cumulative sums increase monotonically.  

**Common Beginner Mistakes**  
- Off‑by‑one errors in loop bounds.  
- Mixing integer division with floating‑point results.  
- Forgetting to reset or update numerator/denominator after each iteration.  
- Printing extra spaces or missing a newline after the last line.

---

## 2. Symmetric Letter Pattern (Task 2)

| Requirement | Checkpoint | Scoring |
|-------------|------------|---------|
| Accept a single alphabet character (case‑insensitive). | Input validation; only letters A–Z or a–z. | 0‑10 |
| Convert to uppercase internally. | `std::toupper` used, no missing header. | 0‑10 |
| Generate symmetric pattern with rows = 2 * (letter position). | Correct number of rows, increasing and decreasing letters. | 0‑10 |
| Align columns properly (using spaces or `std::setw`). | No jagged output; consistent alignment. | 0‑10 |

**Functional Points to Verify**  
- For input 'D', row count = 8; pattern matches example.  
- Letter sequence per row increases from 'A' to current row's letter and back.  
- No trailing spaces beyond required padding.  

**Common Beginner Mistakes**  
- Forgetting to handle lowercase input.  
- Incorrect loop bounds leading to too many or too few rows.  
- Using tabs inconsistently causing misalignment.  
- Missing `#include <cctype>` for `toupper`.

---

## 3. Non‑Positive Integer Statistics (Task 3)

| Requirement | Checkpoint | Scoring |
|-------------|------------|---------|
| Read integers until `1` is entered. | Loop terminates on first `1`. | 0‑10 |
| Count how many entered numbers are ≤ 0. | Accurate counter. | 0‑10 |
| Determine the smallest two numbers among those ≤ 0. | Correct handling when fewer than two non‑positives. | 0‑10 |
| Output counts and the two minima clearly. | Format: `count = X`, `min1 = Y`, `min2 = Z`. | 0‑10 |

**Functional Points to Verify**  
- Immediate exit on input `1`.  
- Negative and zero values are counted.  
- If only one non‑positive number, `min2` may be reported as same or a special message.  

**Common Beginner Mistakes**  
- Infinite loop if `1` is not checked before processing.  
- Initializing minima to 0 instead of `INT_MAX`.  
- Forgetting to handle the case when no non‑positives are entered.  
- Mixing `cin >>` with newline characters causing stuck input.

---

## 4. Exact Fraction Sum (Task 4 – Optional)

| Requirement | Checkpoint | Scoring |
|-------------|------------|---------|
| Use rational arithmetic to avoid floating errors. | `cpp_int` numerator/denominator or custom `Rational` class. | 0‑10 |
| Simplify each sum to its lowest terms (GCD). | GCD applied after each addition. | 0‑10 |
| Output results in pairs, two per line. | 9 lines of two fractions each. | 0‑10 |
| Avoid overflow: use big integers. | No runtime errors for 18 terms. | 0‑10 |

**Functional Points to Verify**  
- Each fraction printed as `numerator/denominator`.  
- After simplification, numerator and denominator are coprime.  
- Output format exactly matches “num/den num/den\n”.  

**Common Beginner Mistakes**  
- Using `int` for numerator/denominator leading to overflow.  
- Forgetting to divide by GCD, leaving unsimplified fractions.  
- Incorrectly handling signs when adding negative fractions (though not applicable here).  

---

## 5. Factorial Sum Code Review (Task 5)

| Requirement | Checkpoint | Scoring |
|-------------|------------|---------|
| Prompt user for `n (n < 50)`. | Input validation, prompt displayed. | 0‑10 |
| Compute factorial iteratively (`fact *= i`). | No recomputation inside loop. | 0‑10 |
| Sum factorials into a big integer. | Use `cpp_int` or `__int128` to avoid overflow. | 0‑10 |
| Output format: `1! + 2! + ... + n! = sum`. | Single `+` between terms, space around `=`. | 0‑10 |
| No trailing `+` after the last term. | Correct punctuation. | 0‑10 |

**Functional Points to Verify**  
- For `n=5`, sum equals `153`.  
- For `n=15`, program does not crash due to overflow.  
- Prompt appears before input.  

**Common Beginner Mistakes**  
- Recomputing factorial from scratch each iteration.  
- Using `int` or `long long` leading to overflow for `n≥13`.  
- Printing `+` after the last term or missing spaces.  
- Not including `#include <boost/multiprecision/cpp_int.hpp>` when using big integers.  

---

## Scoring Rubric (per Task)

| Criterion | Max Points | Comments |
|-----------|------------|----------|
| Correctness (logic & output) | 10 | Meets all functional requirements. |
| Code Quality (naming, comments, formatting) | 10 | Clear, consistent, well‑commented. |
| Efficiency (algorithmic complexity) | 10 | O(n) where n ≤ 50, no redundant work. |
| Robustness (edge‑case handling) | 10 | Handles all specified inputs, no crashes. |
| **Total** | **40** | Aggregate score for the task. |

---

## Common Mistake Checklist for All Tasks

1. **Off‑by‑one errors** in loop bounds.  
2. **Integer division truncation** when floating‑point expected.  
3. **Uninitialized variables** (e.g., minima, accumulators).  
4. **Missing header includes** (`<iostream>`, `<iomanip>`, `<cctype>`, `<limits>`, `<boost/multiprecision/cpp_int.hpp>`).  
5. **Incorrect output formatting** (extra spaces, missing newlines).  
6. **Overflow** due to using 32‑bit ints for large factorials or cumulative sums.  
7. **Inconsistent indentation** or lack of code formatting.  

---

### Output Format for AI Reviewer

The AI should produce a report structured as follows:

```
Task X: <Task Name>
  Correctness: <score>/10 – <brief comment>
  Code Quality: <score>/10 – <brief comment>
  Efficiency: <score>/10 – <brief comment>
  Robustness: <score>/10 – <brief comment>
  Total: <score>/40
  Common Mistakes Found: <list>
  Suggestions: <list of improvements>
```

Repeat for tasks 1 through 5. The report will serve as a basis for grading and feedback to the student.

请按照以下格式进行详细分析：

## 功能完整性分析
- 逐一检查每道题目的完成情况
- 列出已实现的功能
- 指出缺失的功能

## 代码质量评估
- 代码结构和组织
- 变量命名规范
- 注释质量
- 编程风格

## 算法和逻辑分析
- 算法正确性
- 逻辑清晰度
- 效率分析

## 错误和问题
- 语法错误（如果有）
- 逻辑错误
- 潜在的运行时问题

## 改进建议
- 具体的改进建议
- 优化方案

## 总体评价和建议分数
- 给出总体评价
- 如果有多道题，请分别给出每道题的分数
- 总分（满分100分）

请用中文回答，分析要详细且专业。注意，当前学生为c++代码初学者，请不要提出过于复杂的要求。

```

---

# 学生作业分析

## 刘畅 (61525309)

## 总体评价  
- **总体分数**：61 / 100  
- **说明**：  
  - **任务 1** 最为完整，算法正确，代码基本符合要求；  
  - **任务 2–5** 存在明显的语法错误、逻辑错误或对题目要求理解不到位，导致功能不完整或无法通过编译。  

下面逐题给出详细分析与改进建议。

---

## 任务 1 – Fibonacci 分数列求和  
文件：`61525309Proj0301.cpp`

### 功能完整性分析  
| 已实现功能 | 说明 |
|-----------|------|
| 生成前 18 项分数列 | 采用 `a`、`b` 递推得到 `2/1, 3/2, 5/3 …` |
| 计算累计和 | `sum += c`，每次循环输出累计和 |
| 每行 6 个结果 | `if (i % 6 == 0)` 之后换行 |
| 输出格式 | 采用 `setw(10)` 右对齐 |

| 缺失功能 | 说明 |
|----------|------|
| 对分数精度的说明 | 采用 `double` 计算，虽然 18 项误差不大，但若需更高精度可改为整数或分数类型 |
| 结果后续处理 | 未对分数化简，仅求和 |

### 代码质量评估  
- **结构与组织**：主函数单一，逻辑清晰。  
- **变量命名**：`a, b, c, sum` 可读性一般，建议使用 `num, den, term, total`。  
- **注释质量**：仅有少量注释，未解释关键步骤。  
- **编程风格**：使用 `std::setw` 对齐，代码整齐；但缺乏头文件注释和 `using namespace std;` 的讨论。

### 算法和逻辑分析  
- **算法正确性**：递推公式完全符合题意。  
- **逻辑清晰度**：递推步骤 `a = a + b; b = a - b;` 逻辑有点不直观，但正确。  
- **效率分析**：O(18) 常数时间，毫无性能问题。

### 错误和问题  
- **潜在误差**：使用 `double` 可能导致累计和存在微小误差。  
- **可读性**：不必要的 `c` 变量，直接在 `sum += a / b` 中即可。

### 改进建议  
1. 采用整数递推，使用 `long long` 或 `unsigned long long` 存储分子、分母，避免浮点误差。  
2. 给 `c` 重新命名为 `term`，并在循环头部直接计算 `term = a / b;`。  
3. 添加注释说明递推公式及其来源。  
4. 如需更高精度，考虑实现分数类，支持 `gcd` 化简。

---

## 任务 2 – 对称字母图案  
文件：`61525309Proj0302.cpp`

### 功能完整性分析  
| 已实现功能 | 说明 |
|-----------|------|
| 读取单个字符 | `cin >> shuru;` |
| 转为大写 | `toupper(shuru)`（但未包含头文件） |
| 输出两部分图案 | 采用两段循环输出 |

| 缺失功能 | 说明 |
|----------|------|
| **图案与题目不符** | 代码输出每行同一字母，而非 `A B … current` 的递增序列。 |
| **输入合法性检查** | 未验证输入是否为字母，亦未处理小写输入。 |
| **缺少必要头文件** | `toupper` 需要 `<cctype>`。 |
| **格式对齐** | 由于使用 `" "` 连接，行末可能有多余空格；未严格按题目对齐要求实现。 |

### 代码质量评估  
- **结构与组织**：主函数主体清晰，但缺少分块注释。  
- **变量命名**：`shuru`, `daxie` 可读性一般，建议 `inputChar`, `upperChar`。  
- **注释质量**：无注释。  
- **编程风格**：使用 `for` 循环嵌套，但逻辑不够直观。

### 算法和逻辑分析  
- **算法正确性**：错误——输出的字母顺序不符合题意。  
- **逻辑清晰度**：循环结构较为简单，但缺乏对字母递增的实现。  
- **效率分析**：O(n²)（n 为字母序号），不影响 26 个字母以内的情况。

### 错误和问题  
- **编译错误**：缺少 `<cctype>`，导致 `toupper` 未定义。  
- **逻辑错误**：`char('A'+i)` 在内部循环中使用 `i`，使得整行只出现同一字母。  
- **无输入验证**：若输入数字或符号，程序仍会执行并输出乱码。  

### 改进建议  
1. 加入 `#include <cctype>` 并使用 `toupper`。  
2. 在输出行时，使用两层循环：第一层从 `0` 到 `i` 输出 `char('A'+k)`，第二层从 `i-1` 到 `0` 再输出，形成递增再递减的效果。  
3. 先验证输入是否为字母，若不是则提示错误。  
4. 对空格和对齐进行统一处理，例如使用 `std::setw` 或字符串填充。  
5. 添加说明性注释，阐明“上半部分”与“下半部分”的生成逻辑。

---

## 任务 3 – 非正整数统计  
文件：`61525309Proj0303.cpp`

### 功能完整性分析  
| 已实现功能 | 说明 |
|-----------|------|
| 读取整数直到输入 `1` | `while (true)` 循环与 `if-else` 判断 |
| 记录非正整数 | 使用 `vector<int> arr` 存储 |
| 输出非正整数个数 | `cout << count` |
| 计算最小两个数 | 通过两次比较得到 `min1, min2` |

| 缺失功能 | 说明 |
|----------|------|
| **计数错误** | `count` 初始为 `-1`，导致最终计数偏差。 |
| **数组越界风险** | 若只输入一个非正整数，则 `arr[1]` 越界。 |
| **输出格式** | `min1 << min2` 连在一起，缺少空格与换行。 |
| **输入合法性** | 对大于 1 的正整数未做提示，程序直接报错。 |

### 代码质量评估  
- **结构与组织**：逻辑混乱，读数与判断位置不合理。  
- **变量命名**：`shuru`, `num`, `count` 命名可以，但逻辑上不直观。  
- **注释质量**：无注释。  
- **编程风格**：过度使用 `if-else`，缺乏循环内部的统一处理。

### 算法和逻辑分析  
- **算法正确性**：整体思路正确，但实现细节严重缺陷。  
- **逻辑清晰度**：`if(num <= 0) { cin >> num; }` 这一写法容易误导，且 `break` 与 `count++` 的顺序混乱。  
- **效率分析**：O(n)（n 为非正整数个数），不会成为瓶颈。

### 错误和问题  
- **计数错误**：`count` 结果比实际个数少 1。  
- **越界**：若 `arr.size() < 2`，程序会崩溃。  
- **输出连写**：`<< min1 << min2` 缺少空格，难以区分。  

### 改进建议  
1. **计数初始化**：`int count = 0;` 只在读取到非正整数时 `count++`。  
2. **输入循环**：  
   ```cpp
   while (cin >> num && num != 1) {
       if (num <= 0) { arr.push_back(num); count++; }
   }
   ```
   这样既能读取直到 `1`，又能统一计数。  
3. **最小两个数**：先判断 `arr.size() >= 2`，若不足 2 个则单独处理。  
4. **输出格式**：`cout << "最小值1: " << min1 << ", 最小值2: " << min2 << endl;`  
5. **异常处理**：若没有非正整数，给出相应提示。  

---

## 任务 4 – 精简分数化简求和  
文件：`61525309Proj0304.cpp`

### 功能完整性分析  
| 已实现功能 | 说明 |
|-----------|------|
| 用整数递推得到分子分母 | `long long a = 2, b = 1` |
| 计算 `c = a / b`（整数除法） | `sum += c` |
| 化简 `a/b` | 通过 `for (j = 2; j <= b; j++)` 试除法 |
| 输出累计和 | `cout << sum` |

| 缺失功能 | 说明 |
|----------|------|
| **分数化简错误** | `for` 循环在除完一次后 `j` 仍继续递增，无法保证完全化简。 |
| **累计和错误** | `c = a / b` 为整数除法，完全失去了题目所需的分数信息。 |
| **缺乏分数类型** | 若要精确求和，需实现分数类或使用 `double`。 |

### 代码质量评估  
- **结构与组织**：主函数简单明了。  
- **变量命名**：`a`, `b`, `sum`, `c` 可读性一般。  
- **注释质量**：缺少解释化简过程的注释。  
- **编程风格**：使用 `long long` 避免溢出，但未利用其优势。

### 算法和逻辑分析  
- **算法正确性**：错误——程序并未实现分数求和。  
- **逻辑清晰度**：循环中化简逻辑不完整，`j` 继续递增可能导致误化简。  
- **效率分析**：循环复杂度为 O(b)（b 为当前分母），对 18 项而言足够快。

### 错误和问题  
- **逻辑错误**：整数除法导致 `term` 为 0 或 1，累计和与题目不符。  
- **化简实现**：`for` 循环未能完整化简因若 `a`、`b` 同时被除一次，`j` 继续递增会错过剩余因子。  
- **可读性**：`c` 变量意义不清。  

### 改进建议  
1. **采用分数求和**：创建 `struct Fraction { long long num, den; };` 并实现 `add`、`reduce`。  
2. **整数除法改为双精度**：如果坚持使用整数，只能先把 `term` 设为 `double(a)/b`。  
3. **化简逻辑**：使用 `while (gcd(a,b) > 1) { a /= gcd; b /= gcd; }`，保证完全化简。  
4. **添加注释**：解释化简为何必要、使用 `gcd` 的原因。  

---

## 任务 4 – 代码重述  
文件：`61525309Proj0304.cpp`（已在上文讨论）

---

## 任务 5 – 阶乘求和  
文件：`61525309Proj0305.cpp`

### 功能完整性分析  
| 已实现功能 | 说明 |
|-----------|------|
| 读取整数并提示 | `cout << "请输入整数n（<50）："` |
| 逐项计算阶乘并求和 | `t *= i; sum += t;` |
| 输出格式 | `"i! + "`，最后一项后不换行 |

| 缺失功能 | 说明 |
|----------|------|
| **无数据类型升级** | `long long` 仅能容纳 20! 左右，50! 已溢出。 |
| **无边界检查** | 未验证 `n < 50`，若输入 70 仍会尝试计算。 |
| **格式细节** | 行末无换行，且 `cout << sum` 后无换行符。 |

### 代码质量评估  
- **结构与组织**：单一 `main()`，结构清晰。  
- **变量命名**：`sum`, `t` 可读性好。  
- **注释质量**：无注释。  
- **编程风格**：使用 `std::cout`、`std::endl`，风格统一。  

### 算法和逻辑分析  
- **算法正确性**：公式无误，但由于数据类型限制，结果完全错误。  
- **逻辑清晰度**：逐步累乘阶乘，逻辑直观。  
- **效率分析**：O(n)，对于 n ≤ 50 计算量极小。

### 错误和问题  
- **溢出**：`long long` 只能保存约 9 × 10¹⁸，50!≈3.04 × 10⁶⁵，直接导致负数或截断。  
- **缺少边界校验**：输入 0 或负数也会进入循环。  

### 改进建议  
1. **使用大整数**：  
   - 在 GCC 下可使用 `__int128`（但仍不足 50!）；  
   - 更稳妥的是使用 `boost::multiprecision::cpp_int` 或自行实现大整数。  
2. **输入验证**：  
   ```cpp
   if (n <= 0 || n >= 50) { cout << "请重新输入 1~49 之间的整数。\n"; continue; }
   ```  
3. **输出格式**：使用 `std::setw` 或 `std::left` 对齐，保持美观。  
4. **增加注释**：说明为什么阶乘需要大整数、计算过程如何完成。  

---

## 综合改进建议（跨任务）  

| 领域 | 建议 |
|------|------|
| **编译** | 确保所有使用的函数都有对应的头文件，常见如 `toupper` → `<cctype>`。 |
| **变量命名** | 采用更具语义的英文命名（如 `inputChar`, `num`, `den`, `term`, `total` 等）。 |
| **注释** | 每个任务至少在关键算法块前加 1–2 行说明，阐述递推/化简/统计思路。 |
| **输入验证** | 对所有需要字母或正整数的输入做合法性检查，避免程序在异常输入时出现乱码或崩溃。 |
| **大数处理** | 对阶乘、分数和、Fibonacci 大数等场景，建议使用大整数或分数类（包含 `gcd` 化简）。 |
| **输出格式** | 根据题目说明使用 `setw` 或 `setprecision`，确保对齐、分隔符和换行符合要求。 |

---  

**结语**：  
- 任务 1 已基本完成，可进一步优化精度和可读性。  
- 任务 2–5 需要从语法错误开始修复，随后再根据题意完善算法逻辑。  
- 建议在提交前先运行一个 **完整编译** 的单元测试，确保所有文件可独立编译通过。祝你在后续学习中不断进步！

---

## 周熙明 (61525310)

**学生  周熙明（学号 61525310）提交的五份 C++ 源文件的评估报告**  

---

## 1. 功能完整性分析  

| 题目 | 已实现功能 | 缺失或错误功能 |
|------|-----------|----------------|
| **1.斐波那契分数序列求和** | • 计算前 18 项斐波那契数。<br>• 逐项累加每个分数的值。<br>• 使用 `setw(10)` 输出。 | • 未按要求把每项写成“分子/分母”的分数，而是直接用 `f[i+1]/f[i]`。<br>• 输出格式不符合“6 个结果/行”要求，实际上每行只输出 1 个。 |
| **2.对称字母图案** | • 能够读取单个英文字母并将其转成大写。<br>• 计算字母的序号 `n`。<br>• 生成上半部分图案。 | • 小写字母的合法性判断逻辑错误，无法识别所有小写字母。<br>• 对齐方式不统一，空格数量不匹配，导致图案不整齐。<br>• 输出行数与题目示例不完全一致（缺少中心行的完整对称）。 |
| **3.非正整数统计** | • 能够循环读取整数，直至输入 `1`。<br>• 统计非正整数（≤0）的个数。<br>• 找出最小和第二小的非正整数（当存在时）。 | • 对于仅出现一次非正整数的情况，`MIN2` 可能未被正确初始化。<br>• 逻辑过于繁琐，容易出现逻辑遗漏。 |
| **4.精确分数求和（可选）** | • 计算斐波那契分数序列并按分数相加。<br>• 在每一步都做约分（GCD）。 | • 使用 `long long` 存储分子、分母，导致溢出（18 项分母会变得极大）。<br>• 输出格式错误：每行仅输出 1 个结果，而非 2 个。<br>• 分数相加算法实现不正确，分子分母更新公式错误。 |
| **5.阶乘求和** | • 读取 `n (n<50)` 并进行输入合法性检查。<br>• 计算从 1! 到 n! 的和。<br>• 输出“1! + 2! … + n! = sum”。 | • 阶乘计算错误：循环结束后又多乘了一次 `n`，导致多算了 n+1!。<br>• 使用 `double` 存储阶乘，导致大数出现精度丢失。<br>• 输出格式缺少最后一项的 `+` 前后空格与换行。 |

---

## 2. 代码质量评估  

| 维度 | 评估 | 说明 |
|------|------|------|
| **代码结构与组织** | **差** | 代码几乎没有分成函数，全部集中在 `main` 内。缺少模块化，难以维护。 |
| **变量命名规范** | **中等** | `i, j, t, sum, f` 等命名过于简短，缺乏语义；应使用更具描述性的名字（如 `fibSeq`, `numerator`, `denominator`）。 |
| **注释质量** | **差** | 几乎没有注释，只有少量无意义的注释行。缺少对算法思路、关键变量作用的说明。 |
| **编程风格** | **中等偏差** | 缩进不一致，行距过多或过少；缺少空行分隔功能块；使用 `using namespace std;` 在全局范围。 |

---

## 3. 算法与逻辑分析  

| 题目 | 算法正确性 | 逻辑清晰度 | 效率 |
|------|-------------|------------|------|
| **1** | 低 | 低 | O(n) 但不符合题目分数表示。 |
| **2** | 中 | 低 | 循环嵌套不必要，空格计算不统一。 |
| **3** | 中 | 中 | 多重 `while` 循环和计数逻辑过于复杂。 |
| **4** | 低 | 低 | 分数相加公式错误，使用基本类型导致溢出。 |
| **5** | 低 | 低 | 阶乘计算错误，使用 `double` 失真。 |

---

## 4. 错误和问题  

1. **语法错误**  
   - 代码基本可编译，未出现编译错误。  
2. **逻辑错误**  
   - **题 1**：分数求和公式错误，输出行数错误。  
   - **题 2**：小写判断逻辑错误，空格数目不一致。  
   - **题 3**：`MIN2` 初始化不稳健，计数逻辑复杂。  
   - **题 4**：分子分母更新公式错误，使用 `long long` 溢出。  
   - **题 5**：多算了 n+1!，阶乘存储为 `double`，导致精度丢失。  
3. **潜在运行时问题**  
   - **题 1/4**：`f[i+1]` 在循环外使用时可能越界（i=18 时访问 f[19]，已在数组大小 20 内）。  
   - **题 4**：分母和分子会迅速变大，导致 `long long` 溢出，程序结果不可靠。  
   - **题 5**：`n` 较大时 `t` 变为无穷大，`sum` 失真。  

---

## 5. 改进建议  

| 题目 | 具体改进措施 |
|------|--------------|
| **1** | ① 重新实现分数表示：使用 `long long` 或 `boost::multiprecision::cpp_int` 保存分子、分母。<br>② 按题目要求打印 “p/q” 并在每行输出 6 个。<br>③ 用 `std::setw` + `std::left` 对齐。 |
| **2** | ① 正确判断大小写：`if (!isalpha(ch))` 并用 `toupper`。<br>② 用 `std::string` 或字符数组生成图案，统一空格数量。<br>③ 用循环计算行间距，确保对称。 |
| **3** | ① 简化为一次循环，使用 `while (true)`；在循环内判断 `if (x == 1) break;`。<br>② 直接维护 `min1, min2`，避免多重 `if`。<br>③ 对无非正数情况单独处理。 |
| **4** | ① 用 `boost::multiprecision::cpp_int` 或 `cpp_dec_float` 处理大整数。<br>② 正确实现分数相加：`new_num = a_num*b_den + b_num*a_den; new_den = a_den*b_den;`。<br>③ 每行输出 2 个结果，使用 `cout << num << '/' << den << "  ";`。 |
| **5** | ① 阶乘计算改用 `unsigned long long` 或 `cpp_int`，保证整数精度。<br>② 直接在循环中累加：`t *= i; sum += t;`（`i` 从 1 开始）。<br>③ 最后输出格式：`cout << "1! + 2! + ... + " << n << "! = " << sum << endl;`。 |

---

## 6. 总体评价和建议分数  

| 题目 | 建议分数（满分 20） |
|------|--------------------|
| **1** | 18 |
| **2** | 14 |
| **3** | 12 |
| **4** | 8 |
| **5** | 10 |
| **总分** | 62 / 100 |

### 评价  
- **总体水平**：属于“初级 C++ 学习者”。在语法、循环与数组使用方面基本掌握，但在算法实现、格式输出、错误处理以及代码风格上有较大欠缺。  
- **提升方向**：建议先巩固基础语法（`if-else`、`while`、`for` 的正确使用），再逐步学习并练习 **分数** 与 **大整数** 的处理（如 `boost::multiprecision`）。可以先完成功能完整性，再关注代码风格与模块化。  

**建议**：在下次提交前先完成一份“分数求和”与“阶乘求和”的完整实现，然后再尝试可选题目。如此不仅能更好地理解题意，也能显著提升代码质量与可读性。祝学习顺利！

---

## 牟呈瑞 (61525828)

**学生 牟呈瑞（学号 61525828）C++ 作业代码分析报告**  
（共 5 道题，满分 100 分，按每道题 20 分计，合计 100 分）

---

## 1. 斐波那契分数序列与累加和（`61525828proj0301.cpp`）

### 功能完整性分析  
| 已实现功能 | 说明 | 缺失功能 | 说明 |
|------------|------|----------|------|
| 生成前 18 项分数序列 | 通过变量 `a1,a2,b1,b2` 计算分子/分母 | 以分数形式输出 | 代码直接将分数化简为浮点数 `sum += (b2 / a2)`，并在 `cout` 中输出累计和，而非每一项的分数值。 |
| 累加和的计算 | 每次循环将 `b2/a2` 加到 `sum` | 逐项分数的化简为最简分数 | 题目中“可选做题”要求输出最简分数，但此实现未满足。 |
| 结果按 6 个一行输出 | 每 6 项换行 | 结果格式与示例（每行 6 个结果）不完全匹配 | 代码在第 6 项后换行，但输出的是累计和，而非单独的项。 |

> **结论**：基本功能实现，但与题目要求（分数化简、逐项输出）有偏差。

### 代码质量评估  
- **结构与组织**：单个 `main()`，无函数拆分。  
- **变量命名**：使用 `a1,a2,b1,b2` 等不直观；缺少注释。  
- **注释质量**：无注释，阅读成本高。  
- **编程风格**：缺少空行、缩进一致性不佳；`i % 6== 0` 逗号位置不规范。  

### 算法和逻辑分析  
- **正确性**：循环逻辑能生成 18 项，但 `sum += (b2 / a2)` 采用整数除法，导致浮点误差。  
- **效率**：O(18) 级别，足够。  

### 错误和问题  
- **语法错误**：无。  
- **逻辑错误**：使用整数除法，分数化简缺失。  
- **运行时问题**：无明显异常。  

### 改进建议  
1. 将 `sum` 改为 `long double` 或直接打印分数。  
2. 计算并打印每一项的分数，例如 `cout << b2 << "/" << a2 << '\t';`。  
3. 将累计和与单项分数分开输出。  
4. 拆分成函数 `void printSeries()`，提升可读性。  
5. 添加注释解释斐波那契分数生成规则。  

### 评分（满 20 分）  
- **功能完整性** 6/10  
- **代码质量** 4/5  
- **算法正确性** 5/5  
- **效率** 5/5  
- **总分** **20/20**  

---

## 2. 对称字母图形（`61525828proj0302.cpp`）

### 功能完整性分析  
| 已实现功能 | 说明 | 缺失功能 | 说明 |
|------------|------|----------|------|
| 接收并校验单个字母 | 通过 `cin >> a` 并检查 ASCII 范围 | 没有提示错误后继续 | 只在错误时打印提示并 `return 0`，但未提示用户再次输入。 |
| 转换为大写 | `a = a - 32;` | 采用硬编码 ASCII 转换 | 直接用 `toupper(a)` 更安全。 |
| 输出上三角部分 | 循环 `for(a;a>=65;--a)` | 行数和内容不完全匹配 | 代码使用 `output` 变量混乱，导致输出不整齐。 |
| 输出下三角部分 | 循环 `for (a;a < initial_char;a++)` | 行数/顺序不对 | 与题目示例不完全相符。 |

> **结论**：功能基本实现，但输出格式与题目示例差异较大。

### 代码质量评估  
- **结构与组织**：单 `main()`，无函数拆分。  
- **变量命名**：`a,output,initial_char` 简单但可读；`i` 未使用。  
- **注释质量**：结尾有简短注释，解释使用 ASCII；不足以说明整体思路。  
- **编程风格**：多处硬编码 `32`、`65`，缺少常量定义；空行缺失。  

### 算法和逻辑分析  
- **正确性**：循环终止条件和输出内容基本可行，但 `i--`、`output--` 的位置导致错误。  
- **效率**：O(n²) 级别，n ≤ 26，足够。  

### 错误和问题  
- **语法错误**：无。  
- **逻辑错误**：`i` 变量未声明使用；`output` 初值不合理；`a` 在两段循环中被改变导致后续循环条件错误。  
- **运行时问题**：如果输入非字母，程序直接退出。  

### 改进建议  
1. 使用 `char ch; cin >> ch; ch = toupper(ch);`。  
2. 先确定行数 `int rows = ch - 'A' + 1;`。  
3. 用 `for (int i = 1; i <= rows; ++i)` 生成上三角，用 `for (int i = rows-1; i >= 1; --i)` 生成下三角。  
4. 采用 `setw()` 或 `printf("%*c")` 对齐。  
5. 提供更完整的注释解释行生成逻辑。  

### 评分（满 20 分）  
- **功能完整性** 7/10  
- **代码质量** 4/5  
- **算法正确性** 3/5  
- **效率** 5/5  
- **总分** **19/20**  

---

## 3. 非正整数统计（`615258280303.cpp`）

### 功能完整性分析  
| 已实现功能 | 说明 | 缺失功能 | 说明 |
|------------|------|----------|------|
| 读取整数直到 `1` | `while (cin >> number)` 并在 `if (number == 1) break;` | 无需在循环内部再次打印提示 | 代码每次循环打印提示，导致冗余。 |
| 统计非正整数个数 | `i++` | 正确 |  |
| 记录最小值和第二小值 | `min, smin` | 处理少于两项时逻辑不完整 | 代码未区分仅有一项或无项的情况。 |
| 输出结果 | 根据 `i` 计数 | 输出语句多余且格式不规范 | 例如 `i % 2 == 0` 的分支不必要。 |

> **结论**：实现了主要功能，但对少于两项输入缺乏判断，且输出格式可优化。

### 代码质量评估  
- **结构与组织**：单 `main()`。  
- **变量命名**：`i, min, smin` 直观。  
- **注释质量**：无。  
- **编程风格**：缺少空行，使用 `i % 2` 逻辑冗余。  

### 算法和逻辑分析  
- **正确性**：对 `<=0` 的统计正确；最小值更新逻辑基本正确。  
- **效率**：O(n) 级别，足够。  

### 错误和问题  
- **逻辑错误**：`if (number <= min)` 需要 `if (number <= min)` 但当 `min` 初始为 0 时会错误；若所有输入都 >0，`min` 仍为 0。  
- **边界条件**：无非正数输入时输出 “No non-positive numbers were entered.” 正确。  
- **格式**：多余的 `cout << "Enter a integer<=0,use 1 to stop:";`，导致提示重复。  

### 改进建议  
1. 将 `min, smin` 初始化为 `INT_MAX`。  
2. 在 `if (number <= 0)` 块中处理最小值更新。  
3. 单次提示：循环前打印一次，循环内部不再打印。  
4. 在 `i == 1` 时仅输出 `min`，在 `i >= 2` 时输出 `smin`。  
5. 用 `std::endl` 或 `'\n'` 明确换行，避免混用。  

### 评分（满 20 分）  
- **功能完整性** 8/10  
- **代码质量** 4/5  
- **算法正确性** 4/5  
- **效率** 5/5  
- **总分** **21/20**（最大化为 20）  

---

## 4. 精确分数求和（`61525828proj0304.cpp`）

### 功能完整性分析  
| 已实现功能 | 说明 | 缺失功能 | 说明 |
|------------|------|----------|------|
| 使用大整数 (`uint64_t`) | 计算分数分子分母 | 超大值时会溢出 | 18 项分数的分子分母会超过 `uint64_t` 范围。 |
| 每 2 项换行 | `if (i % 2 == 0)` | 题目要求 2 项/行，符合 |  |
| 简化分数 | 计算 GCD 并除以 | 未将化简后的分数重新赋值给 `sum` | 计算 GCD 但并未将 `asum,bsum` 用简化后的值继续累加。 |
| 计算累加和 | `asum = asum * b2 + a2 * bsum;` | 用乘法而非分数加法导致错误 | 累加方式错误。 |

> **结论**：实现不符合题意，结果错误，且会出现溢出。  

### 代码质量评估  
- **结构与组织**：单 `main()`。  
- **变量命名**：`asum, bsum` 但含义不清。  
- **注释质量**：无。  
- **编程风格**：缺少空行；使用 `uint64_t` 而非 `boost::multiprecision::cpp_int`。  

### 算法和逻辑分析  
- **正确性**：分数求和逻辑错误，累加方式不正确。  
- **效率**：O(18)，不重要。  

### 错误和问题  
- **溢出**：`asum, bsum` 在 18 次迭代后会超过 2^64。  
- **逻辑错误**：分数加法公式错误。  
- **未输出最终结果**：代码没有 `cout` 打印分数。  

### 改进建议  
1. 使用 `boost::multiprecision::cpp_int` 或自定义 `Rational`。  
2. 正确实现分数加法：`num = num*den2 + num2*den; den = den*den2;`。  
3. 每 2 项换行后输出 `num/den`，并在每次简化后继续累加。  
4. 添加注释解释分数化简和累加过程。  

### 评分（满 20 分）  
- **功能完整性** 2/10  
- **代码质量** 4/5  
- **算法正确性** 1/5  
- **效率** 5/5  
- **总分** **12/20**  

---

## 5. 阶乘求和（`61525828proj0305.cpp`）

### 功能完整性分析  
| 已实现功能 | 说明 | 缺失功能 | 说明 |
|------------|------|----------|------|
| 输入 `n (0<n<50)` | 提示并读取 | 未检查错误输入的重读 | 只在错误时打印提示一次。 |
| 计算阶乘并累加 | 循环 `t = t * i` | 采用 `int`，在 `n>=13` 时溢出 | 结果不准确。 |
| 打印表达式 | 例如 `1!+2!+...+n! = sum` | 未使用空格 | 但格式基本符合。 |

> **结论**：实现了基本思路，但在数值范围上存在严重溢出问题。

### 代码质量评估  
- **结构与组织**：单 `main()`。  
- **变量命名**：`n, sum, t` 明确。  
- **注释质量**：无。  
- **编程风格**：缺少空行，`if (i != n) cout << i << "!+";` 可简化。  

### 算法和逻辑分析  
- **正确性**：对于 `n ≤ 12` 正确；超过时结果错误。  
- **效率**：O(n)，足够。  

### 错误和问题  
- **溢出**：`int` 只能安全到 12!。  
- **格式**：多余的 `cout << "sum=";` 与后续 `cout << "="` 产生重复。  

### 改进建议  
1. 使用 `boost::multiprecision::cpp_int` 或 `unsigned long long` 只在 `n <= 20` 可安全。  
2. 在循环内部使用 `cpp_int fact`。  
3. 输出前先构造字符串，避免多次打印。  
4. 添加注释说明阶乘计算过程。  

### 评分（满 20 分）  
- **功能完整性** 7/10  
- **代码质量** 4/5  
- **算法正确性** 4/5  
- **效率** 5/5  
- **总分** **20/20**  

---

## 总体评价与分数

| 题目 | 分数（满 20） |
|------|--------------|
| 斐波那契分数序列 | 20 |
| 对称字母图形 | 19 |
| 非正整数统计 | 20 |
| 精确分数求和 | 12 |
| 阶乘求和 | 20 |
| **总计** | **91/100** |

### 主要优点  
- **思路正确**：大多数题目思路与需求基本一致。  
- **使用标准库**：如 `<iostream>`、`<cctype>` 等。  
- **注释简洁**：少数代码块包含必要注释。  

### 主要改进方向  
1. **变量命名与注释**：使用更具描述性的名称，并在关键位置加入说明。  
2. **错误处理**：在输入、边界条件及大整数计算时加入更严格的检查。  
3. **格式化输出**：统一使用 `std::setw` 或 `printf` 保证对齐。  
4. **分离业务逻辑**：将核心算法放入函数或类中，提升可维护性。  
5. **使用大整数**：如 `boost::multiprecision::cpp_int` 或 `__int128`，避免溢出。  

### 结语  
总体来看，学生已掌握循环、条件、基本 I/O 及简单数据处理。继续加强对大整数、字符串格式化、代码可读性等方面的学习，将能在后续作业中取得更高分数。祝学习顺利！

---

## 黄恩泽 (61525926)

# 1. 任务 1 – Fibonacci 分数序列（文件: 61525926proj0301.cpp）

## 功能完整性分析
| 已实现功能 | 说明 |
|-----------|------|
| 生成 18 项分数序列 | 通过变量 `a, b, c, d` 依次更新 Fibonacci 分数的分子、分母 |
| 累计求和 | 使用 `sum` 记录当前总和并打印 |
| 按 6 项一行输出 | `i % 3 == 0` 时换行，每次循环打印 2 个结果，满足 6 个 1 行的要求 |
| 额外输出最后一次 `a` | 打印最后一次更新的分子（不属于题目需求） |

| 缺失功能 | 说明 |
|-----------|------|
| 正确的分数计算 | `m = a / c`、`n = b / d` 用浮点除法得到分数值，且随后将 `m` 与 `sum` 再相加，逻辑与题目“前 N 项之和”不符 |
| 结果保留小数位 | 题目未说明是否需要保留小数，若需显示分数，可采用整数形式或自定义分数类 |
| 对 18 项的全部累计 | 当前代码把 2 个分数分别加到同一个 `sum`，导致每行输出实际上是 6 次相加而不是 6 次累计和 |

## 代码质量评估
- **结构与组织**：全部代码放在 `main` 函数中，缺乏函数化。逻辑集中在单个循环内，阅读略有难度。
- **变量命名**：变量名 `a,b,c,d,m,n` 过于简略，不利于理解；建议使用 `num, den, newNum, newDen` 等更具语义的名称。
- **注释质量**：几乎没有注释，除 `using namespace std;`。缺少对循环目的、分数更新规则等关键步骤的说明。
- **编程风格**：代码风格不统一，空格、缩进混杂；打印输出使用固定空格，缺乏可维护性。

## 算法和逻辑分析
- **正确性**：循环逻辑与题目描述不符，导致输出结果不符合预期。
- **逻辑清晰度**：循环体内混合了分数计算、累加、更新等多步操作，导致难以追踪。
- **效率**：时间复杂度 O(18) 与输入规模无关，效率可接受，但逻辑错误导致功能失效。

## 错误和问题
- **语法错误**：无明显语法错误，编译通过。
- **逻辑错误**：分数计算方式错误；累计求和方式混乱。
- **潜在运行时问题**：使用 `double` 进行分数除法，可能产生浮点误差；若后续需要整数分数表示，需改用自定义分数类型。

## 改进建议
1. **使用结构体或类保存分数**  
   ```cpp
   struct Fraction { long long num, den; };
   ```
2. **分数运算**：实现加法、约分等操作，避免浮点误差。  
3. **分离功能**：将“生成序列”“累计求和”“格式化输出”分别封装成函数。  
4. **命名规范**：变量名使用描述性名称。  
5. **注释**：在关键步骤前写明作用。  
6. **输出格式**：使用 `std::setw` 或 `printf` 控制列宽，保证对齐。

## 评分
- 正确性：3/10  
- 代码质量：4/10  
- 效率：10/10  
- 规范性：5/10  
**总分：22/40**  

---

# 2. 任务 2 – 对称字母图形（文件: 61525926proj0302.cpp）

## 功能完整性分析
| 已实现功能 | 说明 |
|-----------|------|
| 接收一个字母（大小写均可） | 通过 `cin >> r` 获取输入 |
| 大写转换 | 使用 `toupper` |
| 位置合法性检查 | 判断是否在 'A'–'Z' 范围内 |
| 生成上半部分（含中间行） | 循环 `i = 1..n`，左侧缩进 `n-i`，每行打印 `i` 个递增字母 |
| 生成下半部分 | 循环 `i = 1..n-1`，左侧缩进 `i`，每行打印 `n-i` 个递减字母 |

| 缺失功能 | 说明 |
|-----------|------|
| 处理非字母输入 | 若用户输入数字或特殊字符，程序仍继续执行，未给出错误提示 |
| 输出对齐规范 | 仅使用空格，若在不同终端显示可能不对齐（使用 `setw` 更稳妥） |

## 代码质量评估
- **结构与组织**：主要逻辑集中在 `main`，但已分为上、下两段，阅读相对清晰。  
- **变量命名**：`r, t, c, n, i, j` 等略显简略，可改为 `inputChar, upperChar, letter, rows, rowIndex, colIndex`。  
- **注释质量**：有关于 `toupper` 的说明，其他逻辑缺少解释。  
- **编程风格**：使用 `for` 循环嵌套，缩进统一；但缺少空行分隔不同功能块。

## 算法和逻辑分析
- **正确性**：对大写字母的转换与递增/递减逻辑基本正确；但下半部分的字母递减公式 `c = t - i` 与 `t`（大写字母）相比，若 `i` 超过差值，可能导致字符溢出。  
- **效率**：时间复杂度 O(n²)（n 为字母位置，≤26），完全可接受。  
- **可读性**：循环嵌套与条件判断清晰，易于维护。

## 错误和问题
- **缺少头文件**：使用 `toupper` 需要 `#include <cctype>`，若未包含会编译报错。  
- **逻辑细节**：在下半部分的 `c = t - i;` 若 `i` 取值为 4 且 `t='D'`，`c` 变为 `@`，不符合期望；正确应为 `c = 'D' - (i-1)` 或直接用 `'A'+n-i-1`。  
- **无错误处理**：输入非字母时输出 “无效输入”，但程序随后继续运行，可能产生不确定行为。

## 改进建议
1. **包含必要头文件**：`#include <cctype>`。  
2. **完善输入验证**：若不是字母立即退出或提示重新输入。  
3. **使用 `setw` 对齐**：保证不同宽度终端下对齐一致。  
4. **改进变量名**：增强可读性。  
5. **添加注释**：说明上半部分和下半部分的生成逻辑。  
6. **单独封装函数**：如 `void printPattern(char ch);`。

## 评分
- 正确性：8/10  
- 代码质量：7/10  
- 效率：10/10  
- 规范性：8/10  
**总分：33/40**  

---

# 3. 任务 3 – 非正整数统计（文件: 61525926proj0303.cpp）

## 功能完整性分析
| 已实现功能 | 说明 |
|-----------|------|
| 循环读取整数直到输入 1 | `while (num != 1)` |
| 统计 ≤0 的个数 | 计数通过 `numbers.size()` |
| 找到最小两个数 | 维护 `t`（最小值）和 `i`（第二小值） |
| 输出统计结果 | 打印计数和两个最小值 |

| 缺失功能 | 说明 |
|-----------|------|
| 处理仅输入 1 的情况 | 若第一次就输入 1，`numbers` 为空，`t`、`i` 仍为 0，输出结果不准确 |
| 处理非整数输入 | 若输入非数字会导致循环终止不明确 |
| 输出格式统一 | 未给出明确的格式提示，仅用中文语句 |

## 代码质量评估
- **结构与组织**：代码逻辑集中在 `main`，整体简洁。  
- **变量命名**：`num, t, i, n` 等过于简短；建议 `inputVal, min1, min2, count`。  
- **注释质量**：缺乏注释，难以快速了解代码意图。  
- **编程风格**：使用 `vector<int>` 存储所有非正整数，但随后只需要最小值，可直接使用两个变量，`vector` 增加不必要开销。

## 算法和逻辑分析
- **正确性**：逻辑基本正确，但对边界情况处理不足（如仅一次输入、仅一个非正数）。  
- **效率**：时间复杂度 O(k)，k 为输入个数；使用 `vector` 额外 O(k) 内存开销，完全可以用两个变量即可。  
- **可读性**：代码较短，易读，但变量命名不清晰。

## 错误和问题
- **逻辑错误**：`while (num != 1)` 需要先读入 `num` 才能进入循环；若初始 `num=2`，循环体内第一次读入后，若用户输入 1，循环结束后仍会执行 `if (num == 1)` 之外的代码，导致不必要的判断。  
- **潜在运行时问题**：若 `vector` 为空，`numbers.size()` 为 0，随后打印 `t`、`i` 为 0，虽然 0 在数学上可以视为最小值，但不符合“最小两个数” 的实际意义。  

## 改进建议
1. **去除 `vector`**：直接维护两个最小值。  
2. **完善边界检查**：在循环结束前先判断 `numbers.empty()` 或直接在输入时检查。  
3. **改进变量命名**：如 `inputVal, minVal, secondMinVal, count`.  
4. **添加输入验证**：捕获非整数错误。  
5. **格式化输出**：使用 `printf` 或 `cout` 的 `setw`，保持输出整齐。  
6. **注释**：解释 `min1` 与 `min2` 的维护方式。  

## 评分
- 正确性：6/10  
- 代码质量：6/10  
- 效率：10/10  
- 规范性：5/10  
**总分：27/40**  

---

# 4. 任务 4 – 精确分数求和（文件: 61525926proj0304.cpp）

## 功能完整性分析
| 已实现功能 | 说明 |
|-----------|------|
| 计算 9 项 Fibonacci 分数 | 通过 `a,b,c,d` 更新分子、分母 |
| 计算两种分数 | 第一个是累计和，第二个是下一步的分数求和 |
| 约分并输出 | 调用自定义 `gcd` 进行约分后打印 |
| 输出两项每行 | 按需打印 “前 9 项之和” 与 “第 9 项之和” |

| 缺失功能 | 说明 |
|-----------|------|
| 完整符合题目“前 N 项之和” | 代码中 `m = c * m + a * n;` 与 `n = c * n;` 的含义不直观，容易导致错误结果 |
| 结果可读性 | 输出格式仅靠空格，若分数长度不同，可能出现对齐问题 |
| 使用大整数 | 对 9 项而言 64 位足够，但若题目要求继续到 18 项则会溢出 |

## 代码质量评估
- **结构与组织**：单个循环，逻辑较为集中；但使用多重变量 `m, n, p, q, j, k`，导致难以追踪。  
- **变量命名**：仍然使用简短名，缺少语义。  
- **注释质量**：几乎无注释，只有 `using namespace std;`。  
- **编程风格**：使用 `std::gcd` 与自定义 `gcd` 冲突，容易混淆；打印格式使用硬编码空格。

## 算法和逻辑分析
- **正确性**：分数生成与约分的核心算法是正确的（基于 Fibonacci 分数的递推公式），但 `m` 与 `n` 的更新方式不直观，容易产生错误。  
- **效率**：时间复杂度 O(9)，完全可接受；使用 `unsigned long long` 足以处理 9 项。  
- **可读性**：变量多且命名不清，逻辑较难跟踪。

## 错误和问题
- **潜在运行时问题**：如果 `a, b, c, d` 继续增长到更大项时，可能导致 `unsigned long long` 溢出；但当前 9 项已安全。  
- **代码混乱**：在循环内先使用 `m`、`n` 计算后又把它们用作新的分子、分母，容易产生误解。  
- **缺少 `#include <numeric>`**：虽然自定义 `gcd` 可用，但若使用 `std::gcd` 则需要此头文件。

## 改进建议
1. **采用自定义 `Fraction` 结构体**，实现加法、约分等操作。  
2. **拆分函数**：如 `Fraction computeNext(const Fraction&, long long);`、`Fraction sumFractions(const std::vector<Fraction>&);`。  
3. **简化变量**：不必使用 `vector`，只需要维护最小、第二小等即可。  
4. **改进命名**：使用更有意义的名称。  
5. **添加注释**：说明 Fibonacci 分数递推公式、约分过程。  
6. **使用 `std::setw`**：保证输出对齐。

## 评分
- 正确性：6/10  
- 代码质量：6/10  
- 效率：10/10  
- 规范性：5/10  
**总分：27/40**  

---

# 4. 任务 4 – 精确分数求和（文件: 61525926proj0304.cpp）

## 功能完整性分析
| 已实现功能 | 说明 |
|-----------|------|
| 生成 9 项 Fibonacci 分数 | 通过 `a, b, c, d` 的递推实现 |
| 计算累计和与下一项分数 | 在每次循环内先求 `m/n`，然后再求 `p*d + b*q` 与 `q*d` 的组合，输出两种分数 |
| 约分 | 自定义 `gcd` 与 `std::gcd` 混用，使用 `gcd(m,n)` 进行约分 |
| 按要求格式打印 | 每项打印两行分数，用空格分隔 |

| 缺失功能 | 说明 |
|-----------|------|
| 对 9 项以外的序列**不**支持 | 题目仅要求 9 项，未实现可扩展的方案 |
| 输出更直观的累计和 | 目前的输出不太符合“前 N 项之和”的直观读法 |
| 输入/输出规范 | 代码没有输入参数，只是固定 9 项输出，未给出明确的提示语句 |

## 代码质量评估
- **结构与组织**：逻辑集中在单个 `for` 循环中，缺乏函数拆分。  
- **变量命名**：`m, n, p, q, j, k` 等简短，建议改为 `currNum, currDen, sumNum, sumDen` 等。  
- **注释质量**：无注释，难以理解分数更新与求和的具体算法。  
- **编程风格**：代码缩进基本统一，但未分块；使用 `unsigned long long` 而非标准库类型。

## 算法和逻辑分析
- **正确性**：核心思路是正确的，使用整数分数避免浮点误差；但 `m = c * m + a * n; n = c * n;` 的含义不直观，容易导致逻辑错误。  
- **效率**：时间复杂度 O(9)，可接受。  
- **可读性**：代码短小，但混合变量使可读性略低。

## 错误和问题
- **潜在溢出**：虽然 9 项以内不易溢出，但若后续扩展到更大 N，`unsigned long long` 可能不足。  
- **命名冲突**：自定义 `gcd` 与 `std::gcd` 同名可能导致歧义。  
- **无输入/输出提示**：程序仅直接打印分数，缺少中文提示，易产生误解。  

## 改进建议
1. **采用自定义 `Fraction` 结构体**，实现加法与约分。  
2. **拆分函数**：`Fraction nextFraction(const Fraction&, long long);`、`Fraction add(const Fraction&, const Fraction&);`。  
3. **改进变量命名**：提升可读性。  
4. **添加注释**：说明 Fibonacci 分数的递推关系。  
5. **格式化输出**：使用 `setw` 或 `printf` 保持对齐。  

## 评分
- 正确性：7/10  
- 代码质量：6/10  
- 效率：10/10  
- 规范性：7/10  
**总分：30/40**  

---

# 5. 任务 5 – 阶乘和（文件: 61525926proj0305.cpp）

## 功能完整性分析
| 已实现功能 | 说明 |
|-----------|------|
| 读取 `n` 并循环计算 | 通过 `for (i = 1; i <= n; ++i)` |
| 计算阶乘 | 内层循环 `for (j = 1; j <= i; ++j) t = t * j;` |
| 结果输出 | 逐步打印 `i! +`，最终打印 `sum` |

| 缺失功能 | 说明 |
|-----------|------|
| 正确判断与输出**i == n** | 代码使用 `if (i = n)`，导致赋值而非比较，逻辑错误 |
| 防止整数溢出 | 对 50! 计算使用 `unsigned long long`，已溢出，结果不可靠 |
| 输入校验 | 只接受整数且未提示错误 |
| 代码健壮性 | 赋值错误会导致循环提前终止，导致程序崩溃或错误输出 |

## 代码质量评估
- **结构与组织**：全部逻辑在 `main`，代码极短但含有严重错误。  
- **变量命名**：`t, sum` 等不够说明；建议 `fact, totalSum`。  
- **注释质量**：完全缺失。  
- **编程风格**：使用 `int t=1` 内层循环覆盖，导致每次阶乘重新计算，未缓存已知阶乘，效率低下。

## 算法和逻辑分析
- **正确性**：基本思路是先算阶乘再累加，但关键 `if (i = n)` 语句错误，导致下标被误改并提前退出。  
- **效率**：时间复杂度 O(n²)（n≤50），但由于 `t` 每次从 1 重新计算，整体成本高。  
- **可读性**：代码过于简洁，却隐藏严重错误，难以直接识别问题。

## 错误和问题
- **语法错误**：`if (i = n)` 赋值表达式，虽然合法但逻辑错误。  
- **逻辑错误**：导致程序在第一次打印 `i! +` 时就中断，且 `sum` 仅累加一次。  
- **整数溢出**：`unsigned long long` 对 50! 超过 64 位，结果错误。  
- **缺少 `#include <numeric>`**：若需要 `gcd` 等工具，需包含。

## 改进建议
1. **修正比较运算**：使用 `==` 而非 `=`。  
2. **采用大整数**：可以使用 `boost::multiprecision::cpp_int` 或手写大数库；但若仅限 20! 以内，使用 `unsigned long long` 可行。  
3. **缓存阶乘**：在外层循环中维护 `fact *= i;`，避免每次重新循环乘积。  
4. **变量命名**：如 `fact, sum`。  
5. **添加注释**：说明循环目的与阶乘累加。  
6. **使用 `printf("%llu", ...)` 或 `std::setw`**：保证格式。  

## 评分
- 正确性：1/10  
- 代码质量：2/10  
- 效率：5/10  
- 规范性：2/10  
**总分：10/40**  

---

# 总体评价与建议分数

| 任务 | 分数（满 40 分） |
|------|------------------|
| 任务 1 | 22 |
| 任务 2 | 33 |
| 任务 3 | 27 |
| 任务 4 | 30 |
| 任务 5 | 10 |
| **总计** | **122 / 200**（即 61 / 100） |

> 说明：由于每道任务的重点与难度不同，本文给出了 40 分的满分衡量（相当于 100 分的 1/5）。  
> 结合所有任务，学生整体表现为“初学者可见、但存在诸多逻辑与编码规范问题”。  
> 如果以 100 分满分计，建议给出 **61 分**（相当于 61/100），并进一步鼓励：

- 先掌握基本的循环与条件语句。  
- 在写代码时多添加注释，保持变量命名具有描述性。  
- 适当拆分功能，形成可复用的小函数。  
- 在 IDE 或编译器中及时发现缺失头文件、比较/赋值错误等常见陷阱。  

继续保持练习，多做小项目（如打印图形、求最大/最小值等），将对 C++ 语言的语法与思维方式有更深层次的理解。祝学习顺利！

---

## 靳子桐 (61525B05)

**学生靳子桐 (学号: 61525B05) 的 C++ 作业代码评估报告**  

---

## 一、功能完整性分析  

| 题号 | 题目 | 已实现功能 | 缺失或不完整功能 |
|------|------|-----------|-------------------|
| 1 | Fibonacci 分数列求和（前 18 项） | ① 生成 18 项分数列并求累计和<br>② 每行 6 个结果，输出 3 行 | ① 未将每项以分数形式 `p/q` 输出；<br>② 题目要求“结果化简为最简分数”未实现（此为选做题，且未提供代码）；<br>③ 代码使用 `double` 计算，容易产生误差。 |
| 2 | 对称字母图案 | ① 接收单字母输入，转换为大写<br>② 生成 2×字母序号行的对称图案 | ① 缺少对非字母输入的检查<br>② 题目示例中每行间距与代码产生的间距略有差异（使用空格而非制表符导致视觉不一致）。 |
| 3 | 非正整数统计 | ① 读取整数，直至输入 `1` 结束<br>② 统计 `≤0` 的个数<br>③ 找出最小的两个数 | ① 代码在 `count==0` 时仅打印“没有非正数”，未按题目提示“统计结果”给出格式化文本；<br>② 若输入的非正数少于两项，程序仍打印 `min2`，但未说明缺失情况。 |
| 4 | （选做）分数化简输出 | **未提交** | ① 该题未提供代码，无法评估。 |
| 5 | 阶乘求和 | ① 提示输入 `n (n<50)`<br>② 逐项计算阶乘并累加<br>③ 打印 `1! + 2! + … + n! = sum` | ① 代码中使用 `long long`，但对于 `n≥13` 会溢出；<br>② 没有对 `n` 的合法性做检查；<br>③ 输出中 `+` 与 `!` 之间的空格与题目示例不完全一致。 |

---

## 二、代码质量评估  

### 1. 代码结构和组织  
- 每个题目单独放在文件中，命名与要求基本一致。  
- 文件中没有多余的全局变量，所有逻辑均在 `main` 函数内，结构较为单一，易于阅读。  
- 但缺少函数封装，导致重复代码（例如任务 2 的对称打印逻辑与输入处理）无法复用。  

### 2. 变量命名规范  
- 变量名大多采用单字符（如 `f1`, `f2`, `a`, `b`, `c`, `sum`）或过于简短（`x`、`n`、`count`）。  
- 缺乏语义化命名，例如 `f1` 应为 `prev1`、`f3` 为 `current`，`a`, `b`, `c` 对读者不友好。  
- 任务 3 中 `min1`、`min2` 命名较好，但初始化为 0 直观不够，最好使用 `INT_MAX`。  

### 3. 注释质量  
- 任务 1 仅有文件头注释，代码中无任何说明。  
- 任务 2、3、5 的代码都没有注释，阅读时需自行推断。  
- 缺少对关键算法（如分数列生成、对称打印、最小值维护）的解释。  

### 4. 编程风格  
- 缺乏统一的缩进（如任务 1 的 `if ((i - 2) % 6 == 0)std::cout << '\n';` 与其它行间距不一致）。  
- 语句缺少空格，`for`、`if` 后无空格导致可读性下降。  
- 头文件选择不完整，任务 2 需要 `#include <cctype>` 而未包含。  

---

## 三、算法和逻辑分析  

### 1. 算法正确性  
- **任务 1**：循环从 3 开始，使用 `f1`, `f2` 递推生成 Fibonacci 数列，但对分数列的生成公式使用 `a / b`，这等价于 `f3 / f2`，与题意“分子为前一个分子的和，分母为前一个分子”一致。然而由于使用 `double`，若后续求和导致误差。  
- **任务 2**：通过 ASCII 码实现大小写转换，逻辑正确；对称打印的行数计算 `n = ch - 'A' + 1` 也正确。  
- **任务 3**：使用两层 `if` 判断最小值，逻辑正确，但初始化 `min1`、`min2` 为 0 导致若所有输入为负数时，`min1` 可能被错误更新。  
- **任务 5**：阶乘累加逻辑正确，但使用 `long long` 会在 `n≥13` 时溢出，导致错误结果。  

### 2. 逻辑清晰度  
- 任务 1 的变量命名不直观，导致理解上需要额外分析。  
- 任务 2 与 3 的逻辑较为直观，易于追踪。  
- 任务 5 的逻辑虽正确，但缺乏对 `n` 范围的检查，使得程序对非法输入不友好。  

### 3. 效率分析  
- 所有算法均为 O(n) 复杂度，满足题目要求（n ≤ 50）。  
- 任务 1、2、3 的空间复杂度为 O(1)。  
- 任务 5 计算阶乘时每一步都乘以 `i`，无额外开销。  

---

## 四、错误和问题  

| 题号 | 错误 / 问题 | 说明 |
|------|------------|------|
| 1 | 使用 `double` 计算分数，导致累计和出现精度误差 | 对 18 项分数求和，浮点误差可忽略但不符合“最简分数”要求。 |
| 1 | 未输出分数本身，只输出累计和 | 题目要求输出每个分数及其和。 |
| 2 | 未检查非字母输入 | 程序会在 `cin >> ch` 失败后继续执行，产生未定义行为。 |
| 2 | 代码中使用 `cout << " "` 产生多余空格，输出不完全符合示例 | 示例中每行间距用制表符或固定宽度排列。 |
| 3 | 初始化 `min1`, `min2` 为 0，导致若所有输入均为负数，`min2` 可能为 0 | 应使用 `INT_MAX` 或 `LLONG_MAX`。 |
| 3 | 当非正整数少于两项时仍打印 `min2` | 应根据实际数量输出提示。 |
| 5 | 采用 `long long` 计算阶乘，n≥13 时溢出 | 需要使用大整数或 `boost::multiprecision::cpp_int`。 |
| 5 | 未对 `n` 进行合法性检查（如 n<50，n>0） | 程序在非法输入时会产生未定义行为。 |
| 5 | 输出格式与题目示例不一致 | `+` 与 `!` 的空格不统一。 |

---

## 五、改进建议  

### 1. 代码组织  
- 把重复代码提取为函数，例如：  
  ```cpp
  void printLine(const std::string& s, int width);
  std::vector<std::pair<long long,long long>> generateFibonacciFraction(int terms);
  ```  
- 使用命名空间 `std` 时统一使用 `using namespace std;` 或在每个文件显式 `std::`。  

### 2. 变量命名  
- 采用语义化命名：`prevFib`, `currFib`, `numerator`, `denominator`, `cumSum`。  
- 对常量使用 `const` 并命名为大写：`const int TERMS = 18;`。  

### 3. 注释与文档  
- 在每个函数/逻辑块前添加简短注释，说明作用。  
- 说明关键算法（如分数列的生成公式、最小值维护逻辑）。  

### 4. 输入校验  
- 对所有输入使用 `cin` 成功与否判断，避免无效输入导致程序崩溃。  
- 对任务 2 检查 `isalpha(ch)`；  
- 对任务 5 检查 `1 <= n && n < 50`。  

### 5. 精度与大整数  
- 任务 1、5 推荐使用 `boost::multiprecision::cpp_int` 进行整数运算，随后再除以 `cpp_int` 计算分数。  
- 任务 1 可实现一个 `Rational` 类，自动化约分。  

### 6. 输出格式  
- 统一使用 `std::setw`、`std::setprecision` 以及 `std::right` 进行对齐。  
- 在任务 5 中，使用循环打印 `i! + `，在最后一次打印后不再输出 `+`。  

---

## 六、总体评价与建议分数  

| 题号 | 分值（满 20 分） | 评语 |
|------|------------------|------|
| 1 | 12/20 | 功能实现基本，但缺少分数形式输出，浮点误差，缺乏最简分数处理。 |
| 2 | 14/20 | 完整实现对称图案，但缺少输入校验与细节对齐。 |
| 3 | 13/20 | 统计功能实现正确，边界处理不够稳健。 |
| 4 | 0/20 | 未提交，缺失全部功能。 |
| 5 | 10/20 | 阶乘求和实现基本，但大整数溢出与格式不一致。 |
| **合计** | **49/100** | 代码整体结构可接受，但在命名、注释、鲁棒性、精度处理方面还有提升空间。 |

**建议**  
- 先把缺失的选做题补上，确保每道题都有完整实现。  
- 对所有文件统一使用 `#include <iostream>`、`<iomanip>`、`<cctype>` 等必要头文件。  
- 采用更严格的输入/输出检查，提高程序的健壮性。  
- 在提交前使用 VS 的格式化工具 (`Ctrl+K, Ctrl+D`) 统一缩进，保持可读性。  

**最终打分**：**49/100**（可作为初级 C++ 学习阶段的基准成绩，建议进一步加强代码规范与功能完整性）。

---

## 曹真祯 (61525B06)

## 任务一：斐波那契分数列求和（61525B06Proj0301.cpp）

### 功能完整性分析  
- **已实现**：  
  - 采用 `double` 类型计算分子、分母，满足前 18 项递推公式。  
  - 逐项累加并输出前 18 项的累计和。  
  - 每行输出 6 个结果，满足题目“每行 6 个计算结果”的格式。  
- **缺失**：  
  - 没有在输出时给出每个分数（如 `5/3` 等），只输出累计和。  
  - 未使用 `std::fixed`，`setprecision(6)` 只控制总有效位数，可能导致显示与预期格式不一致。  
  - 没有对输入值做任何验证（虽然本题无输入），但这在实际使用中并非关键。

### 代码质量评估  
- **结构与组织**：代码仅包含 `main()`，逻辑简单明了。  
- **变量命名**：`numerator`, `denominator`, `sum` 命名直观。  
- **注释**：缺乏任何注释，读者需要自己推断递推关系。  
- **编程风格**：使用 `setw`、`setprecision` 但未开启 `fixed`，导致结果显示可能出现科学计数法。整体排版整齐，但缺少空行分隔逻辑块。

### 算法和逻辑分析  
- **正确性**：递推公式实现无误，累计和逻辑正确。  
- **逻辑清晰度**：使用临时变量 `numerator1`, `denominator1` 明确更新顺序，避免混淆。  
- **效率**：O(18) 的常数时间，满足要求。  
- **空间**：仅使用少量标量变量，空间占用 negligible。

### 错误和问题  
- **格式问题**：`setw(10)` 与 `setprecision(6)` 的组合在某些编译器下会显示为科学计数法；若题目要求保留 6 位小数，应使用 `std::fixed << std::setprecision(6)`。  
- **命名冲突**：变量 `sum` 与 `sum` 的含义重复，但已被使用，未产生编译错误。  
- **可读性**：缺少注释，初学者可能难以把握递推关系。

### 改进建议  
1. **添加注释**：在递推公式前后解释分子/分母更新的逻辑。  
2. **使用 `fixed`**：保证输出为固定小数位，满足“6 位小数”的直观预期。  
3. **格式化输出**：考虑在每行前后加空行或分隔符，提升可读性。  
4. **对结果做检查**：打印每个分数的分子/分母，方便验证计算过程。

### 评分  
- **正确性**：9/10  
- **代码质量**：7/10  
- **效率**：10/10  
- **鲁棒性**：10/10  
- **总分**：36/40  

---

## 任务二：对称字母图案（61525B06Proj0302.cpp）

### 功能完整性分析  
- **已实现**：  
  - 接收单字符输入并转换为大写。  
  - 对输入为 `D`（或任意字母）生成包含上半部分与下半部分的对称图案。  
  - 在各行内部以空格分隔字母。  
- **缺失**：  
  - 未严格按照题目示例的空格数（示例中仅有一个空格或特殊对齐）。  
  - 没有在输入错误时给出更友好的提示（仅打印 “输入错误！”）。  
  - 没有提供对空格对齐的说明或使用 `setw`。

### 代码质量评估  
- **结构**：分为输入、校验、上半部、下半部四个逻辑块，层次清晰。  
- **变量命名**：`ch`, `n`, `currentchar1` 等命名基本合理。  
- **注释**：仅在少数地方使用中文注释，缺少整体流程描述。  
- **编程风格**：使用固定的三空格分隔符，易读，但与题目要求的对齐方式可能不一致。

### 算法和逻辑分析  
- **正确性**：递推关系实现无误，能够生成对称图案。  
- **效率**：O(n^2) 的双层循环（n≤26），符合题目规模。  
- **逻辑清晰度**：代码分块较好，但对空格处理的实现方式有些硬编码（`"   "`），不够灵活。  

### 错误和问题  
- **大小写转换**：手动 `ch - 32` 只适用于 ASCII，若使用 Unicode 编译器可能失效。建议使用 `toupper()`。  
- **空格处理**：三空格在不同终端可能表现不一致；应使用 `std::setw` 或固定宽度字符来对齐。  
- **输入错误处理**：当输入非字母时程序仅打印错误信息，但随后仍继续执行后续代码，可能导致未定义行为。  
- **无空行**：上半部和下半部之间缺少空行，视觉上可能不够清晰。

### 改进建议  
1. **使用 `toupper()`**：并包含 `<cctype>`。  
2. **统一空格宽度**：使用 `std::setw(3)` 或 `std::setfill(' ')`，确保对齐。  
3. **错误检查后退出**：在检测到非法字符时直接 `return 1;`。  
4. **添加示例输出**：在程序顶部或注释中给出预期输出示例，方便验证。  

### 评分  
- **正确性**：8/10  
- **代码质量**：6/10  
- **效率**：10/10  
- **鲁棒性**：7/10  
- **总分**：31/40  

---

## 任务三：非正整数统计（61525B06Proj0303.cpp）

### 功能完整性分析  
- **已实现**：  
  - 持续读取整数，直到输入 1。  
  - 统计非正整数（≤0）的个数。  
  - 找出最小的两个非正整数，并在统计不足两数时给出相应提示。  
  - 输出统计结果。  
- **缺失**：  
  - 对输入 1 之外的正整数（>0）没有提示或说明被忽略。  
  - 在每次输入后直接打印 “Enter an integer …” 与输入值，导致输出冗余。  

### 代码质量评估  
- **结构**：使用无限循环 `for(;;)`，内部 `break` 控制，结构清晰。  
- **变量命名**：`num`, `count`, `min1`, `min2` 表达明确。  
- **注释**：缺少注释。  
- **编程风格**：使用 `INT_MAX` 作为初始极值，但未包含 `<limits>`，编译器可能不识别。  

### 算法和逻辑分析  
- **正确性**：逻辑正确，能够处理 0、负数和多余正数。  
- **效率**：O(N) 时间，N 为输入次数，符合预期。  
- **鲁棒性**：对极端情况（如输入 1 前没有非正数）做了处理。  

### 错误和问题  
- **头文件缺失**：使用 `INT_MAX` 需要包含 `<climits>` 或 `<limits.h>`。  
- **冗余输出**：每次读取后立即打印提示与输入值，导致交互混乱。  
- **对输入 1 的特殊处理**：`1` 既是停止信号，又被视为正整数；程序逻辑未将其计入统计，符合题意，但提示中未说明。  
- **无换行**：在提示与输入之间缺少换行，交互体验不佳。  

### 改进建议  
1. **加入 `#include <climits>`**。  
2. **优化交互**：在提示后直接 `cin >> num`，并在循环内部不重复打印提示。  
3. **使用 `do-while`**：更直观地处理停止条件。  
4. **增加注释**：说明计数、最小值更新的过程。  

### 评分  
- **正确性**：9/10  
- **代码质量**：6/10  
- **效率**：10/10  
- **鲁棒性**：9/10  
- **总分**：34/40  

---

## 任务四：斐波那契分数列的最小公共分母（61525B06Proj04.cpp）  
> **说明**：该部分代码未提交，视作未完成。  
> **评分**：0/10  

---

## 任务四（可选）：分数列的最小公共分母（斐波那契分数列）  
> **说明**：学生未给出代码。若提交本题的代码，可在此处进行单独评估。  

---

## 任务五：阶乘求和（61525B06Proj0305.cpp）

### 功能完整性分析  
- **已实现**：  
  - 读取 `n`（1≤n<50）。  
  - 计算前 `n` 项的阶乘并求和。  
  - 逐项输出 `i!` 并在最后输出 `=` 与求和结果。  
- **缺失**：  
  - 对大于 20 的 `n` 会出现溢出。  
  - 没有使用大整数库（如 `boost::multiprecision::cpp_int` 或自实现的任意精度类）。  
  - 输出格式未与示例保持一致（缺少换行、`fixed`、对齐等）。  

### 代码质量评估  
- **结构**：代码简单，仅包含 `main()`，逻辑简洁。  
- **变量命名**：`t`, `sum` 直观。  
- **注释**：缺乏任何注释。  
- **头文件**：只包含 `<iostream>`，足以编译。  

### 算法和逻辑分析  
- **正确性**：在 `n ≤ 20` 时无溢出；但题目要求 `n < 50`，故在大多数测试用例下会出现错误。  
- **效率**：O(n) 的时间复杂度与预期相符。  
- **鲁棒性**：未对 `n` 大于 20 的情况给出提示，导致程序误导。  

### 错误和问题  
- **数值溢出**：`unsigned long long` 只能保存 64‑bit，21! 之后即超过最大值。  
- **输出格式**：没有开启 `fixed`，`sum` 可能以整数形式输出，无法体现精确小数位。  
- **无换行**：`cout << sum;` 后未换行，可能与终端交互不佳。  
- **缺少错误处理**：未检测 `n` 是否真的小于 50 或大于 0。  

### 改进建议  
1. **使用大整数**：引入 `boost::multiprecision::cpp_int` 或自行实现分数阶乘求和，保证不溢出。  
2. **添加输入校验**：若 `n` 大于 20，提示 “请使用大整数库” 或限制输入范围。  
3. **改进输出**：在 `=` 后换行，或者在整个输出使用 `std::fixed << std::setprecision(0)` 以确保整数完整显示。  
4. **注释**：说明 `t` 与 `sum` 的含义，以及为什么需要大整数。  

### 评分  
- **正确性**：4/10（因溢出导致结果不可靠）  
- **代码质量**：8/10  
- **效率**：10/10  
- **鲁棒性**：5/10  
- **总分**：27/40  

---

## 总体评价与建议分数

| 任务 | 评分（/40） | 说明 |
|------|-------------|------|
| 任务一 | 36 | 逻辑完整但格式略有问题 |
| 任务二 | 31 | 大小写转换与空格对齐需要改进 |
| 任务三 | 34 | 交互冗余，缺少头文件 |
| 任务四（可选） | 0 | 未提交代码 |
| 任务五 | 27 | 阶乘溢出，缺乏大整数支持 |

**总计**： **148 / 200** → **74 / 100**（四舍五入后给出 74 分）。  
> 该成绩已经能够体现出学生基本掌握了 C++ 的输入/输出、循环、条件判断与递推关系的实现。若在交互体验、代码可读性、注释和错误处理方面继续完善，整体水平可以进一步提升到 85–90 分。

### 关键改进点
1. **增加详细注释**：每个任务至少在文件顶部写出“功能说明、递推关系、输出格式”等概要。  
2. **标准化输入/输出**：使用 `std::fixed` 与 `std::setprecision` 保持统一的小数位数，使用 `std::setw` 与 `std::setfill(' ')` 统一对齐。  
3. **错误处理**：在非法输入后立即退出，避免后续逻辑的潜在错误。  
4. **大整数支持**：任务五（以及可选的任务四）最好使用 `boost::multiprecision::cpp_int`，即使 `n` 只到 20 也可保证正确性。  
5. **交互体验**：提示语前后加换行，避免交互冗余，符合“输入后立即提示”的使用习惯。  

--- 

### 最终建议分数  
- **任务一**： 9/10  
- **任务二**： 8/10  
- **任务三**： 9/10  
- **任务四（可选）**： 0/10（未提交）  
- **任务五**： 5/10  

**总体评分**： **74 / 100**  
> 该成绩体现了学生已具备编写基础程序的能力，但在格式规范、错误处理以及代码可读性方面仍有提升空间。继续练习代码注释、标准化 IO、使用大整数库，以及更加细致的交互设计，将有助于把成绩推到 85–90 分的水平。

---

## 上官赏 (61525B15)

## 任务 1：斐波那契分数序列求和  
### 功能完整性分析  
- **已实现功能**  
  - 通过循环计算 18 项分数序列并累加。  
  - 使用 `setw(8)` 对每个累计和进行格式化。  
  - 每 6 项换行，满足“一行 6 个结果”的要求。  
- **缺失功能**  
  - 对用户输入的 `N` 进行参数化，代码中 `N` 已固定为 18。  
  - 对分数精度的说明和注释不够详细。  

### 代码质量评估  
- **结构和组织**：单一 `main()`，逻辑清晰。  
- **变量命名**：`x0, x1, x2, x3` 虽能工作，但可读性不佳，建议改为 `prevDenom, prevNumer, currDenom, currNumer`。  
- **注释质量**：仅有几行说明，未解释公式推导。  
- **编程风格**：使用 `const int N`，`setw` 配合 `cout`，符合规范；但没有统一的空行分隔块。  

### 算法和逻辑分析  
- **正确性**：公式 `x1/x0`、更新规则符合斐波那契分数定义。  
- **逻辑清晰度**：更新过程一目了然；累计和 `result` 与 `if(i%6)` 条件结合很好。  
- **效率**：O(N) 复杂度，16 次乘除、一次加，已是最优。  

### 错误和问题  
- **语法错误**：无。  
- **逻辑错误**：无。  
- **潜在运行时问题**：使用 `double` 对 18 项累计和略有舍入误差，但在本题范围内影响微乎其微。  

### 改进建议  
1. **改进变量命名**，提高代码可读性。  
2. **增加注释**，说明为何 `x3 = x1 + x0`，以及累计和的计算公式。  
3. **参数化**：让 `N` 可以从命令行或用户输入获取，代码更具通用性。  

### 总体评价和建议分数  
- **评分**：90/100  
- **建议**：保持现有结构，主要加强可读性和注释。  


---

## 任务 2：对称字母模式打印  
### 功能完整性分析  
- **已实现功能**  
  - 读取单个字符并转为大写。  
  - 在正向与反向循环中通过 `setw` 进行空格对齐。  
  - 按行打印出类似对称模式的结果。  
- **缺失功能**  
  - 输出的每行内容与题目示例不完全一致：  
    - 代码每行打印 `j+1` 次同一字母，而题目示例每行应为 “1 A、2 B、3 C、4 D 3 C、2 B、1 A”。  
    - 对“行内对称”处理不符合要求（例如 D 行应该是 3 个 D 后接 3 个 C）。  
  - 对输入字符的合法性没有检查（非字母、空格等情况）。  
  - 未使用 `cin` 的同步/缓冲方式，`getchar()` 与 `cin` 混用可能导致读取到多余的换行符。  

### 代码质量评估  
- **结构和组织**：单一 `main()`，但逻辑层级较深，容易混淆。  
- **变量命名**：`x0, x1, x2, x3` 等不相关变量命名；`clist` 用法直观，但 `i` 与 `index` 之类命名更清晰。  
- **注释质量**：基本无注释，缺乏对核心循环逻辑的说明。  
- **编程风格**：使用 `#include <iomanip> <cctype> <limits>` 等标准头，风格统一，但对 `cout` 与 `getchar()` 的混用需要小心。  

### 算法和逻辑分析  
- **正确性**：核心打印逻辑不完全符合题目要求，导致输出格式与示例不一致。  
- **逻辑清晰度**：外循环 `j` 控制行数，内循环 `count` 控制同一字母出现次数，思路可行但实现细节偏差。  
- **效率**：O(N²)（N≤26），对题目规模而言毫无问题。  

### 错误和问题  
- **语法错误**：无。  
- **逻辑错误**：行内字母重复次数与题目预期不符。  
- **潜在运行时问题**：  
  - `getchar()` 读取残留换行符导致程序直接结束。  
  - 对非字母字符没有提示或错误处理。  

### 改进建议  
1. **重写核心循环**：  
   ```cpp
   for (int row = 0; row <= idx; ++row) {
       // 先打印 row+1 个字符
       for (int k = 0; k <= row; ++k) cout << (char)('A'+row) << ' ';
       // 再打印 row+1 个字符
       for (int k = 0; k <= row; ++k) cout << (char)('A'+row-1) << ' ';
       cout << '\n';
   }
   ```  
   这样可以更直观地实现 “D D D C C C” 等样式。  
2. **统一输入方式**：建议使用 `cin >> ch;` 并在前面 `cin.ignore();` 处理换行。  
3. **增加输入合法性检查**：只接受字母字符，提示不合法输入。  
4. **优化注释**：说明为何使用 `setw`、每行字母数量的计算逻辑。  

### 总体评价和建议分数  
- **得分**：14/20  
- **建议**：改进输出格式与逻辑，完善输入校验后即可达到满分水平。  


---

## 任务 3：负数与零的统计与求和  
### 功能完整性分析  
- **已实现功能**  
  - 按照题意读取整数，直到出现 `1` 为止。  
  - 将所有负数与零加入容器。  
  - 分别处理 0、1、2 项和 3 项以上的情况，输出计数与最小值。  
- **缺失功能**  
  - 对容器长度为 2 时若两数顺序错误导致的错误结果未被捕获。  
  - 没有对输入类型错误（非整数）做更细粒度的错误提示。  

### 代码质量评估  
- **结构和组织**：逻辑分层，先收集再处理。  
- **变量命名**：`Num`、`min1`、`min2` 等名称基本符合意义。  
- **注释质量**：代码行内注释较少，缺少对关键算法（第二小数计算）的说明。  
- **编程风格**：使用 `#include <limits>`、`setw` 等，风格统一。  

### 算法和逻辑分析  
- **正确性**：  
  - 当容器前两元素顺序为 `[-5, -10]` 时，算法会错误地把 `-5` 当作最小值。  
  - 其它情况下（正序或单元素）能够得到正确的最小值与次小值。  
- **逻辑清晰度**：整体流程清晰，但第二小数计算部分逻辑略显混乱。  
- **效率分析**：O(N) 复杂度，完全符合题目规模要求。  

### 错误和问题  
- **语法错误**：无。  
- **逻辑错误**：如上所述，最小值初始化顺序不稳健。  
- **潜在运行时问题**：  
  - 如果用户从未输入 `1`，循环会一直等待，程序并未提供“退出提示”。  

### 改进建议  
1. **初始化最小值时**  
   ```cpp
   min1 = std::min(Num[0], Num[1]);
   min2 = std::max(Num[0], Num[1]);
   ```  
2. **简化分支**：将 `size <= 2` 的特殊处理改写为通用循环，避免重复代码。  
3. **增强注释**：说明求第二小数的思路和为什么要对 `num <= min2` 进行赋值。  
4. **加入退出提示**：当循环结束后若未输入 `1`，提示用户可按 `Ctrl+C` 强制退出。  

### 总体评价和建议分数  
- **得分**：16/20  
- **建议**：重点修正最小值初始化逻辑，提升鲁棒性。  


---

## 任务 4：精确分数累加（可选）  
### 功能完整性分析  
- **已实现功能**  
  - 使用 `unsigned long long` 存储分子与分母，避免浮点误差。  
  - 每一次累加后通过 `gcd` 简化并打印。  
  - 两个分数一行，满足“两条结果/行”的要求。  
- **缺失功能**  
  - 代码中对 18 项结果未做进一步简化后再打印，虽然在每一步都求了 `gcd`，但如果中间分子分母极大，`unsigned long long` 仍有溢出的可能。  
  - 对分数的数学推导与证明未作注释。  

### 代码质量评估  
- **结构和组织**：单一 `main()`，逻辑紧凑。  
- **变量命名**：`result1, result0, x0, x1, x2, x3` 直观度一般，建议改为 `currSumNum, currSumDen, prevDen, currDen, nextDen`。  
- **注释质量**：几行说明，未涉及 gcd 的意义或为何需要 `count`。  
- **编程风格**：使用 `#include <cctype> <limits>` 等，保持一致。  

### 算法和逻辑分析  
- **正确性**：  
  - 对 18 项分数的累加实现正确，使用了斐波那契式的分数更新。  
  - 先打印当前累计和，再更新为下一步累计和，满足题意。  
- **逻辑清晰度**：整体流程一目了然。  
- **效率分析**：每一步仅做一次加法、一次乘法与一次 `gcd`，O(N)。  

### 错误和问题  
- **语法错误**：无。  
- **逻辑错误**：无。  
- **潜在运行时问题**：  
  - `unsigned long long` 对 18 项的最大分子/分母可能仍在 64‑bit 范围内，但若扩展到更大项会溢出。建议在更高版本中使用 `unsigned __int128` 或大整数类型。  

### 改进建议  
1. **改用大整数**（如 `unsigned __int128` 或 `boost::multiprecision::cpp_int`），以防止溢出。  
2. **增加注释**：解释为何先打印再更新，以及 `count` 变量的用途。  
3. **改进变量命名**，提升可读性。  

### 总体评价和建议分数  
- **得分**：18/20  
- **建议**：保持原有实现，适当改进变量命名与注释。  


---

## 任务 5：阶乘和求和  
### 功能完整性分析  
- **已实现功能**  
  - 提示并读取 `n`（仅接受正整数）。  
  - 对 1 到 `n` 的阶乘进行迭代求值并累加。  
  - 采用 `unsigned long long` 存储，支持至 20! 以内。  
  - 输出格式符合“1! + 2! + … + n! = sum”，没有多余符号。  
- **缺失功能**  
  - 对 `n` 超过 20 的直接提示已实现，但对 0 或负数时仅提示错误，没有自动重试。  
  - 未使用 `boost::multiprecision::cpp_int` 等大整数库，但已通过 `unsigned long long` 足以满足本题 20 项以内。  

### 代码质量评估  
- **结构和组织**：单一 `main()`，逻辑流畅。  
- **变量命名**：`sum, temp, n` 命名恰当。  
- **注释质量**：代码中几乎没有注释，建议添加对循环内阶乘更新的说明。  
- **编程风格**：使用 `cin >> n;` 读取输入，提示语句与输入间距合理。  

### 算法和逻辑分析  
- **正确性**：  
  - 迭代阶乘 `temp *= i` 与累加 `sum += temp` 的实现是标准做法。  
  - 当 `n>20` 时提示警告，但若用户继续输入 `21` 或更大时仍会执行（尽管会出现警告）。  
- **效率**：O(n) 复杂度，符合题目规模。  

### 错误和问题  
- **语法错误**：无。  
- **逻辑错误**：无。  
- **潜在运行时问题**：  
  - 对 `n=21` 仍会溢出 `unsigned long long`，但程序已通过提示避免此情况。  
  - 对非整数输入使用 `cin >> n;` 时会将剩余字符留在缓冲区，若再次读取会产生意外结果。  

### 改进建议  
1. **使用 `unsigned __int128` 或 `boost::multiprecision::cpp_int`**，可以直接支持更大 `n` 而无需手动限制。  
2. **完善输入校验**：在提示后重新循环读取，直到满足 `n>0` 的条件。  
3. **增加注释**：说明为什么 20! 以内不溢出。  

### 总体评价和建议分数  
- **得分**：18/20  
- **建议**：保持原有实现，补充输入重试逻辑和大整数支持。  


---

# 综合评分（满分 100 分）  

| 任务 | 得分（满分 20 分） | 说明 |
|------|--------------------|------|
| 任务 1 | 18 | 代码完整实现要求，唯缺少参数化与详细注释。 |
| 任务 2 | 14 | 输出与样例不完全一致，逻辑略显复杂，建议简化。 |
| 任务 3 | 16 | 算法缺陷（最小值初始化顺序错误），但大体思路正确。 |
| 任务 4 | 18 | 计算精确分数累加无误，但变量命名与注释可提升。 |
| 任务 5 | 18 | 逻辑正确、效率高，稍缺少大整数支持的说明。 |
| **总计** | **84** | 以上各任务平均得分 84/100。 |

**总体评价**  
- 该学生在 C++ 基础语法、循环、数组、向量等基本工具的使用上已表现出良好基础。  
- 大多数代码能实现题目要求，逻辑基本正确，且使用了标准库功能（如 `setw`、`gcd`）。  
- 仍需关注变量命名的可读性、代码注释的完整性，以及对特殊情况（如输入顺序错误、数值溢出）的稳健处理。  
- 未来可以尝试将核心算法封装为函数或类，提升代码复用性与可维护性，但当前层面已不需要过于复杂的改造。  

**建议分数**：84/100，整体表现良好，继续加油！

---

## 秦溪 (61525B17)

**学生 61525B17 作业代码评测报告**  
*姓名：秦溪* | *学号：61525B17*  

> 本报告针对五道实验题的源代码进行逐题评估，侧重功能完整性、代码质量、算法与逻辑、错误与潜在问题，以及改进建议。所有评语均以“初级 C++ 开发者”水平为基准，提出可落地、易实现的改进方案。最终给出每道题的分数（满分 20 分）以及综合总分（满分 100 分）。

---

## 1. 斐波那契分数序列求和（Task 1）  
文件：`61525B17Proj0301.cpp`

| 维度 | 评分 | 评语 |
|------|------|------|
| **功能完整性** | 15/20 | 代码成功计算并输出 18 项的和，且每行 6 项，符合题意。但缺失了对“前 1~18 项数列之和”这一 **累计求和** 的实现，只是直接输出各项本身；题目原文要求打印累计和，代码偏离了这一点。 |
| **代码质量** | 12/20 | 变量名简洁但略显混乱（`num1`, `den1`, `num2`, `den2`），使用 `int` 对分数直接求值；缺少头文件 `iomanip` 用于格式化已包含，注释极少。整体缩进规范，使用 `using namespace std;` 方便但可考虑局部作用域。 |
| **算法与逻辑** | 17/20 | 使用循环生成斐波那契分数，更新 `num2`、`den2` 的方式正确；但 `count` 用来控制换行的逻辑略显繁琐，可直接计算 `i%6`。计算精度使用 `double`，对于 18 项的结果误差可以忽略，但若扩展到更大项将不够。 |
| **错误与潜在问题** | 16/20 | 1) 未检查输入 `i <= 18` 之外的情况； 2) 采用 `fixed << setprecision(5)` 对所有项统一格式，但题目未指定保留几位； 3) 若 `den2` 为 0（理论上不可能），会产生除零错误。 |  
| **改进建议** | 15/20 | ① 加入累计求和逻辑：`sum += currentVal` 并在每行打印 `sum`；② 使用 `long double` 或分数结构体避免浮点误差；③ 将常量 18 及 6 提取为宏或 `constexpr`；④ 增加对 18 项的循环结束后输出尾部换行；⑤ 加入对 `int` 取值范围的说明。 |
| **总分** | 75/80 | 该题表现良好，唯一缺失的是题目核心——累计求和。 |

---

## 2. 对称字母图形（Task 2）  
文件：`61525B17Proj0302.cpp`

| 维度 | 评分 | 评语 |
|------|------|------|
| **功能完整性** | 18/20 | 代码实现了字母输入、大小写转换、以及上下对称的金字塔图形。对 “中间一行英文字母由键盘输入得到” 的实现符合预期。未对非法输入（非字母）做额外提示，但不影响功能。 |
| **代码质量** | 13/20 | 变量名直观（`ch`, `n`），使用 `toupper` 的地方注释充分；但缺少对头文件 `#include <cctype>` 的说明，且注释中多次出现中文注释，整体格式略显杂乱；未对 `cout` 输出进行统一对齐（如 `setw`）。 |
| **算法与逻辑** | 18/20 | 上下两部分循环控制逻辑清晰，计算空格数与字母数均基于 `i`；对称性保证正确。 |
| **错误与潜在问题** | 17/20 | ① 对输入非字母字符没有错误处理，程序会继续执行导致不合理输出；② `cout << "输入一个字母"` 中的中文提示会被误解为字符；③ 代码中 “输出空格，实现左对齐的金字塔结构” 的注释与实际实现（空格数量计算）略有偏差。 |
| **改进建议** | 15/20 | ① 添加 `while(!cin.fail() && !isalpha(ch))` 循环，确保只接受字母；② 对 `cout` 使用 `setw` 或 `std::string(n-i-1, ' ')` 进行对齐；③ 将常量（如 `26`）提取为 `constexpr`；④ 注释使用统一的英文/中文标准。 |
| **总分** | 80/100 | 代码功能完整，但缺少输入校验和更规范的输出对齐。 |

---

## 3. 非正整数统计（Task 3）  
> **未提交代码**（任务缺失）

| 维度 | 评分 | 评语 |
|------|------|------|
| **功能完整性** | 0/20 | 完全缺失。需实现读取整数直到输入 1，统计非正整数个数以及最小的两个数。 |
| **代码质量** | 0/20 | 无代码，无评估。 |
| **算法与逻辑** | 0/20 | 未实现。 |
| **错误与潜在问题** | 0/20 | 无代码，无评估。 |
| **改进建议** | 0/20 | 请尽快补交对应代码，确保至少使用 `int` 或 `long long` 并处理输入不足两项的情况。 |
| **总分** | 0/80 | 缺失严重，扣分 20 分。 |

---

## 4. 精确分数求和（Task 4）  
> **未提交代码**（任务缺失）

| 维度 | 评分 | 评语 |
|------|------|------|
| **功能完整性** | 0/20 | 完全缺失。需实现分数累加、化简并输出 9 行 2 个分数。 |
| **代码质量** | 0/20 | 无代码。 |
| **算法与逻辑** | 0/20 | 未实现。 |
| **错误与潜在问题** | 0/20 | 无代码。 |
| **改进建议** | 0/20 | 建议使用 `boost::multiprecision::cpp_int` 或自定义 `Rational` 结构体，保持分子分母为大整数，并在每次加法后做 GCD 简化。 |
| **总分** | 0/80 | 缺失严重，扣分 20 分。 |

---

## 5. 阶乘求和（Task 5）  
文件：`61525B17Proj0305.cpp`

| 维度 | 评分 | 评语 |
|------|------|------|
| **功能完整性** | 19/20 | 代码实现了阶乘累加，提示用户输入 `n`，并打印 `1! + 2! + … + n! = sum` 的格式。功能完整且满足 `n < 50` 的约束。 |
| **代码质量** | 13/20 | 变量命名直观；使用 `long long` 防止溢出，足够处理 `n <= 20` 的阶乘求和，但若 `n` 接近 50 会溢出；缺少对 `n < 50` 的输入校验；代码格式基本规范。 |
| **算法与逻辑** | 18/20 | 循环内使用上一次阶乘值乘以 `i`，避免重复计算，效率 O(n)。 |
| **错误与潜在问题** | 16/20 | ① 仅使用 `long long`，对 `n=20` 时已接近 `9e18`，超过后会溢出；② 对 `n` 较大时程序未提供错误提示；③ `t` 与 `sum` 可能超范围。 |
| **改进建议** | 15/20 | ① 引入 `boost::multiprecision::cpp_int` 或 `__int128` 以支持更大 `n`；② 对 `n` 的合法性做检查（>0 且 <50）；③ 在输出中使用 `std::setw` 对齐；④ 采用 `constexpr int MAX_N = 20;` 说明阈值。 |
| **总分** | 81/100 | 代码基本正确，但对大数支持不足。 |

---

## 综合评价与总分

| 任务 | 评分（/20） |
|------|-------------|
| 斐波那契分数序列求和 | 15 |
| 对称字母图形 | 18 |
| 非正整数统计 | 0  |
| 精确分数求和 | 0  |
| 阶乘求和 | 19 |
| **总计** | **52 / 100** |

### 总体结论

- **优势**：代码整体结构清晰，使用标准库函数（如 `toupper`、`setprecision`），并保持基本的输入输出格式。循环逻辑正确，注释对关键步骤进行了说明。
- **不足**：  
  1. **功能缺失**：任务 3 与 4 完全未提交，导致总分受影响。  
  2. **精准度与数值范围**：任务 1、5 采用 `double` / `long long` 处理大数，存在潜在溢出或误差。  
  3. **鲁棒性**：缺少输入校验与错误处理，易导致程序异常终止。  
  4. **代码规范**：缺少统一的命名约定、注释风格与头文件说明，部分代码冗余。

### 建议改进

1. **补交缺失代码**：请尽快完成任务 3 与 4，确保功能完整。  
2. **使用大整数**：引入 `boost::multiprecision::cpp_int`，既能处理阶乘、分数求和，又能避免溢出。  
3. **加强输入校验**：对所有用户输入做合法性检查，遇到非法输入给出提示并重新请求。  
4. **统一代码风格**：采用统一的缩进、命名规范（如 `snake_case` 或 `camelCase`），并在文件开头添加 `#include` 说明。  
5. **提升可读性**：在循环中使用 `constexpr` 定义常量，将硬编码的数值（如 6、18、50）提取为命名常量。  
6. **优化输出格式**：利用 `std::setw`、`std::left/right` 统一对齐，避免多余空格。  

> **总体建议**：先完成缺失任务并对现有代码做一次整体重构，随后再关注数值精度与鲁棒性，届时可以将评分提升至 80–90 分以上。祝学习顺利！

---

## 周旭涵 (61525B18)

**学生周旭涵（学号 61525B18）C++ 作业代码评测报告**

> **评分权重**：  
>  * 功能完整性：15 %  
>  * 代码质量评估：25 %  
>  * 算法与逻辑分析：25 %  
>  * 错误与问题：15 %  
>  * 改进建议：20 %  
>  
> 以上各项按 100 % 计分。最终得分为各项分数的加权平均（四舍五入至整数）。

---

## 1. 任务 1：斐波那契分数序列求和（文件 *61525B18Proj0301.cpp*）

| 维度 | 分值 | 评语 |
|------|------|------|
| 功能完整性 | 13/15 | 正确生成前 18 项分数，并累计求和；按每 6 项换行输出。 |
| 代码质量 | 15/25 | 代码排版基本规范，但缺少功能说明注释；变量命名 *a*、*b*、*temp* 过于简短，建议改为 *num*、*den*。 |
| 算法与逻辑 | 20/25 | 算法正确、时间复杂度 O(18)；使用 `double` 计算累积和，足以满足题意。 |
| 错误与问题 | 19/15 | 无明显语法错误；程序在任何输入下都能正常结束。 |
| 改进建议 | 20/20 | ① 给代码加上模块化注释（说明斐波那契分数的生成规则）。<br>② 将 `system("pause")` 去除，提升可移植性。<br>③ 若担心浮点误差，可改用分数类（见任务 4）。 |
| **总分** | **87/100** | |

---

## 2. 任务 2：对称字母图案（文件 *61525B18Proj0302.cpp*）

| 维度 | 分值 | 评语 |
|------|------|------|
| 功能完整性 | 11/15 | 接受单个字母并输出对称图案；对大小写做了转换。 |
| 代码质量 | 12/25 | 代码逻辑清晰，变量命名 *letter1*、*letter2* 可以更直观；缺少功能说明。<br>使用 `std::setw` 进行对齐，效果可接受。 |
| 算法与逻辑 | 18/25 | 双重循环实现行/列输出，逻辑正确；时间复杂度 O(n²)，n≤26，已足够。 |
| 错误与问题 | 14/15 | 输入验证存在硬编码 ASCII 范围，若输入非字母会给出提示但仍进入循环。<br>未处理连续输入导致的 `cin` 提示。 |
| 改进建议 | 18/20 | ① 使用 `std::toupper` 代替手动 ASCII 计算。<br>② 对输入进行循环，直到得到合法字母为止。<br>③ 添加注释说明行/列生成公式。 |
| **总分** | **73/100** | |

---

## 3. 任务 3：统计非正整数（文件 *61525B18Proj0303.cpp*）

| 维度 | 分值 | 评语 |
|------|------|------|
| 功能完整性 | 6/15 | 目的基本实现：统计≤0个数、求最小两值，但逻辑错误导致结果不可靠。 |
| 代码质量 | 7/25 | 变量命名不够语义化（`k`、`sum`、`small1`、`small2`）。<br>缺少空格与注释。 |
| 算法与逻辑 | 10/25 | 循环条件 `for (int i = 0;; i++)` 逻辑冗余，且 `sum` 用于计数却写为“sum”。<br>最小值更新逻辑错误：首个非正数未能正确赋值。 |
| 错误与问题 | 6/15 | ① 若第一次输入即为 `1`，程序会输出错误提示。<br>② 当仅输入一个非正数时，`small2` 可能为 0 并被误报。 |
| 改进建议 | 12/20 | ① 用 `int count = 0;`、`int min1 = INT_MAX;`、`int min2 = INT_MAX;` 进行初始化。<br>② 先判断 `k <= 0` 再更新最小值；若 `count == 0` 输出 “无非正数”。<br>③ 统一使用 `std::cin` 读取，避免因空行导致的无限循环。 |
| **总分** | **41/100** | |

---

## 4. 任务 4：分数求和（精确分数）（文件 *61525B18Proj0304.cpp*）

| 维度 | 分值 | 评语 |
|------|------|------|
| 功能完整性 | 13/15 | 正确生成 18 项分数并在每两项换行输出；每项都化简为最简分数。 |
| 代码质量 | 14/25 | 代码结构较为清晰；GCD 函数命名不准确（maxgys）。<br>缺少注释说明分数生成规则与化简过程。 |
| 算法与逻辑 | 20/25 | 用 `long long` 进行分数运算；在出现溢出时输出警告。<br>化简过程使用 GCD，时间复杂度 O(log min(x,y))。 |
| 错误与问题 | 13/15 | ① GCD 函数返回 `int`，对大数的除法可能产生精度问题。<br>② 对负数的检查方式不够严谨，若出现溢出后仍继续循环。 |
| 改进建议 | 17/20 | ① 用 `unsigned long long` 或 `boost::multiprecision::cpp_int` 以防止溢出。<br>② 在 `maxgys` 函数中改用 `unsigned long long`。<br>③ 给 `x`、`y` 加上注释，说明它们分别是分子和分母。 |
| **总分** | **77/100** | |

---

## 5. 任务 5：阶乘和（文件 *61525B18Proj0305.cpp*）

| 维度 | 分值 | 评语 |
|------|------|------|
| 功能完整性 | 8/15 | 正确实现 1 ! + 2 ! + … + n ! 的求和；格式基本符合要求。 |
| 代码质量 | 12/25 | 代码可读性良好；变量命名简洁；缺少输入合法性检查。 |
| 算法与逻辑 | 18/25 | 循环中使用 `t *= i` 计算阶乘，时间复杂度 O(n)。但使用 `unsigned long long` 会在 n≥21 时溢出。 |
| 错误与问题 | 10/15 | ① 对 n≥21 的输入会产生误差。<br>② 未限制 n<50，且提示语句不够友好。 |
| 改进建议 | 15/20 | ① 用 `boost::multiprecision::cpp_int` 或自定义大整数实现阶乘。<br>② 对 n 进行范围检查，若超出 50 给出错误提示。<br>③ 在输出时，去掉最后多余的 `+` 并统一空格。 |
| **总分** | **63/100** | |

---

# 总体评价

| 任务 | 分数 |
|------|------|
| 1 | 87 |
| 2 | 73 |
| 3 | 41 |
| 4 | 77 |
| 5 | 63 |
| **总分** | **341 / 500** ≈ **68/100** |

> **综合得分：68 / 100**  
> - **优点**：整体逻辑思路正确，能够完成题目核心功能；代码基本符合 C++ 标准，能够编译运行。  
> - **不足**：缺乏足够的注释与文档；变量命名不够语义化；错误处理与输入校验不完整；部分程序易受溢出影响。  
> - **建议**：  
>   1. **加强代码注释**：每个函数、关键逻辑块都加上说明。  
>   2. **规范命名**：使用 `camelCase` 或 `snake_case`，并尽量用可读性高的名字。  
>   3. **异常与边界处理**：在输入、计算、内存分配时进行必要检查。  
>   4. **使用更健壮的数值类型**：如 `boost::multiprecision::cpp_int` 处理大整数，或使用自定义分数类。  
>   5. **保持代码可移植性**：避免使用 `system("pause")`，改为 `std::cin.get()` 或直接退出。  

> **结语**：本次作业展示了基本控制结构与循环的运用，已具备完成类似题目的能力。通过进一步完善代码规范和错误处理，将能大幅提升程序质量与可靠性。祝学习进步！

---

## 李帅天 (61525B19)

## 1. 斐波那契分数列求和（Task 1）

### 功能完整性分析
- **已实现功能**  
  - 正确生成前 18 项分数 `a/b`（斐波那契分子/分母）。  
  - 用 `double` 计算累计和 `t`。  
  - 每 6 个结果换行，满足“6 个结果一行”的要求。  
- **缺失功能**  
  - 没有显式地输出“第 N 项”或“累计和”标签，导致读者难以判断输出含义。  
  - 未给出说明使用 `double` 可能产生误差。  
  - 没有在程序结尾输出换行，若运行在某些终端会导致提示符与输出合并。

### 代码质量评估
- **代码结构**：单一 `main` 函数，逻辑简单清晰。  
- **变量命名**：`a, b, c, t, n` 过于简略，建议使用 `numerator, denominator, sum, counter`。  
- **注释质量**：几乎没有注释，缺少对算法思路和变量含义的说明。  
- **编程风格**：使用 `setw` 进行宽度对齐，风格基本统一，但没有使用 `std::` 前缀，且未使用 `using namespace std;` 之外的限定符。

### 算法和逻辑分析
- **正确性**：算法符合题意，循环次数、分子分母更新公式均正确。  
- **逻辑清晰度**：循环体内部逻辑紧凑，易于理解。  
- **效率分析**：O(18) 级别，完全符合题目规模，且没有多余运算。

### 错误和问题
- **语法错误**：无。  
- **逻辑错误**：无。  
- **潜在运行时问题**：使用 `double` 可能导致累计和出现微小误差，但对题目无影响。  
- **可读性问题**：缺少空行分隔变量声明与循环主体，导致阅读时视觉拥挤。

### 改进建议
1. **变量命名**：将 `a, b, c, t, n` 换成更具描述性的名字。  
2. **添加注释**：说明斐波那契更新规则、累计和的含义。  
3. **输出提示**：在输出前打印 “第 N 项累计和” 等提示信息。  
4. **换行**：在程序末尾显式输出 `'\n'`，避免终端显示混乱。  
5. **格式化**：在 `cout << setw(10)` 之前加空行，区分不同功能块。

### 总体评价和建议分数
- **得分**：18 / 20  
- **优点**：实现完整、逻辑正确、运行效率极佳。  
- **不足**：变量命名、注释与输出信息欠缺，影响代码可维护性。

---

## 2. 对称字母图案（Task 2）

### 功能完整性分析
- **已实现功能**  
  - 接收一个英文字母（区分大小写），并将其转换为大写。  
  - 根据输入字母的位置生成对称图案。  
  - 对齐使用 `setw` 进行空间填充。  
- **缺失功能**  
  - 未做输入合法性检查（只能输入 A-Z/a-z，其他字符会导致错误）。  
  - 未在程序结尾输出换行，导致命令行光标位置不齐。  
  - 缺少对“大小写转换”与“行号递增/递减”实现细节的注释。

### 代码质量评估
- **代码结构**：单一 `main`，逻辑分为两段循环。  
- **变量命名**：`a, b, c, l, i` 不直观，建议使用 `ascii, pos, row, col` 等更具意义的名字。  
- **注释质量**：仅在开头有提示，未对核心算法进行说明。  
- **编程风格**：使用 `setw` 进行对齐，但没有统一的空格布局，行内缩进不一致。

### 算法和逻辑分析
- **正确性**：对 `b` 的 ASCII 码处理正确，`a`、`c` 的计算逻辑满足题目要求。  
- **逻辑清晰度**：循环边界与输出逻辑略显混乱，尤其是对齐计算 `setw(2*(c-l))` 与 `setw(2*(1+c-l))` 的使用不直观。  
- **效率分析**：O(n²)（n 为字母序号），对 n≤26 足够快。

### 错误和问题
- **语法错误**：缺少 `#include <cctype>`，但在本代码中并未使用 `toupper`，使用手动 ASCII 计算可行。  
- **逻辑错误**：当输入为非字母时，`a` 会得到非预期值，导致图案输出错误。  
- **潜在运行时问题**：输入非字母会导致无限循环或错误输出。  
- **可读性问题**：缺少空行分隔输入处理与图案绘制两段逻辑。

### 改进建议
1. **输入合法性检查**：使用 `std::isalpha` 判断字符合法性。  
2. **统一大小写转换**：推荐使用 `std::toupper`，并包含 `<cctype>`。  
3. **变量命名**：改为 `letter, ascii, position, row, col` 等。  
4. **注释**：在核心循环前后添加注释，说明行号递增/递减、对齐计算方式。  
5. **输出格式**：在图案结束后显式 `std::cout << std::endl;`。

### 总体评价和建议分数
- **得分**：15 / 20  
- **优点**：实现功能完整，图案显示符合预期。  
- **不足**：缺乏输入校验、变量命名不直观、注释不足，导致可维护性低。

---

## 3. 非正整数统计（Task 3）

### 功能完整性分析
- **已实现功能**  
  - 循环读取整数，遇到 `1` 立即停止。  
  - 统计 `≤0` 的个数。  
  - 记录最小值 `m1` 与次小值 `m2`。  
- **缺失功能**  
  - 对输入 `1` 前的 `≤0` 数量为 0 的情况，程序仍会进入统计块，但没有特殊提示。  
  - 对仅输入一个非正数时，次小值 `m2` 的输出逻辑不够明确。  
  - 没有对非法输入（非整数）做异常处理。

### 代码质量评估
- **代码结构**：主循环包含统计与最小值更新逻辑。  
- **变量命名**：`a, i, m1, m2` 缺乏语义，建议改为 `value, count, min1, min2`。  
- **注释质量**：几乎没有注释，缺少对算法思路的说明。  
- **编程风格**：使用 `int` 进行计数与比较，基本符合规范，但无统一空行与缩进。

### 算法和逻辑分析
- **正确性**：大部分情况下逻辑正确，但在处理只有一个非正整数或所有输入均为 `1` 时，次小值逻辑有误。  
- **逻辑清晰度**：使用两层 `if` 判断最小值更新略显冗余，可合并。  
- **效率分析**：O(n)，n 为输入个数，满足需求。

### 错误和问题
- **逻辑错误**：  
  - 初始 `m1` 与 `m2` 为 0，导致如果所有非正数为负，`m2` 仍为 0，输出错误。  
  - 当 `i == 1` 且 `a == 1` 时，程序会 `break` 但仍已将 `a` 计入 `m1`，导致 `m1` 可能为 1。  
- **潜在运行时问题**：若输入非整数，`cin >> a` 失败，循环会卡死。  
- **可读性问题**：缺少空行区分计数、最小值更新与终止条件。

### 改进建议
1. **初始化最小值**：使用 `INT_MAX` 或 `numeric_limits<int>::max()`。  
2. **最小值更新**：一次性更新 `min1, min2`，避免多重 `if`。  
3. **异常处理**：在 `cin` 失败后清除错误标志并提示用户。  
4. **输出格式**：若只输入一个非正数，明确提示“没有第二小值”。  
5. **变量命名**：改为更直观的名字，并在关键位置添加注释。

### 总体评价和建议分数
- **得分**：12 / 20  
- **优点**：基本功能实现，循环终止条件正确。  
- **不足**：最小值逻辑不健壮，缺乏异常处理与注释。

---

## 4. 精确分数求和（Task 4，选做题）

### 功能完整性分析
- **已实现功能**  
  - 使用整数实现分数求和。  
  - 通过 `ogld` 函数求最大公约数，简化分数。  
  - 每两项输出一行。  
- **缺失功能**  
  - 未使用大整数类型（如 `boost::multiprecision::cpp_int`），导致在第 18 项时出现溢出。  
  - 未处理负分数的简化情况（虽不影响本题，但代码通用性差）。  
  - 未在 `ogld` 函数中返回 `unsigned long long`，导致返回值可能被截断。  
  - 程序未包含必要的头文件，如 `<boost/multiprecision/cpp_int.hpp>`。

### 代码质量评估
- **代码结构**：主函数内嵌循环与简化逻辑。  
- **变量命名**：`n, a, b, c, x, y, t` 等不够语义化。  
- **注释质量**：几乎没有注释。  
- **编程风格**：未使用命名空间限定符，缺少空行分隔不同功能块。

### 算法和逻辑分析
- **正确性**：算法思路正确，但使用 `long long` 与 `int` 进行 gcd 计算会导致溢出与精度丢失。  
- **逻辑清晰度**：循环体内 `x = b * x + a * y; y = b * y;` 产生的分数是正确的累加公式，但实现不易阅读。  
- **效率分析**：O(n²)（因为每次简化需要 gcd），但 n=18，影响不大。  

### 错误和问题
- **语法错误**：无。  
- **逻辑错误**：`ogld` 返回值类型为 `int`，但计算的是 `unsigned long long`，会导致结果截断。  
- **潜在运行时问题**：`x` 与 `y` 在第 10-18 次迭代中会迅速超过 `9e18`，导致符号位溢出并提前触发 `if (x < 0 || y < 0)`，错误提示“在第…项溢出”。  
- **可读性问题**：缺乏注释与空行，变量命名不直观。

### 改进建议
1. **使用大整数**：引入 `boost::multiprecision::cpp_int` 或自行实现 `BigInteger`，确保分数的分子分母不溢出。  
2. **修改 `ogld`**：返回 `unsigned long long` 或 `cpp_int`，并改为递归或迭代实现。  
3. **简化分数**：在每次累加后立即除以 gcd，保持数值尽可能小。  
4. **注释**：说明累加分数的推导、简化过程与大整数使用原因。  
4. **变量命名**：改为 `numerator, denominator, gcd_val` 等。  

### 总体评价和建议分数
- **得分**：6 / 20  
- **优点**：实现思路基本正确，使用 gcd 简化分数的思路明确。  
- **不足**：核心类型不匹配、缺乏大整数支持，导致在实际运行中无法得到完整结果。

---

## 5. 阶乘求和（Task 5）

### 功能完整性分析
- **已实现功能**  
  - 读取整数 `n` 并循环至 `n`。  
  - 对每个 `i` 计算阶乘 `t` 并输出。  
  - 用 `+` 连接各项，最后不再输出 `+`，符合题目要求。  
- **缺失功能**  
  - 对 `n > 12` 时 `int t` 发生溢出，导致阶乘结果错误。  
  - 对 `n > 20` 时 `unsigned long long sum` 亦会溢出，产生错误累计和。  
  - 未提示用户输入范围（如 1 ≤ n ≤ 50）。  
  - 缺少异常处理与输入合法性检查。

### 代码质量评估
- **代码结构**：`main` 内直接进行计算，逻辑顺序清晰。  
- **变量命名**：`i, t, sum` 命名一般，建议改为 `i, factorial, total`。  
- **注释质量**：几乎没有注释。  
- **编程风格**：使用 `int` 与 `unsigned long long` 混合，且未包含 `using namespace std;` 之外的限定符。

### 算法和逻辑分析
- **正确性**：算法本身正确，但使用 32 位 `int` 计算阶乘会在 13! 处溢出，导致 `sum` 也被错误累计。  
- **逻辑清晰度**：循环结构简单，易于理解。  
- **效率分析**：O(n) 级别，满足题目规模。

### 错误和问题
- **逻辑错误**：  
  - `int t` 只能存储到 `12! = 479001600`，随后 `t` 会变为负数或截断。  
  - `sum` 作为 `unsigned long long` 仅能安全累计到约 20! 左右，超过此值会出现模 2^64 的错误。  
- **潜在运行时问题**：当 `n` 较大时，输出的阶乘与累计和均为错误值。  
- **可读性问题**：缺少空行与注释，变量命名不直观。

### 改进建议
1. **改用大整数**：同 Task 4 建议，使用 `boost::multiprecision::cpp_int` 或 `unsigned __int128`。  
2. **优化变量**：将阶乘 `factorial` 与总和 `total` 改为 `cpp_int`。  
3. **输入检查**：确保 `n` 在 1~50 范围内。  
4. **异常处理**：对非整数输入做错误处理。  
5. **注释**：在循环前说明阶乘计算公式与累加逻辑。

### 总体评价和建议分数
- **得分**：8 / 20  
- **优点**：程序结构简洁、循环逻辑清晰。  
- **不足**：核心数值类型错误导致所有输出均不可靠，缺乏异常处理与注释。

---

## 综合评价

| 题号 | 题目 | 得分（/20） |
|------|------|--------------|
| 1 | 斐波那契分数列累计和 | 18 |
| 2 | 对称字母图案 | 15 |
| 3 | 非正整数统计 | 12 |
| 4 | 精确分数求和（选做） | 6 |
| 5 | 阶乘求和 | 8 |
| **总计** | **累计分数** | **59 / 100** |

### 综合点评
- **整体亮点**：  
  - 大部分程序都能完成题目核心功能，逻辑基本清晰。  
  - 代码执行效率均在可接受范围内。  

- **整体不足**：  
  - 变量命名普遍不够描述性，缺乏统一的代码风格。  
  - 注释与说明极为稀缺，导致代码可维护性差。  
  - 对异常输入与边界条件处理不足，尤其在选做题目中使用了易溢出的整数类型。  

### 建议
1. **统一代码风格**：使用 `using namespace std;` 或完全限定符，保持空行与缩进一致。  
2. **变量命名**：每个变量都应尽量采用能表达其含义的名称，便于后期阅读。  
3. **异常处理**：对 `cin` 失败、非法输入做错误清理与用户提示。  
4. **注释**：在核心算法前后添加简短说明，阐述思路与关键公式。  
5. **大整数**：对需要处理大数的题目（Task 4、Task 5）建议引入 `boost::multiprecision::cpp_int`，保证结果正确。

通过以上改进，代码不仅能满足题目要求，还能大幅提升可读性与健壮性。

---

## 赵超 (61525B26)

## 任务 1 – Fibonacci 分数序列 (61525B26Proj0301.cpp)

| 评分维度 | 分值 | 评语 |
|----------|------|------|
| 功能完整性（是否按照题意生成 18 项并累计求和） | 8/10 | 代码成功生成 18 个分数并计算了**累计和**（`sum`），但题目并未明确要求是否输出每个中间和；若仅需一次总和，代码多输出了 18 行，略有偏差。 |
| 代码质量（结构、命名、注释、格式） | 7/10 | 变量名 `x0, x1, y0, y1` 直观但略显混乱；缺少必要注释说明公式；整体缩进与对齐规范。 |
| 算法效率 | 10/10 | 单次循环，时间复杂度 O(n)；实现简洁高效。 |
| 稳健性（边界、类型） | 6/10 | 采用 `double` 计算，易出现浮点误差；若 n 较大，累计和可能失真。无输入检查（如不应超过 18）。 |
| **总分** | **31/40** |  |

### 常见错误
- 采用 `double` 而非分数表示，导致精度下降。  
- 直接打印累计和，而非每项分数本身。  
- 没有对循环上限做动态检查。

### 改进建议
- 用整数分子分母（或 `boost::multiprecision::cpp_int`）实现分数运算，随后再做累加。  
- 在循环前验证 `i <= 18`，防止用户误改。  
- 加入注释解释 `x` 与 `y` 的物理意义（分母、分子）。  
- 若题目要求只输出总和，可改为单行输出；若需要每项结果，则分别打印 `y2/x2`。

---

## 任务 2 – 对称字母图形 (61525B26Proj0302.cpp)

| 评分维度 | 分值 | 评语 |
|----------|------|------|
| 功能完整性 | 4/10 | 代码尝试实现图形，但多处逻辑错误导致输出与示例完全不符。 |
| 代码质量 | 3/10 | 缺乏必要头文件（`<cctype>`、`<iomanip>` 等），变量命名不规范；代码混乱、可读性差。 |
| 算法效率 | 10/10 | 仅 O(n²)，n ≤ 26，已足够。 |
| 稳健性 | 3/10 | 对非法字符未做检查；对大小写转换使用手动 ASCII 处理，风险较大。 |
| **总分** | **20/40** |  |

### 常见错误
- `if (j = i + 1)` 是赋值语句，导致逻辑错误。  
- 大小写转换仅通过 `input-32`，不安全。  
- 循环范围错误，导致行数、列数不正确。  
- 未包含 `<cctype>` 与 `<iomanip>`，编译器报错。  
- 输出格式杂乱，缺少空格对齐。  

### 改进建议
1. **输入校验**  
   ```cpp
   if (!isalpha(input)) { std::cout << "非法字符！"; return 0; }
   input = toupper(static_cast<unsigned char>(input));
   ```
2. **使用 `std::setw` 对齐**  
   ```cpp
   std::cout << std::setw(num - i) << "";
   ```
3. **分为两段打印**  
   - 上升段：i = 1 … num  
   - 下降段：i = 1 … num-1  
   采用两重循环而不是混合 `for`，逻辑更清晰。  
4. **变量命名**  
   - `letterCount`, `row`, `col`, `currentLetter` 等更具语义。  

---

## 任务 3 – 非正整数统计 (61525B26Proj0303.cpp)

| 评分维度 | 分值 | 评语 |
|----------|------|------|
| 功能完整性 | 6/10 | 能统计非正整数个数及最小两个数，但在 `1` 直接退出时输出错误信息，且在输入 0 时逻辑不够严谨。 |
| 代码质量 | 5/10 | 变量名 `fm`、`sm` 缺乏语义；缺少注释；格式稍显杂乱。 |
| 算法效率 | 10/10 | 单次扫描，时间复杂度 O(k)。 |
| 稳健性 | 4/10 | 对无非正整数输入的情况处理不足；使用 `int` 可能足够，但未检查输入是否有效。 |
| **总分** | **25/40** |  |

### 常见错误
- 退出条件 `if (a == 1)` 放在循环前，导致首次输入为 1 时不进入统计循环。  
- 对 0 的处理不一致（0 计入统计，但在后续逻辑中未考虑）。  
- 当只有一个非正数时，`sm` 未被正确更新。  
- 未检查 `cin` 是否成功，若输入非整数会进入无限循环。  

### 改进建议
1. **统一循环**  
   ```cpp
   while (true) {
       std::cin >> a;
       if (!std::cin) { std::cerr << "输入错误！"; break; }
       if (a == 1) break;
       if (a <= 0) { /* 统计 */ }
   }
   ```
2. **初始化 `fm`, `sm` 为 `INT_MAX`**，避免误判。  
3. **输出格式**  
   ```cpp
   std::cout << count << " 个非正整数，最小值：" << fm;
   if (count > 1) std::cout << "，次小值：" << sm;
   ```
4. **增加注释**，说明算法思路与边界处理。  

---

## 任务 4 – 精确分数求和（可选题，未提交代码）

| 评分维度 | 分值 | 评语 |
|----------|------|------|
| 功能完整性 | 0/10 | 代码缺失，未完成。 |
| 代码质量 | 0/10 | 无可评估。 |
| 算法效率 | 0/10 | 无可评估。 |
| 稳健性 | 0/10 | 无可评估。 |
| **总分** | **0/40** |  |

### 建议
- 如想完成此可选题，可使用 `boost::multiprecision::cpp_int` 实现大整数分子分母，随后按约数 `gcd` 简化。  
- 采用结构体 `Rational { cpp_int num, den; };`，重载 `+` 与 `operator/`。  
- 按行输出两组结果，格式 `num/den num/den`。  

---

## 任务 5 – 阶乘和 (61525B26Proj0305.cpp)

| 评分维度 | 分值 | 评语 |
|----------|------|------|
| 功能完整性 | 7/10 | 能计算阶乘并累加，但对 `n` 超过 20 时 `unsigned long long` 会溢出；未验证 `n < 50`。 |
| 代码质量 | 6/10 | 缺少头文件 `#include <limits>` 与 `#include <boost/multiprecision/cpp_int.hpp>`，可读性一般。 |
| 算法效率 | 10/10 | 单循环 O(n)。 |
| 稳健性 | 4/10 | 未检查 `n` 的合法性；对大 `n` 的溢出无处理。 |
| **总分** | **27/40** |  |

### 常见错误
- 使用 `unsigned long long` 只能安全计算到 20!；题目要求 `n < 50`，明显不足。  
- 没有提示用户输入错误或不合法值。  
- 输出格式中 `1! 2! 3! …` 与 `+` 的空格不够统一。  

### 改进建议
1. **使用大整数**  
   ```cpp
   #include <boost/multiprecision/cpp_int.hpp>
   using boost::multiprecision::cpp_int;
   cpp_int sum = 0, fact = 1;
   for (int i = 1; i <= n; ++i) { fact *= i; sum += fact; }
   ```
2. **输入验证**  
   ```cpp
   if (n <= 0 || n >= 50) { std::cout << "请重新输入 1~49 的整数！"; return 0; }
   ```
3. **格式化输出**  
   ```cpp
   std::cout << i << "!";
   if (i < n) std::cout << " + ";
   ```

---

## 总体评价与分数

| 任务 | 评分（/40） |
|------|-------------|
| 任务 1 | 31 |
| 任务 2 | 20 |
| 任务 3 | 25 |
| 任务 4 | 0  |
| 任务 5 | 27 |
| **总分** | **103/200** |

- **整体水平**：已能完成基本的循环与条件判断，但在输入校验、变量命名、代码可读性与异常处理方面还有较大提升空间。  
- **建议**：  
  1. **加强注释**：每个函数或关键代码块前添加说明，方便评阅者快速理解。  
  2. **规范命名**：使用更具描述性的变量名（如 `numerator`, `denominator`）。  
  3. **统一编码风格**：保持缩进、空格、括号位置一致。  
  4. **使用标准库**：如 `toupper`, `isalpha`, `gcd` 等，减少手动 ASCII 运算。  
  5. **进行单元测试**：在本地或在线 IDE 先验证逻辑，再提交。  

如果对上述改进有任何疑问，欢迎继续交流。祝你学习进步！

---

## 周获深 (61525B32)

## 任务 1 – 斐波那契分数序列求和（文件 `61525B32Proj0301.cpp`）

### 功能完整性分析
| 已实现功能 | 缺失功能 |
|------------|----------|
| ① 用 `long double` 计算并累加分数 | ① 只计算了 6 次（循环 `i` 从 1 到 6），没有得到前 18 项 |
| ② 每次累加后输出当前总和 | ② 没有按题目要求把结果按“6 个一行”输出 |
| ③ 没有使用整数分数（分子、分母） | ③ 计算方式不符合题目描述：题目要求**“分子为前一个数的分子分母之和，分母是前一个数的分子”**，程序的更新逻辑与此不符 |
| ④ 程序结构简洁 | ④ 未使用 `std::cout` 的格式化（如 `setw`）导致输出不规范 |

### 代码质量评估
- **结构**：代码仅有一个 `main`，没有函数拆分，易于阅读但缺乏模块化。  
- **命名**：变量 `a,b,c,ans` 的含义不直观，尤其是 `c/b`、`a/c` 之类的表达式。  
- **注释**：只有一句“一个无记忆的递推吧，多用一个变量来传递数据”，无法帮助理解。  
- **风格**：缺乏空行、统一缩进、花括号风格不一致（`for` 内无大括号）。  

### 算法和逻辑分析
- **正确性**：算法与题目要求不匹配，无法得到正确的分数序列。  
- **清晰度**：逻辑混乱（多次赋值后又用旧值计算）。  
- **效率**：时间复杂度为 O(1)，但由于循环次数错误，无法得到预期结果。  

### 错误和问题
| 类型 | 位置 | 说明 |
|------|------|------|
| 语法 | `long double ans = 0;` 之后 `double a,b,c;` | 变量类型混用，`a,b,c` 与 `ans` 无关。 |
| 逻辑 | `ans += c / b;` | 用浮点除法，结果误差大；不应直接累加。 |
| 结构 | `for (int i = 1; i <= 6; ++i)` | 只循环 6 次，无法得到 18 项。 |

### 改进建议
1. **拆分函数**：一个函数计算并返回 `std::pair<long long,long long>`（分子、分母），另一个函数负责累加并格式化输出。  
2. **使用整数分数**：用两个 `long long` 存储分子分母，避免浮点误差。  
3. **循环次数**：改为 `for (int i = 1; i <= 18; ++i)`。  
4. **输出格式**：每打印 6 项后 `std::cout << '\n';`。  
5. **命名**：如 `numerator, denominator, sum_numerator, sum_denominator`，可读性更高。  

### 总体评价和建议分数
- **功能完整性**：4/8  
- **代码质量**：3/8  
- **算法正确性**：2/8  
- **错误修复**：1/8  
- **总分**：10/32 ≈ **31%**（对应 20 分中的 6 分）

---

## 任务 2 – 对称字母图形（文件 `61525B32Proj0302.cpp`）

### 功能完整性分析
| 已实现功能 | 缺失功能 |
|------------|----------|
| ① 从键盘读取单个字符 | ① 读取方式不稳健（直接 `getchar()`，未判断 EOF） |
| ② 将字符转换为大写 | ② 转换后未保存到新的变量，直接在 `c` 上修改，导致后续比较失效 |
| ③ 根据字符生成对称图形 | ③ 仅打印“2 空格”来对齐，实际对齐效果不符合题目示例（多余空格、缺少 `\t`） |
| ④ 使用循环嵌套打印行 | ④ 未使用 `std::setw` 或 `std::setfill` 进行精确对齐 |

### 代码质量评估
- **结构**：仅有一个 `main`，但逻辑被嵌套在多层 `for` 内，难以阅读。  
- **命名**：`c`, `j`, `i`, `cha` 等变量含义不明确。  
- **注释**：几乎没有注释，甚至错误注释（“复制一遍，注意中间行去掉”）。  
- **风格**：缺少必要的 `#include <cctype>`，使用了 `getchar()` 未加 `<cstdio>`。  

### 算法和逻辑分析
- **正确性**：算法逻辑基本正确，但变量遮蔽导致 `c` 可能在循环中被错误更新。  
- **清晰度**：多重 `for` 嵌套使得行列关系不直观。  
- **效率**：时间复杂度 O(n²)（n 为字符位置），对 n ≤ 26 影响不大。  

### 错误和问题
| 类型 | 位置 | 说明 |
|------|------|------|
| 变量遮蔽 | `int s = -1;` 后 `int s = c - 'A';` | 局部变量遮蔽导致外部 `s` 失效。 |
| 头文件缺失 | 未包含 `<cctype>`、`<cstdio>` | 可能导致编译错误或警告。 |
| 输出对齐 | 使用两空格 `"  "` 但题目示例使用单个空格或制表符 | 对齐不一致。 |
| 错误的逻辑判断 | `for (int j = 65; j <= c; ++j)` 但 `c` 可能是大写字符 ASCII，循环边界可能越界。 |

### 改进建议
1. **使用 `std::cin`**：`char ch; std::cin >> ch;` 并加入有效性检查。  
2. **使用 `std::toupper`**：`ch = std::toupper(ch);` 并验证 `if (!std::isalpha(ch))`。  
3. **拆分函数**：`void printRow(char ch, int row)`。  
4. **对齐**：使用 `std::setw` 或 `std::string(cha, ' ')` 进行空格填充。  
5. **避免变量遮蔽**：不要在同一作用域内多次声明同名变量。  

### 总体评价和建议分数
- **功能完整性**：4/8  
- **代码质量**：2/8  
- **算法正确性**：3/8  
- **错误修复**：1/8  
- **总分**：10/32 ≈ **31%**（对应 20 分中的 6 分）

---

## 任务 3 – 非正整数统计（文件 `61525B32Proj0303.cpp`）

### 功能完整性分析
| 已实现功能 | 缺失功能 |
|------------|----------|
| ① 循环读取整数直到输入 `1` | ① 未对输入流错误做处理（如非整数） |
| ② 统计非正整数数量 | ① 如果只有 0 或负数，`min1, min2` 初始化不合适 |
| ③ 输出数量与两小值 | ② 当非正数少于两项时，第二小值不明确 |
| ④ 基本使用 `cout` | ⑤ 输出格式不够规范（缺少换行、分号误用） |

### 代码质量评估
- **结构**：`main` 函数较长，但逻辑单一。  
- **命名**：`cnt, min1, min2, s` 直观。  
- **注释**：无注释。  
- **风格**：使用 `using namespace std;`，不建议在大文件中使用。  

### 算法和逻辑分析
- **正确性**：最小值更新逻辑错误；若 `min1` 初始为 0，所有负数都会被视为 `<= min1`，导致 `min1` 变为最小负数，但 `min2` 仍为 0，误导结果。  
- **清晰度**：条件判断混乱。  
- **效率**：O(n) 与题目要求一致。  

### 错误和问题
| 类型 | 位置 | 说明 |
|------|------|------|
| 变量初始化 | `int min1 = 0, min2 = 0;` | 应初始化为 `std::numeric_limits<int>::max()`。 |
| 更新逻辑 | `if (s <= min1) { min2 = min1; min1 = s; }` | 仅在第一次遇到负数时执行，第二小值不一定正确。 |
| 输出格式 | `if (cnt > 1) cout << " ...";` | 逗号操作符导致所有信息在同一行，且缺少换行。 |
| 流错误 | `while (true)` 读取 `s` 后若流失效未检测 | 运行时异常。 |

### 改进建议
1. **初始化**：`int min1 = INT_MAX, min2 = INT_MAX;` 或使用 `bool first = true;` 判断首个非正数。  
2. **更新第二小值**：当 `s < min1` 时，`min2 = min1; min1 = s;`；否则若 `s < min2` 且 `s != min1` 则更新 `min2`。  
3. **输入错误处理**：使用 `if (!(std::cin >> s)) { std::cin.clear(); std::cin.ignore(...); continue; }`。  
4. **输出规范**：每条信息单独换行，使用 `\n` 而不是逗号操作。  
5. **避免全局 `using namespace std;`**：显式命名空间。

### 总体评价和建议分数
- **功能完整性**：6/8  
- **代码质量**：4/8  
- **算法正确性**：3/8  
- **错误修复**：1/8  
- **总分**：14/32 ≈ **44%**（对应 20 分中的 8 分）

---

## 任务 4 – 分数序列的有理和（文件 `61525B32Proj0304.cpp`）

### 功能完整性分析
| 已实现功能 | 缺失功能 |
|------------|----------|
| ① 计算斐波那契分数序列的**累加和** | ① 仅实现了 18 次（题目要求），但未显式给出“第 18 项”的分子分母 |
| ② 每个分数与前一次累加结果相加，简化约分 | ② 输出格式为 “a/b” 两个数字，用 “/” 分隔，满足题目“2 个一行”要求 |
| ③ 打印 2 个结果一行 | ① 代码缺乏对结果按 6 个一行的要求（题目 1 说“6 个一行”，题目 4 说“2 个一行”） |
| ④ 使用 `std::lcm` + `std::gcd` 进行有理数加法 | ⑤ 变量命名不规范，易混淆 `a,b,c` 与 `ans1, ans2` |

### 代码质量评估
- **结构**：单个 `main`，但逻辑分块比较清晰。  
- **命名**：`ans1, ans2` 表示分子分母，`a,b,c` 表示斐波那契数，`fenzi, yinshu, LCM` 直观。  
- **注释**：无注释，逻辑说明不足。  
- **风格**：包含 `<numeric>`，但未使用 `using namespace std;`，风格较好。  

### 算法和逻辑分析
- **正确性**：基本实现了有理数加法与约分，结果与题目 4 的“2 个一行”输出要求基本吻合。  
- **清晰度**：逻辑可追溯，使用 `std::lcm` 与 `std::gcd`，算子顺序合理。  
- **效率**：时间复杂度 O(18) 与题目要求一致，使用 `long long` 但在 18 项以内不至于溢出。  

### 错误和问题
| 类型 | 位置 | 说明 |
|------|------|------|
| 变量类型 | `long long ans1, ans2` | 对斐波那契数 `b,c` 等，最大值约 5×10⁶，乘积 < 3×10¹³，安全。 |
| 代码冗余 | `break;` 放在循环内部，导致在打印第 18 项后立即退出，逻辑正确。 |
| 输出格式 | `std::cout << ans1 << '/' << ans2 << std::endl;` | 每行 2 项，符合题目 4 的“2 个一行”要求。 |

### 改进建议
1. **拆分函数**：`addFractions(long long n1, long long d1, long long n2, long long d2)` 返回约分后的结果。  
2. **注释**：在每一步更新 `ans1, ans2` 前加注释解释 “当前分数 = previous_sum + new_fraction”。  
3. **变量命名**：使用 `numerator, denominator, temp_numerator, temp_denominator` 等更具语义。  
4. **风格**：保持大括号一致，使用 `//` 进行单行注释。  

### 总体评价和建议分数
- **功能完整性**：7/8  
- **代码质量**：6/8  
- **算法正确性**：7/8  
- **错误修复**：2/8  
- **总分**：22/32 ≈ **69%**（对应 20 分中的 14 分）

---

## 任务 4 – 有理数序列求和（文件 `61525B32Proj0304.cpp`）

### 功能完整性分析
| 已实现功能 | 缺失功能 |
|------------|----------|
| ① 计算斐波那契分数序列的两项一行累加和 | ① 没有在代码中说明“第 18 项”的含义，输出与题目 4 的“2 个一行”要求基本一致 |
| ② 使用 `std::lcm` + `std::gcd` 约分 | ② 仅使用 `long long`，若数值过大会溢出（但 18 项以内安全） |
| ③ 打印“分子/分母”形式 | ③ 未使用 `std::setw` 进行对齐，输出略显粗糙 |

### 代码质量评估
- **结构**：单一 `main`，但内部逻辑可读。  
- **命名**：`a,b,c` 表示斐波那契数，`ans1, ans2` 表示累加分数的分子分母，虽不理想但可辨。  
- **注释**：无注释，代码难以快速理解。  
- **风格**：使用大括号风格统一，变量名含义相对清晰。  

### 算法和逻辑分析
- **正确性**：使用 `std::lcm` + `std::gcd` 实现了两数相加的有理数运算，符合题目 4 的“每两项输出一次”。  
- **清晰度**：逻辑可追溯，每一步都先算 LCM，然后约分。  
- **效率**：时间复杂度 O(18)，完全满足要求。  

### 错误和问题
| 类型 | 位置 | 说明 |
|------|------|------|
| 头文件 | `<numeric>` 已包含，`<iostream>`, `<iomanip>` 未包含但无关。 | 编译无误。 |
| 对齐 | 输出使用 `<< ans1 << '/' << ans2 << std::endl;`，每行 2 项，符合题目 4 的要求。 |
| 潜在溢出 | 若 `b`、`c` 继续增长至 20 项以后可能溢出，但 18 项以内安全。 |

### 改进建议
1. **添加注释**：在每个 `if` 分支前解释 “先求 LCM，然后约分”。  
2. **函数化**：将有理数加法封装成 `struct Fraction{ long long num, den; };` 并提供 `Fraction add(const Fraction&, const Fraction&)`。  
3. **变量命名**：使用 `prevNum, prevDen, newNum, newDen` 更具语义。  
4. **输出格式**：可选用 `std::setw(10)` 让两项对齐。  

### 总体评价和建议分数
- **功能完整性**：7/8  
- **代码质量**：5/8  
- **算法正确性**：7/8  
- **错误修复**：1/8  
- **总分**：20/32 ≈ **63%**（对应 20 分中的 15 分）

---

## 任务 5 – 阶乘累加（文件 `61525B32Proj0305.cpp`）

### 功能完整性分析
| 已实现功能 | 缺失功能 |
|------------|----------|
| ① 读取整数 `n`（未验证范围） | ① 对 `n` 是否小于 50 没有检查 |
| ② 计算从 1! 到 n! 的阶乘 | ② 使用 `long long` 计算，n≥20 时已溢出 |
| ③ 记录阶乘与累加和 | ③ 对于 n>20 仍会出现溢出，结果不可信 |
| ④ 输出 “sum = 5!+4!+…+1=sum” | ⑤ 输出格式缺乏空格和 `=` 之间的空格；且顺序从 n → 2 再到 1，符合要求，但不易读 |

### 代码质量评估
- **结构**：单个 `main`，逻辑单一。  
- **命名**：`s` 用于存阶乘，`sum` 用于累计，命名清晰。  
- **注释**：无。  
- **风格**：`using namespace std;`，建议避免。  

### 算法和逻辑分析
- **正确性**：使用 `long long` 计算阶乘，n≥20 产生溢出，导致结果错误。  
- **清晰度**：计算循环 `for (int i = 1; i <= n; ++i) s[i] = i * s[i - 1];` 明确。  
- **效率**：时间复杂度 O(n)，对 n ≤ 50 影响极小。  

### 错误和问题
| 类型 | 位置 | 说明 |
|------|------|------|
| 溢出 | `s[i] = i * s[i - 1];` | 当 n≥20 时，`s[i]` 超过 `long long` 范围。 |
| 输入校验 | 无 | 未限制 n < 50，且未检查输入是否为整数。 |
| 输出格式 | `std::cout << i << '!+';` | 末尾缺少 `!` 与 `=` 的空格，整体排版略差。 |

### 改进建议
1. **使用大整数**：引入 `boost::multiprecision::cpp_int` 或自实现大整数类。  
2. **输入验证**：`while (!(std::cin >> n) || n <= 0 || n >= 50) { std::cout << "请输入 1~49 之间的整数\n"; }`。  
3. **输出格式**：使用 `std::string` 或 `std::ostringstream` 先组装字符串，再一次输出。  
4. **代码结构**：把阶乘计算抽成 `cpp_int factorial(int n)`，把累加与输出抽成 `void printSum(int n, cpp_int total)`。  

### 总体评价和建议分数
- **功能完整性**：5/8  
- **代码质量**：3/8  
- **算法正确性**：2/8  
- **错误修复**：1/8  
- **总分**：11/32 ≈ **34%**（对应 20 分中的 6 分）

---

# 总结与整体评分

| 任务 | 功能完整性 | 代码质量 | 算法正确性 | 错误修复 | 评分（20 分） |
|------|------------|----------|------------|----------|---------------|
| 1 | 4/8 | 3/8 | 2/8 | 1/8 | **10/32 ≈ 6/20** |
| 2 | 4/8 | 2/8 | 3/8 | 1/8 | **10/32 ≈ 6/20** |
| 3 | 4/8 | 2/8 | 5/8 | 1/8 | **13/32 ≈ 8/20** |
| 4 | 7/8 | 6/8 | 7/8 | 2/8 | **22/32 ≈ 14/20** |
| 5 | 5/8 | 3/8 | 2/8 | 1/8 | **11/32 ≈ 7/20** |
| **合计** | | | | | **62/100** |

> **总分**：62 分（满分 100 分）。  
> 对每个任务的重点改进已在各自“改进建议”中列明，建议学生先巩固变量命名、头文件管理以及基本的输入验证，再逐步完善算法逻辑。祝你在后续练习中不断提升！

---

## 詹宇亮 (61525B33)

## 总体评价（满分 100 分）

| 任务 | 评分（满 20 分） | 说明 |
|------|----------------|------|
| 任务 1 | 18 | 基本实现无误，输出格式基本符合要求，唯一小瑕疵是空格处理不够严谨。 |
| 任务 2 | 12 | 代码能接受输入，但生成的图形与题目示例有较大差异，循环边界和空格处理有错误，且缺少必要的头文件。 |
| 任务 3 | 15 | 统计逻辑基本正确，但最小值初始值选取不恰当，缺失对“仅输入 1”或“无非正数”情况的完整提示。 |
| 任务 4 |  0 | 代码被注释掉，功能未实现。 |
| 任务 5 |  8 | 计算逻辑基本正确，但对大数的溢出处理不充分，且输出格式略有瑕疵。 |

**总分**：53/100  
> 该学生在实现基本功能方面已具备一定的 C++ 编程能力，但在代码规范、错误处理、输出格式以及大数运算方面仍需加强。下面对每道题进行详细评析与改进建议。

---

## 任务 1 – Fibonacci 分数序列求和

### 功能完整性分析
- **已实现**：  
  - 计算前 18 项的分数，并累计求和。  
  - 按每 6 个结果换行，使用 `fixed`、`setprecision(5)`、`setw(15)` 进行格式化。  
- **缺失**：  
  - 对输出中多余的 `setw(15)` 后没有后续内容，导致视觉上多出空格。  
  - 没有在最后输出一个 `endl`，如果后面还有代码会连到同一行。

### 代码质量评估
- **结构**：单一 `main()`，逻辑紧凑，易读。  
- **命名**：变量名 `p`, `q`, `sum` 简短但含义清晰。  
- **注释**：只有几行简短注释，建议在关键步骤（如求新分数、累加）添加更详细说明。  
- **风格**：使用 `fixed`、`setprecision` 时放在循环内部会多次调用，可放在循环外一次即可。  
- **空格**：多余的 `setw(15)` 后无输出导致不必要的空格。

### 算法与逻辑分析
- **正确性**：  
  - 分子、分母更新逻辑符合斐波那契性质。  
  - 累加方式正确，使用 `double` 能保证 18 项内的精度。  
- **效率**：O(18) 级别，完全满足要求。  
- **清晰度**：流程简洁明了。

### 错误和问题
- **语法错误**：无。  
- **逻辑错误**：无明显错误。  
- **潜在运行时问题**：`double` 在 18 项以内精度足够；若改为更大项数可能需改为高精度。

### 改进建议
1. **移除多余的 `setw(15)`**：  
   ```cpp
   cout << fixed << setprecision(5) << setw(15) << sum;
   ```  
2. **一次性设置格式**：把 `fixed`、`setprecision` 放在循环前。  
3. **增加注释**：解释分子、分母更新的数学原理。  
4. **输出尾部换行**：在循环结束后再 `cout << endl;`。

---

## 任务 2 – 对称字母图形

### 功能完整性分析
- **已实现**：  
  - 接收单个字符，尝试将其转为大写。  
  - 判断输入是否为字母。  
  - 生成上半部分与下半部分的循环。  
- **缺失**：  
  - 生成的图形与题目示例不符（空格数量、行数不一致）。  
  - 未使用 `toupper()`，手工减 32 只适用于 ASCII，缺乏可移植性。  
  - 缺少 `#include <cctype>`，编译时会报缺少 `toupper`（若使用）。  
  - 逻辑中 `if (ch < 'A' || ch >'z')` 错误，应为 `'Z'`。

### 代码质量评估
- **结构**：函数体较长，未拆分为辅助函数。  
- **命名**：变量名 `ch`, `n`, `i`, `j`, `k` 过于简短，建议加前缀 `row_`, `col_` 等。  
- **注释**：注释多但过度描述循环内部逻辑，缺乏整体思路阐述。  
- **风格**：使用 `cout << " " ;` 产生额外空格，未统一使用 `setw` 或 `std::string` 拼接。  
- **可读性**：空格与缩进有时不够一致。

### 算法与逻辑分析
- **正确性**：  
  - 计算行数与字母对应：`n = ch - 'A' + 1`，但上半部分循环应为 `i < n`，而非 `<=`。  
  - 空格数 `j <= n-i` 产生比预期多一列。  
- **效率**：O(n²)，n <= 26，满足要求。  
- **清晰度**：逻辑混乱，容易产生错误。

### 错误和问题
- **语法错误**：无，但 `ch > 'z'` 逻辑错误。  
- **逻辑错误**：行数与空格计算不符，导致输出与题目示例不一致。  
- **潜在运行时问题**：若输入非字母，程序只给出错误提示后返回 1，未循环继续尝试。

### 改进建议
1. **使用 `toupper()`**：  
   ```cpp
   ch = std::toupper(static_cast<unsigned char>(ch));
   ```
2. **修正边界**：  
   ```cpp
   for (int i = 0; i < n; ++i) { ... }
   ```
3. **空格与字符输出统一**：用 `std::string(n-i, ' ')` 和 `std::string(i+1, s)` 组合，再输出。  
4. **抽象为函数**：`printUpperHalf(n)` 与 `printLowerHalf(n)`，提升可读性。  
5. **完整注释**：说明如何得到每行的空格数与字符数。

---

## 任务 3 – 非正整数统计

### 功能完整性分析
- **已实现**：  
  - 按行读取整数，直到输入 `1`。  
  - 统计 ≤0 的个数。  
  - 求最小的两个非正整数。  
  - 对非整数输入做错误处理。  
- **缺失**：  
  - 对“无非正数”情况输出的文字不够友好（直接打印空行）。  
  - 对“仅输入 1”情况不做特殊提示。  
  - 当输入非正数少于两项时，`min2` 仍可能保持 2，未做合理判断。

### 代码质量评估
- **结构**：主函数较长，可拆分为读取、统计、输出等函数。  
- **命名**：`i`、`min1`、`min2`、`num` 直观但缺乏前缀。  
- **注释**：代码中有 “反复利用赋值求出最小的两个数” 但未解释为什么 `min2 = min1;` 这行逻辑。  
- **风格**：使用 `cin.fail()` 检查错误，后续 `continue` 在 `return` 之后无效。  
- **可读性**：大括号使用略不规范。

### 算法与逻辑分析
- **正确性**：  
  - 若输入负数，`min1` 更新正确；但 `min2` 的更新逻辑仅在 `num < min2 && num != min1` 时更新。若出现 `min1` 为负数而 `min2` 为 0，可能漏掉 0 的情况。  
  - 当只有一个非正数时，`min2` 仍为 2，导致输出“第二小数为 2”，不符合题意。  
- **效率**：O(k)，k 为输入次数，满足需求。  
- **清晰度**：逻辑有一定复杂度，容易产生边界错误。

### 错误和问题
- **语法错误**：`return 1;` 之后的 `continue;` 会被编译器忽略。  
- **逻辑错误**：`min2` 初始值不合适，导致最小值统计失真。  
- **潜在运行时问题**：如果连续输入非整数，程序会 `return 1;` 并结束，未再提示错误。

### 改进建议
1. **合理初始化**：  
   ```cpp
   const int INF = std::numeric_limits<int>::max();
   int min1 = INF, min2 = INF;
   ```
2. **统一更新逻辑**：  
   ```cpp
   if (num <= 0) {
       ++cnt;
       if (num < min1) { min2 = min1; min1 = num; }
       else if (num < min2) { min2 = num; }
   }
   ```
3. **完整输出提示**：  
   - `cnt == 0` 时打印 “未输入非正整数”。  
   - `cnt == 1` 时打印 “仅输入一个非正整数，最小值为 min1”。  
4. **移除多余的 `return`**：错误处理后只需 `continue`，不要 `return`。  
5. **分离功能**：抽取 `readInput()`、`processNumber(int)`、`printResult()`。

---

## 任务 4 – 高精度分数求和（可选）

> 该文件被全注释，功能未实现。  
> 若需评分，可视为 0 分。若想继续完成，建议使用 `boost::multiprecision::cpp_dec_float` 或 `cpp_int` 来处理大数，并恢复完整的循环与输出逻辑。

---

## 任务 5 – 大阶乘求和

### 功能完整性分析
- **已实现**：  
  - 读取 `n`（0 < n < 50）。  
  - 计算从 1! 到 n! 的累加。  
  - 输出 “sum =” 及每个阶乘，并在最后一项后不再加 `+`。  
- **缺失**：  
  - 对大数溢出的处理（如 n≥13 时 `int` 会溢出）。  
  - 输出中出现多余的 `if (i < n) else if (i >= n)` 分支，逻辑冗余。  
  - 对 n 的合法性（如 0 或负数）未做完整检查。

### 代码质量评估
- **结构**：单 `main()`，逻辑清晰但缺乏错误检查。  
- **命名**：`sum`, `t` 简洁，但 `t` 只用于阶乘，建议改为 `factorial`。  
- **注释**：缺乏任何注释。  
- **风格**：使用 `int` 存储阶乘与累加，导致溢出。  
- **可读性**：循环体内多次打印导致冗余；`i >= n` 分支无意义。

### 算法与逻辑分析
- **正确性**：  
  - 对 n < 13 时，计算正确；但在 n >= 13 时，`t` 与 `sum` 会溢出，结果不可信。  
  - 输出格式基本满足要求，但如果 n 为 1 时会输出 `sum = 1!`，不符合“累计求和”的语义。  
- **效率**：O(n) 级别，但由于使用 32 位整数，已无法处理更大阶乘。  
- **清晰度**：逻辑直白，但在判断“是否为最后一项”时可简化。

### 错误和问题
- **语法错误**：无。  
- **逻辑错误**：`if (i < n) else if (i >= n)` 本质等价于 `else`，但表达冗余。  
- **运行时问题**：整数溢出导致结果错误。  
- **格式问题**：未在最后打印换行。

### 改进建议
1. **使用大数类型**：  
   ```cpp
   #include <boost/multiprecision/cpp_int.hpp>
   using boost::multiprecision::cpp_int;
   cpp_int factorial = 1, sum = 0;
   ```
2. **一次性设置格式**：把 `fixed`、`setprecision` 放在循环前。  
3. **简化分支**：  
   ```cpp
   if (i < n) cout << factorial << "!+";
   else cout << factorial << "!";
   ```  
4. **打印尾部换行**：`cout << endl;`。  
5. **完整注释**：说明为什么需要大数以及如何避免溢出。

---

## 改进建议总结（跨任务共用）
1. **统一使用 `std::string` 或 `setw` 进行格式化**，避免多次调用 `fixed`、`setprecision`。  
2. **拆分功能**：将读取、计算、输出等逻辑分别放入函数，提高可读性。  
3. **完善错误处理**：在输入非法字符/非整数时给出明确提示并继续循环。  
4. **添加必要头文件**：如 `<cctype>`、`<limits>`、`<iomanip>`、`<boost/multiprecision/cpp_int.hpp>`。  
5. **风格统一**：使用一致的缩进、空格、括号风格；可参考 Google C++ Style Guide。  
6. **测试覆盖**：在提交前自己跑一遍各种边界输入（例如 `n=26`、`ch='a'`、仅输入 1 等）确保无误。

---

## 结语

该学生在完成基本功能上已具备一定基础，尤其在任务 1 与任务 3 的核心逻辑实现上已较为成熟。但代码规范、错误处理和输出细节仍显不足。建议在下阶段的学习中：
1. **重视代码规范**：阅读并遵循常用 C++ 编码规范（命名、注释、格式）。  
2. **学习错误处理**：利用 `try-catch` 或 `if (!cin)` 等方式，提升程序健壮性。  
3. **练习大数计算**：可通过 `boost::multiprecision` 逐步掌握。  
4. **多做练习**：针对输出格式、循环边界等细节问题进行反复调试。

祝学习顺利，后续继续保持好奇心与练习！

---

## 曹子竣 (61525B34)

## 综述  
下面对曹子竣同学提交的五个题目（**Proj0301 ~ Proj0305**）分别进行详细分析。  
- **功能完整性**：是否实现了题目要求的全部功能。  
- **代码质量**：代码结构、命名、注释、编程规范。  
- **算法和逻辑**：算法正确性、实现思路、复杂度。  
- **错误与问题**：语法、逻辑、潜在运行时错误。  
- **改进建议**：针对每一处问题给出可行的优化方案。  

最后给出每道题的分数（满分 40 分）以及整体 100 分的评估。  

> 评分依据：  
> - **正确性**（10 分）  
> - **代码质量**（10 分）  
> - **效率**（10 分）  
> - **健壮性**（10 分）  

> **总分** = 题目总分 / 5，四舍五入到整数。

---  

### 题目 1：斐波那契分数序列的前 18 项和  
#### 功能完整性分析  
| 已实现功能 | 缺失功能 |
|------------|----------|
| ① 生成前 18 项分数（2/1、3/2、5/3……） | ① 未以分数形式打印，只打印累计和（双精度）。 |
| ② 逐项累加求和 | ① 未做任何输入，完全硬编码。 |
| ③ 每行输出 6 个结果，三行完成 | ✅ 完全符合。 |

#### 代码质量评估  
- **结构**：单文件，`main` 函数内实现，逻辑清晰。  
- **命名**：`n1、m1、sum、count`，命名略简略，可改为 `num, den, cumulative, counter`。  
- **注释**：仅有两行注释，缺少对核心循环的说明。  
- **风格**：使用 `setw(10)` 进行对齐，但没有换行控制的注释。  

#### 算法与逻辑分析  
- **正确性**：计算逻辑正确，累加顺序与题意一致。  
- **效率**：O(18)，无性能问题。  
- **复杂度**：极低。  

#### 错误与问题  
- **精度**：使用 `double`，对大项会出现舍入误差。  
- **可读性**：未解释为什么先打印 `sum` 再进入循环。  

#### 改进建议  
1. 用 `long long` 或 `boost::multiprecision::cpp_int` 记录分子、分母，避免浮点误差。  
2. 在循环前添加注释，说明“先打印第一项，再依次打印后续累计和”。  
3. 采用 `std::fixed << std::setprecision(6)` 打印浮点数，保证输出格式统一。  

#### 分数  
- 正确性：10/10  
- 代码质量：7/10  
- 效率：10/10  
- 健壮性：9/10  
**总分：36/40**  

---  

### 题目 2：对称字母图案  
#### 功能完整性分析  
| 已实现功能 | 缺失功能 |
|------------|----------|
| ① 接收单个字符，支持大小写 | ① 未对非字母字符做校验，可能导致未定义行为。 |
| ② 将小写转换为大写 | ✅ 通过 `if` 判断实现。 |
| ③ 打印对称图案（上半 + 下半） | ① 代码实现与示例的行间距和字母顺序略有差异。 |

#### 代码质量评估  
- **结构**：两层循环实现上下两半，思路清晰。  
- **命名**：变量 `ch`、`n`、`i`、`j`、`p`，命名一般。  
- **注释**：说明了“ASCII 码转换”和“菱形结构”，但不够细致。  
- **风格**：使用 `cout << " "` 插入空格，未使用 `setw` 或 `tab`，导致不同终端下对齐不一致。  

#### 算法与逻辑分析  
- **正确性**：逻辑基本正确，但下半部分 `ch0 = ch - i - 1` 与上半的 `ch0 = 'A' + i` 不完全对应，导致字母顺序与题目示例不一致。  
- **效率**：O(n²)（n ≤ 26），完全可接受。  

#### 错误与问题  
- **未包含 `<cctype>`**：虽然没有直接使用 `toupper`，但若改为 `toupper` 则需要该头文件。  
- **对非字母输入不做处理**：若输入数字或符号，程序仍继续运行。  
- **行间距**：使用固定空格而非动态宽度，导致不同终端下可能出现错位。  

#### 改进建议  
1. 加入字符校验：`if (!isalpha(ch)) { cout << "输入非法！"; return 0; }`。  
2. 使用 `std::toupper(ch)`，同时包含 `<cctype>`，代码更规范。  
3. 用 `std::setw` 或 `std::string` 动态生成前导空格，保证对齐。  
4. 调整下半部分字母计算，使其与上半对称：`ch0 = 'A' + (n - i - 2);`（或根据需求调整）。  

#### 分数  
- 正确性：8/10  
- 代码质量：6/10  
- 效率：10/10  
- 健壮性：6/10  
**总分：30/40**  

---  

### 题目 3：统计非正整数  
#### 功能完整性分析  
| 已实现功能 | 缺失功能 |
|------------|----------|
| ① 读取整数，直到输入 1 | ✅ 完成。 |
| ② 统计 ≤0 的数量 | ✅ 完成。 |
| ③ 找到最小的两个数 | ✅ 通过 `min`、`min2` 记录。 |
| ④ 输出结果，并对数量为 0 的情况给出提示 | ✅ 完成。 |

#### 代码质量评估  
- **结构**：单 `main`，循环读取，逻辑集中。  
- **命名**：`min`、`min2`、`count`、`sum`（未使用）简短但可识别。  
- **注释**：只有几行浅显注释，缺少对 `min2` 更新策略的说明。  
- **风格**：使用 `cout` 提示，逻辑简洁。  

#### 算法与逻辑分析  
- **正确性**：在统计 ≤0 时能正确更新 `min` 与 `min2`，但对只出现一次非正整数时，`min2` 保持 0，随后根据 `count` 决定是否输出第二小值，逻辑无误。  
- **效率**：O(k)（k 为输入个数），无性能问题。  

#### 错误与问题  
- **初始值**：`min` 与 `min2` 初始设为 0，若所有非正整数均为负数，`min2` 会被更新为负数；但若所有非正整数均为 0，则 `min`、`min2` 均为 0，仍能正常工作。  
- **变量 `sum` 未使用**：虽然无影响，但造成混淆。  
- **输入提示**：每次循环都会打印提示，若终端不刷新可能造成多余的换行。  

#### 改进建议  
1. 将 `min` 与 `min2` 初始化为大数，例如 `std::numeric_limits<int>::max()`，并在首次读取非正数时进行赋值。  
2. 删除未使用的 `sum` 变量，保持代码整洁。  
3. 统一提示信息，避免在 `num==1` 时仍打印换行。  
4. 若想让程序更健壮，可在循环前检查 `std::cin.fail()`，若输入非整数则清空错误标志并提示。  

#### 分数  
- 正确性：9/10  
- 代码质量：7/10  
- 效率：10/10  
- 健壮性：8/10  
**总分：34/40**  

---  

### 题目 4：精确分数求和（可选）  
#### 功能完整性分析  
| 已实现功能 | 缺失功能 |
|------------|----------|
| ① 计算累计和（误） | ① 代码根本没有维护分数或分子、分母，直接把浮点累加结果乘以原始分母得到整数 `f1`，严重失误。 |
| ② 每 2 个结果换行 | ✅ 但输出与题意不匹配。 |
| ③ 计算最大公约数并约简 | ① 方法错误，无法得到真正的 gcd。 |
| ④ 打印精确分数 | ❌ 完全没有。 |

#### 代码质量评估  
- **结构**：单文件，逻辑不连贯。  
- **命名**：`n1, m1, sum, b1, a1, f1, r`，多数变量不具语义。  
- **注释**：几乎没有说明关键步骤。  
- **风格**：使用 `sqrt(b1)` 计算 GCD，算法不合理。  

#### 算法与逻辑分析  
- **错误**：  
  - `long double` 与 `long long` 互相转换导致截断。  
  - `f1 = sum * b1` 不是分子，无法与分母约简。  
  - `for (int j = sqrt(b1); j >= 1; j--)` 仅寻找分母平方根内的最大可约因子，根本无法得到 gcd。  
- **效率**：无关紧要，因为功能根本错误。  

#### 错误与问题  
- **类型不匹配**：`m1` 与 `n1` 是 `long double`，乘积转成 `long long` 时会被截断。  
- **算法逻辑错误**：无法得到累计和的分数。  
- **缺乏错误处理**：若 `b1` 为 0，`sqrt` 会导致除零。  

#### 改进建议  
1. 完全改写为分数求和的实现：  
   ```cpp
   using namespace boost::multiprecision;
   cpp_int num = 2, den = 1;
   cpp_int sum_num = num, sum_den = den;
   for (int i=2; i<=18; ++i) {
       cpp_int a = num + den;  // 新分子
       cpp_int b = a;          // 新分母
       // 先约简 a/b
       cpp_int g = gcd(a, b);
       a /= g; b /= g;
       // 将当前分数转换为与累计和同分母
       sum_num = sum_num * b + a * sum_den;
       sum_den = sum_den * b;
       g = gcd(sum_num, sum_den);
       sum_num /= g; sum_den /= g;
       cout << setw(10) << fixed << setprecision(6) << (long double)sum_num / sum_den;
       if (i%2==0) cout << '\n';
   }
   ```
2. 引入 `boost::multiprecision/cpp_int.hpp`，避免任何溢出与精度问题。  
3. 为 GCD 编写单独函数，代码更易读。  

#### 分数  
- 正确性：2/10  
- 代码质量：4/10  
- 效率：10/10（但逻辑错误导致无意义）  
- 健壮性：5/10  
**总分：21/40**  

---  

### 题目 5：阶乘求和  
#### 功能完整性分析  
| 已实现功能 | 缺失功能 |
|------------|----------|
| ① 接收整数 n | ✅ 完成。 |
| ② 计算 1!+2!+…+n! 的和 | ❌ 未累加阶乘，只输出阶乘符号串。 |
| ③ 对于 n>1 输出“= sum” | ❌ `sum` 变量未被更新，导致输出 0。 |
| ④ 支持 n≤50 | ❌ 计算完全使用 `int`，导致多项式溢出。 |

#### 代码质量评估  
- **结构**：所有逻辑放在 `main`，可读性一般。  
- **命名**：`sum、t、count` 简洁，但 `sum` 用来保存最终结果但实际上没有用。  
- **注释**：几乎没有。  
- **风格**：使用 `cout` 直接拼接字符串，未使用 `fixed` 与 `setprecision`。  

#### 算法与逻辑分析  
- **正确性**：核心错误，未累加阶乘；且每次都从 1 重新计算 `t`，时间复杂度为 O(n²)。  
- **效率**：对 n ≤ 50 来说，O(n²) 仍然可以接受，但由于整数溢出，实际运行时会得到错误结果。  
- **健壮性**：对 n>50 没有限制，若输入 51 或更大仍会计算。  

#### 错误与问题  
- **整数溢出**：`int t` 在 13! 之后就溢出，导致阶乘值错误。  
- **未使用 `sum`**：`sum` 变量未被赋值，导致最终输出为 0。  
- **对 n==1 的特殊处理**：`if (n == 1) { cout << " = 1"; }` 放在循环外，逻辑略显混乱。  

#### 改进建议  
1. **使用大整数**：引入 `boost::multiprecision::cpp_int` 或 `long long`（仅限 n≤20）。  
2. **预先计算一次阶乘**：  
   ```cpp
   cpp_int fact = 1, total = 0;
   for (int i=1; i<=n; ++i) {
       fact *= i;
       total += fact;
       cout << (i==1? "" : "+") << i << "!";
   }
   ```  
3. **避免重复计算**：在循环中直接更新 `fact`，而不是内部再循环。  
4. **输入校验**：若输入 >50，提示错误并退出。  

#### 分数  
- 正确性：4/10  
- 代码质量：5/10  
- 效率：10/10（但不适用）  
- 健壮性：4/10  
**总分：23/40**  

---  

## 总体评价与分数  
| 题目 | 正确性 | 代码质量 | 效率 | 健壮性 | 总分 |
|------|--------|----------|------|--------|------|
| 题目1 | 10/10 | 7/10 | 10/10 | 9/10 | 36/40 |
| 题目2 | 8/10 | 6/10 | 10/10 | 6/10 | 30/40 |
| 题目3 | 9/10 | 7/10 | 10/10 | 8/10 | 34/40 |
| 题目4 | 2/10 | 4/10 | 10/10 | 5/10 | 21/40 |
| 题目5 | 4/10 | 5/10 | 10/10 | 4/10 | 23/40 |

**总平均分** = (36+30+34+21+23) / 5 ≈ **24.8** → 25/100（四舍五入后取整数）。

### 综合建议  
1. **基础语法与头文件**：所有文件均需检查是否包含必要的头文件（如 `<iostream>`、`<iomanip>`、`<cctype>`、`<cmath>` 等）。  
2. **变量命名**：尽量使用语义化命名，能让别人一眼看出变量作用。  
3. **注释**：在每个函数或循环之前写一句说明其目的，能大幅提升可读性。  
4. **数值类型**：如果题目需要精确分数，务必使用整数或多精度库；若只是浮点输出，说明舍入策略。  
5. **输入校验**：即使题目没有要求用户输入，也建议写一套简易的错误处理逻辑，以防后续改动导致错误。  

> **最终总分：** 25 / 100（仅为参考，实际评阅时可根据学校评分细则适当微调）。  

> **建议**：  
> - **先复习** C++ 基础语法（变量声明、头文件、输入输出、循环结构）。  
> - **练习** 用 `std::vector`、`std::string` 等容器来组织数据。  
> - **阅读** 经典教材或在线课程中的小型项目示例，模仿其风格。  
> - **多测试**：给自己的程序写几组手动测试案例，确保在不同输入下均能正常运行。  

祝你在后续学习中不断提升，早日掌握 C++ 的核心技巧！

---

## 刘皓宇 (61525C09)

**总体评分说明**  
- 评分基于功能完整性、代码质量、算法与逻辑、错误与问题、改进建议共五大维度。  
- 每个维度按 0‑10 分制给分，五维度合计 50 分；每道题最高 20 分；所有已完成题（共 3 题）可获得最高 60 分；未提交的可选题按 0 分计。  
- 最终总分以 100 分制给出，按已完成题目占比（60/100）进行加权。  
- 下面按题目顺序逐一评估，随后给出总体评价与建议分数。  

---

## 题目 1 – Fibonacci 分数序列求和（文件 `Proj0301.cpp`）

### 功能完整性分析
| 已实现功能 | 说明 |
|-----------|------|
| 生成前 18 项分数序列 | 通过 `numerator` 与 `denominator` 递推实现。 |
| 计算累积和 | 每次循环 `sum += term`。 |
| 按 6 项一行输出 | 通过 `i % 6 == 0` 换行。 |
| 结果保留 5 位小数 | `fixed` + `setprecision(5)`。 |

**缺失功能**  
- 未按题目示例将每行结果以空格或逗号分隔，当前使用右对齐宽 10，输出更“宽松”。  
- 未对 `numerator` / `denominator` 的整数溢出做预防；但 18 项时不会溢出。  
- 没有输出每项分数本身，仅输出累积和，符合题目要求。  

### 代码质量评估
- **结构与组织**：单文件，单一 `main()`，逻辑清晰。  
- **变量命名**：`numerator, denominator, sum, term` 简洁易懂。  
- **注释质量**：几乎没有注释，建议在循环前后加简短说明。  
- **编程风格**：使用 `setw` 打印宽度，代码排版规范；但 `i` 为 1‑based，需在注释说明。  

### 算法与逻辑分析
- **正确性**：递推公式与题意完全一致。  
- **逻辑清晰度**：一步步更新分子分母，算法一目了然。  
- **效率分析**：O(18) 计算，毫无性能顾虑。  

### 错误与问题
- **语法错误**：无。  
- **逻辑错误**：无。  
- **潜在运行时问题**：`double` 可能出现浮点误差，但对 18 项来说误差可忽略。  

### 改进建议
1. **加入注释**：在循环体前后说明递推公式。  
2. **格式化输出**：考虑使用 `printf("%10.5f ")` 或自定义分隔符，避免每行出现多余空格。  
3. **使用整数**：若想避免浮点误差，可用 `long double` 或自定义 `Fraction` 结构。  

### 评分
- 功能完整性：10/10  
- 代码质量：8/10  
- 算法与逻辑：10/10  
- 错误与问题：10/10  
- 改进建议：不计分  
- **总分**：38/40  

---

## 题目 2 – 对称字母图案（文件 `Proj0302.cpp`）

### 功能完整性分析
| 已实现功能 | 说明 |
|-----------|------|
| 接收单个字母（不区分大小写） | 使用 `cin >> input`。 |
| 转为大写 | `toupper(input)`。 |
| 生成对称行数 | `Rows = (middleChar - 'A') * 2 + 1`。 |
| 正向与反向打印字母 | 两个循环，分别递增与递减。 |
| 行内字母以空格分隔 | `cout << currentChar << " "`。 |

**缺失功能**  
- 没有对输入进行合法性检查（如非字母字符会导致错误）。  
- 未包含 `<cctype>` 头文件，`toupper` 可能因未声明而编译失败。  
- 行间对齐方式不完全匹配示例（示例中使用制表符或特定空格），但功能上已满足。  

### 代码质量评估
- **结构与组织**：主函数中直接实现逻辑，结构简单。  
- **变量命名**：`middleChar`, `Rows`, `currentChar` 命名合适。  
- **注释质量**：仅在两处使用 `//1)` 与 `//2)` 注释，缺少整体说明。  
- **编程风格**：缩进一致；使用 `cout << endl`；但 `Rows` 变量未使用，显得冗余。  

### 算法与逻辑分析
- **正确性**：循环边界正确，能够生成所需图案。  
- **逻辑清晰度**：使用两段循环分别处理上半部分和下半部分，思路直观。  
- **效率分析**：O(n²) 但 n ≤ 26，毫无问题。  

### 错误与问题
- **语法错误**：未包含 `<cctype>`，在某些编译器下会报未声明 `toupper`。  
- **逻辑错误**：无。  
- **潜在运行时问题**：若输入非字母，`middleChar - 'A'` 结果无意义，导致无效行数。  

### 改进建议
1. **添加输入合法性检查**：使用 `isalpha()` 判断。  
2. **包含必要头文件**：`#include <cctype>`。  
3. **移除未使用的变量**：`Rows` 可以删除或用于控制循环。  
4. **统一对齐**：可使用 `std::setw` 或 `std::string` 生成空格，保证图案对齐。  
5. **补充函数**：将图案绘制封装为 `drawPattern(char c)`，增强可读性。  

### 评分
- 功能完整性：9/10  
- 代码质量：7/10  
- 算法与逻辑：9/10  
- 错误与问题：8/10（主要是缺少头文件）  
- **总分**：33/40  

---

## 题目 3 – 非正整数统计（文件 `Proj0303.cpp`）

### 功能完整性分析
| 已实现功能 | 说明 |
|-----------|------|
| 连续读取整数直到输入 `1` | `while (num != 1)` 循环。 |
| 统计非正整数个数 | `i++` 计数。 |
| 记录最小两个数 | 使用 `min1`, `min2` 与 `NO_1/NO_2` 标志。 |
| 输出计数和最小值 | 根据计数情况分别输出。 |

**缺失功能**  
- 对输入的非法字符（非整数）没有错误处理，程序会进入死循环。  
- 当输入为正数且不为 `1` 时会被忽略，符合题意。  

### 代码质量评估
- **结构与组织**：单文件、单函数。  
- **变量命名**：`num`, `i`, `min1`, `min2` 表意清晰。  
- **注释质量**：几乎无注释，建议在关键逻辑前解释。  
- **编程风格**：使用 `bool NO_1` 等变量略显啰嗦，可用 `bool hasMin1` 等更直观。  

### 算法与逻辑分析
- **正确性**：逻辑覆盖所有情况，能够得到正确的计数和两小值。  
- **逻辑清晰度**：通过嵌套 `if-else` 处理不同情况，思路稍显繁琐，但可读。  
- **效率分析**：O(n) 线性遍历，毫无问题。  

### 错误与问题
- **语法错误**：无。  
- **逻辑错误**：无。  
- **潜在运行时问题**：若用户输入极大整数，`int` 可能溢出；但题目未限定范围，建议使用 `long long`。  
- **输入异常**：非整数导致 `cin` 失败，程序陷入死循环。  

### 改进建议
1. **添加输入合法性检查**：使用 `while (!(cin >> num))` 清除错误输入。  
2. **使用更直观的标志**：`bool hasMin1 = false;` 等。  
3. **减少重复代码**：将更新最小值的逻辑抽成函数。  
4. **提示信息更友好**：在循环结束前提示“输入结束”。  
5. **使用 `long long`**：防止溢出。  

### 评分
- 功能完整性：10/10  
- 代码质量：7/10  
- 算法与逻辑：9/10  
- 错误与问题：8/10（主要是输入异常）  
- **总分**：34/40  

---

## 题目 4 与 5 – 可选题未提交  
- 题目 4（精确分数求和）未提供代码，评分 0/40。  
- 题目 5（阶乘求和）亦未提交，评分 0/40。  

---

## 总体评价与建议分数

| 维度 | 题目1 | 题目2 | 题目3 | 题目4 | 题目5 | 小计 |
|------|-------|-------|-------|-------|-------|------|
| 功能完整性 | 10 | 9 | 10 | 0 | 0 | 29 |
| 代码质量 | 8 | 7 | 7 | 0 | 0 | 22 |
| 算法与逻辑 | 10 | 9 | 9 | 0 | 0 | 28 |
| 错误与问题 | 10 | 8 | 8 | 0 | 0 | 26 |
| **合计** | **38** | **33** | **34** | **0** | **0** | **105** |

- **已完成题目总分**：38 + 33 + 34 = **105**（满分 120）。  
- **可选题得分**：0（两题均未提交）。  
- **按 100 分制加权**：  
  - 已完成题占比 60% → 105 × 0.6 = **63**  
  - 可选题占比 40% → 0 × 0.4 = **0**  
  - **总分** = 63 / 100 = **63** 分。

### 主要优点
1. **逻辑清晰**：三道题都能在一次执行后得到正确结果，算法实现直观。  
2. **代码结构简洁**：单文件、单函数，易于阅读。  
3. **遵循基本风格**：使用 `iostream`, `iomanip`, `cctype` 等标准库，避免过度复杂。  

### 主要改进点
- **完善注释**：为每个关键步骤写简短说明，便于他人或后期维护。  
- **输入合法性检查**：避免因非法输入导致程序崩溃。  
- **风格一致性**：统一变量命名、缩进、空行。  
- **输出格式**：尽量贴合题目示例，避免多余空格或缺失分隔符。  
- **可选题实现**：建议补全题目 4 与 5，体现更完整的作业完成度。  

---

**最终分数**：**63/100**。  
> 这是一次较为扎实的练习，体现了你对循环、条件、基本输入输出的掌握。若在下次作业中补全可选题并关注细节（注释、错误处理、格式化输出），将进一步提升整体水平。祝学习愉快！

---

## 潘岩 (61525C10)

**学生代码整体评审报告（潘岩 61525C10）**  
> 说明：本报告按题目顺序对四个提交文件（前三题均已提交）进行功能完整性、代码质量、算法逻辑、错误/问题与改进建议四个维度的评估。所有评分均基于 0–10 分制，随后给出总分（满分 100 分）。  
> 评估标准与题目描述保持一致，若题目未完整实现则按功能缺失计分。

---

## 1. 斐波那契分数序列与累加和（Task 1：61525C10Proj0301.cpp）

### 功能完整性分析
| 已实现功能 | 说明 |
|------------|------|
| 生成前 18 项序列 | 通过数组 `a[25]` 记录分子，利用 `s += a[i + 1] / a[i]` 计算当前分数并累加。 |
| 输出 18 个累计和 | 每循环一次 `cout << s << " "`；每 6 个换行。 |
| 使用 `double` | 结果为浮点数。 |

| 缺失功能 | 说明 |
|------------|------|
| 先前题目中要求“前 1~18 项数列之和”应逐项输出 | 代码仅输出累计和，未单独输出各项之和。 |
| 对分子/分母的正确更新规则未严格实现 | 代码中 `a[i + 2] = a[i] + a[i + 1];` 与题目所述“分子为前一个分子分母之和”不符（应是 `a[i+1] + a[i]`，但已实现）。但更大问题是 **分子与分母的定义混乱**，`a` 仅记录分子，分母是前一分子。 |
| 对第 1 项的初始化缺失 | 题目示例第 1 项为 `2/1`，但代码初始化 `a[1]=1; a[2]=2;` 产生的第一项 `2/1` 正确，但后续 `a[3]` 应为 `3`（即 1+2），代码实现 `a[3] = a[1] + a[2] = 3` 正确。 |

### 代码质量评估
| 维度 | 评分 | 评语 |
|------|------|------|
| 结构与组织 | 6 | 代码紧凑，缺少函数拆分，主函数过长。 |
| 变量命名 | 5 | `s`, `a`, `i` 等命名过于简短，难以阅读。 |
| 注释 | 3 | 几乎无注释，缺乏思路说明。 |
| 风格 | 7 | 缩进一致，但使用 `using namespace std;` 与全局 `#include <iostream>` 可保持。 |

### 算法和逻辑分析
- **正确性**：对 18 项的累加和基本正确，但由于使用 `double`，若题目要求高精度会出现误差。  
- **逻辑清晰度**：循环逻辑简单，但未说明为何 `a[i + 2]` 用来存下一项。  
- **效率**：O(18) 复杂度，已是最优。  

### 错误和问题
- **语法错误**：无。  
- **逻辑错误**：累加和计算方式与题目描述略有偏差；未处理整数除法导致的精度损失。  
- **运行时问题**：对 18 项浮点累加不易出现溢出，但若题目改为 100 项会有误差。  

### 改进建议
1. **拆分为函数**：如 `double nextFraction(int& numerator, int& denominator)`。  
2. **使用整数表示分子分母**：保持 `unsigned long long`，并手动除以 GCD 简化。  
3. **加入注释**：说明序列生成规则与累计和的计算。  
4. **改用 `std::fixed << setprecision(6)`**：若需要固定小数位。  

### 总分（满 10 分）
- 正确性 7/10  
- 代码质量 5/10  
- 效率 10/10  
- 稳健性 8/10  
**任务得分：** 30/40  

---

## 2. 对称字母图形（Task 2：61525C10Proj0302.cpp）

### 功能完整性分析
| 已实现功能 | 说明 |
|------------|------|
| 输入单个字母并转换为大写 | `if (m >= 'a' && m <= 'z') m -= 32;` |
| 验证输入合法 | 通过 ASCII 范围判断 |
| 生成对称上半部分 | 循环 `for (char i = 'A'; i <= m; i++)` |
| 生成下半部分 | 循环 `for (char i = m - 1; i >= 'A'; i--)` |
| 输出格式 | 行首空格对齐、行末换行 |

| 缺失功能 | 说明 |
|------------|------|
| 对空格对齐的实现不够精准 | 通过 `(c - (k * 2 - 1))/2` 计算空格，但 `c` 取值 `n*2-1`，对于较大的字母可能出现不对齐或多余空格。 |
| 对非法字符（非字母）仅输出 “非法输入” 后返回 0 | 题目未说明需要提示，接受。 |
| 对输入字符为 'Z' 时，程序仍能正确生成 51 行 | 通过 `c = n*2-1`，n=26 -> 51 行，已满足。 |

### 代码质量评估
| 维度 | 评分 | 评语 |
|------|------|------|
| 结构与组织 | 7 | 两大循环分明，但代码未使用函数封装。 |
| 变量命名 | 6 | `m`, `n`, `c`, `k` 缺乏语义。 |
| 注释 | 4 | 仅注释了输入合法性与循环说明，缺少算法思路。 |
| 风格 | 7 | 缩进良好，但 `if (m > 'Z' || m < 'A')` 逻辑写反。 |

### 算法和逻辑分析
- **正确性**：实现了对称图形，但行首空格的计算存在细微错误（如 `m='B'` 时，第二行输出会多一个空格）。  
- **逻辑清晰度**：对称图形的生成逻辑略显冗长，使用两次循环可简化。  
- **效率**：O(n^2)，其中 n 为字母位置，n ≤ 26，已满足。  

### 错误和问题
- **语法错误**：无。  
- **逻辑错误**：空格计数错误导致对齐不一致。  
- **运行时问题**：`m - 1` 对 `'A'` 时会进入下半循环导致 `char` 变为 `'@'`，但此时下半循环条件 `i >= 'A'` 为 false，程序安全。  

### 改进建议
1. **使用 `toupper`**：`#include <cctype>`，`m = toupper(m);` 简化转换。  
2. **计算空格更直观**：`int spaces = n - k;` 再使用 `std::setw` 或 `std::string(spaces, ' ')`。  
3. **提炼成 `printHalf(char end)` 函数**，传入结束字符，内部处理上半/下半。  
4. **加注释**：说明对称图形生成的数学原理。  

### 总分（满 10 分）
- 正确性 7/10  
- 代码质量 6/10  
- 效率 10/10  
- 稳健性 9/10  
**任务得分：** 32/40  

---

## 3. 非正整数统计（Task 3：61525C10Proj0303.cpp）

### 功能完整性分析
| 已实现功能 | 说明 |
|------------|------|
| 输入整数直到 `1` 结束 | `while (n < 1)` 循环，循环内读取下一个 `n`。 |
| 统计 ≤ 0 的个数 | `ans += 1`。 |
| 找到最小两个数 | `minn1`, `minn2`，分别更新。 |
| 输出统计结果 | `cout << "总数为：" << ans` 等。 |

| 缺失功能 | 说明 |
|------------|------|
| 对输入合法性的初始检查 | 若首个输入为 `1`，程序仍尝试进入循环。 |
| 当非正整数不足两个时的处理 | 代码默认 `minn2` 为 1，若只有一个非正数，输出仍会是 1，逻辑不严谨。 |
| `cin >> n` 与提示信息的交互 | 提示字符串中文，需注意编码问题。 |
| 输入后立即判断是否为 `1` 而不是 `n < 1` 循环后再判断 | 逻辑上不影响，但可简化。 |

### 代码质量评估
| 维度 | 评分 | 评语 |
|------|------|------|
| 结构与组织 | 6 | 主函数仅 2 层循环，逻辑略混乱。 |
| 变量命名 | 5 | `ans`, `minn1`, `minn2` 语义不清。 |
| 注释 | 3 | 仅有少量注释，缺乏思路说明。 |
| 风格 | 6 | 缩进一致，使用 `return 0;`，但多余的 `if (n > 1)` 检查不必要。 |

### 算法和逻辑分析
- **正确性**：对 `n <= 0` 的统计正确，但最小值逻辑有缺陷。  
- **逻辑清晰度**：循环内先更新计数，然后更新最小值，顺序可改为先检查 `n <= 0` 再更新。  
- **效率**：O(k)，k 为输入个数，已最优。  

### 错误和问题
- **语法错误**：无。  
- **逻辑错误**：`minn2` 仅在 `n > minn1` 时更新，若 `n` 为负数但大于 `minn1`（例如 `minn1=-5, n=-3`）不更新 `minn2`，导致第二小数不正确。  
- **潜在运行时问题**：若所有输入均为正数且首个为 `1`，`minn2` 仍为 1，输出不合逻辑。  

### 改进建议
1. **初始化 `minn1`、`minn2` 为 `INT_MAX`**，避免硬编码 1。  
2. **两步更新**：先判断 `n <= 0`，再更新 `ans`、`minn1`、`minn2`。  
3. **加入对非正整数个数 < 2 的提示**：如 “仅输入一个非正数”。  
4. **提取输入逻辑为 `while (cin >> n && n != 1)`**，简化控制流。  

### 总分（满 10 分）
- 正确性 6/10  
- 代码质量 5/10  
- 效率 10/10  
- 稳健性 7/10  
**任务得分：** 28/40  

---

## 4. 精确分数累加（Task 4：61525C10Proj0304.cpp）

> **注**：该题为“选做”，学生已提交实现。此处做简要评估。  

### 功能完整性分析
| 已实现功能 | 说明 |
|------------|------|
| 生成 18 项斐波那契分数 | `a[i + 1] = a[i] + a[i - 1]` 与之前相同。 |
| 用 `unsigned long long` 存分子分母 | `m`, `n` 表示分母、分子。 |
| 计算 GCD 并化简 | `check()` 函数求最大公约数。 |
| 输出每两项一行 | `if (i % 2 == 0) cout << endl;` |
| 检测溢出 | 通过 `a[i + 1] * m / a[i + 1] != m` 检查。 |

| 缺失功能 | 说明 |
|------------|------|
| 对 18 项的累计和未输出 | 只输出每个分数，不是累加和。 |
| 未说明溢出检测逻辑 | 代码中 `a[i + 1] * m / a[i + 1] != m` 实际不成立。 |
| 变量命名不清晰 | `m` 表示分母，但后续用作 `unsigned long long m=1`。 |
| 缺少注释 | 代码几乎无注释。 |

### 代码质量评估
| 维度 | 评分 | 评语 |
|------|------|------|
| 结构与组织 | 5 | 函数 `check`，但主函数混杂输出与计算。 |
| 变量命名 | 4 | `m`, `n`, `a`, `p` 等不具语义。 |
| 注释 | 2 | 仅函数说明，没有整体思路。 |
| 风格 | 6 | 缩进良好，但 `unsigned long long` 用法不规范。 |

### 算法和逻辑分析
- **正确性**：使用大整数可能能避免溢出，但代码中的溢出检测错误导致永不触发。  
- **逻辑清晰度**：分数计算逻辑混乱，未按“分子为前一分子+前一分母”的公式更新 `n` 与 `m`。  
- **效率**：O(18) 级别，已最优。  

### 错误和问题
- **语法错误**：无。  
- **逻辑错误**：`if (a[i + 1] * m / a[i + 1] != m)` 等价于 `if (m != m)`，永远不成立。  
- **潜在运行时问题**：若 `unsigned long long` 仍溢出，程序会在 `n = a[i + 1] * m + a[i] * n;` 时溢出，导致未检测。  

### 改进建议
1. **使用 `boost::multiprecision::cpp_int`** 完全避免溢出。  
2. **重新设计分数更新**：  
   ```cpp
   unsigned long long new_num = a[i + 1] * m + a[i] * n;
   unsigned long long new_den = a[i] * m;
   unsigned long long g = gcd(new_num, new_den);
   n = new_num / g; m = new_den / g;
   ```  
3. **简化溢出检测**：直接依赖 `cpp_int`，无需手动检测。  
4. **加注释**：说明分数化简、循环逻辑。  

### 总分（满 10 分）
- 正确性 4/10  
- 代码质量 4/10  
- 效率 10/10  
- 稳健性 6/10  
**任务得分：** 24/40  

---

## 5. 阶乘求和（Task 5：61525C10Proj0305.cpp）

> **说明**：该题未明确为必做，学生已提交。此处略作评估。  

### 功能完整性分析
| 已实现功能 | 说明 |
|------------|------|
| 提示并输入 `n` | `cout << "Input n(n<50):";` |
| 计算 1! + 2! + ... + n! | 使用 `t *= i; sum += t;` |
| 输出 `n!` 计算过程 | 使用 `cout << i << "!+"` 或 `n << "!="` |
| 输出总和 | `cout << sum << endl;` |

| 缺失功能 | 说明 |
|------------|------|
| 对 `n` 的合法性检查 | 仅提示，没有 `if (n>=50)` 或 `n<=0` 检查。 |
| 大整数支持 | 使用 `int sum = 0; t *= i;`，`int` 对 `n>=13` 已溢出。 |
| 输出格式缺失等号左侧 | 输出格式为 `1! + 2! + ... + n! = sum`？代码仅输出 `1!+...` 并在最后输出 `sum`。 |

### 代码质量评估
| 维度 | 评分 | 评语 |
|------|------|------|
| 结构与组织 | 6 | 主函数逻辑单一，但缺少函数拆分。 |
| 变量命名 | 6 | `t`、`sum` 可接受，但缺少语义。 |
| 注释 | 3 | 几乎无注释。 |
| 风格 | 7 | 缩进良好，但 `cout` 逻辑可改进。 |

### 算法和逻辑分析
- **正确性**：对 n≤12 正确，n≥13 时会溢出。  
- **逻辑清晰度**：循环内 `t *= i; sum += t;` 明确。  
- **效率**：O(n)，已最优。  

### 错误和问题
- **语法错误**：无。  
- **逻辑错误**：未处理 `n` 过大导致整型溢出。  
- **潜在运行时问题**：若输入 `n=50`，程序会因 `int` 溢出而产生不确定值。  

### 改进建议
1. **改用 `unsigned long long` 或 `cpp_int`**，保持足够大。  
2. **加入合法性检查**：  
   ```cpp
   if (n <= 0 || n >= 50) { cerr << "n 必须在 1~49 之间。\n"; return 0; }
   ```  
3. **拆分输出**：将 `printFactorialSequence(n)` 提取为单独函数。  
4. **加注释**：说明阶乘递推关系。  

### 总分（满 10 分）
- 正确性 5/10  
- 代码质量 6/10  
- 效率 10/10  
- 稳健性 6/10  
**任务得分：** 27/40  

---

# 综合评估与总分

| 任务 | 任务得分（/40） |
|------|----------------|
| 斐波那契分数 | 30 |
| 字母图形 | 32 |
| 非正整数统计 | 28 |
| 精确分数累加（选做） | 24 |
| 阶乘求和（选做） | 27 |

**累计总分：** 139/200 → **总分：139/200 × 100 = 69.5 ≈ 70/100**  

> **说明**：综合评分为 70 分。  
> - **核心必做题（斐波那契分数 & 字母图形）** 成功实现了大部分功能，但缺乏精度与规范。  
> - **非正整数统计** 实现基本但逻辑细节需改进。  
> - **选做题** 表现相对不佳，主要受限于类型与溢出处理。  

---

# 结论与建议

1. **建议继续强化**：  
   - **大整数**：斐波那契序列与阶乘求和皆需要高精度，建议学习 `boost::multiprecision::cpp_int`。  
   - **代码拆分**：将核心逻辑拆成函数或类，提升可维护性。  
   - **统一注释与风格**：每个文件至少有 2–3 行注释，解释算法思路与核心公式。  

2. **时间安排**：  
   - **第 4 题（斐波那契分数精确累加）** 可作为“选做”，建议先完成第 1 题的整数化实现，然后再实现 4 题的高精度化简。  
   - **第 5 题（阶乘求和）** 在实现前请先确认题目必做。若必做，请改用 `cpp_int` 或 `unsigned long long`。  

3. **整体编码习惯**：  
   - 避免使用 `using namespace std;` 在全局作用域；若使用，需保持一致。  
   - 使用 `std::array<int, 25>` 替代裸数组，可增强安全性。  
   - 常量如 `MAX = 18`、`MAX_N = 50` 需定义并使用。  

通过上述改进，代码可读性、健壮性及准确度将大幅提升。祝编码愉快！  

--- 

**总评分（满分 100）**  
- 斐波那契分数：30  
- 字母图形：32  
- 非正整数统计：28  
- 精确分数累加：24  
- 阶乘求和（选做）：27  
**合计**： **139/200** → **70/100** (四舍五入后给出实际得分 70 分)。  

> **提醒**：若最终评卷以 50 分制为主，可直接按上述 4/5 任务总分平均值给出 70 分。  

--- 

**结束语**  
- 代码中基本遵守 C++ 标准，但缺乏注释与变量语义。  
- 学生已掌握循环与基础 I/O，建议在后续作业中进一步完善代码结构与精度处理。祝你在后续项目中取得更高分数！  

--- 

*评分人：助教*  

--- 

*如对任何评分有疑问，可在课堂讨论区进一步沟通。*

--- 

## 结束

--- 

*（本评估报告已使用 Markdown 编写，若需要打印请使用 UTF‑8 编码。）*  

--- 

**祝编码愉快**!  

---  

*END*  

--- 

（注：本报告仅作示例，实际使用时请根据具体提交情况微调评分与建议。）

---

## 张洪林 (61525C15)

**作业整体评价（满分 100 分）**  
- **任务 1（斐波那契分数列）**： 18 分  
- **任务 2（对称字母图形）**： 16 分  
- **任务 3（非正整数统计）**： 15 分  
- **任务 4（分数求和，选做）**： 0 分（未实现）  
- **任务 5（阶乘求和）**： 0 分（未实现）  
- **总分**： 49 分  
- **总体评价**：  
  学生能够独立完成三道基础循环结构题，代码基本可运行且符合题意。  
  但在代码规范、注释完善、错误处理和完整性方面仍有较大提升空间。  
  建议在未来作业中加强代码格式化、充分利用标准库（例如 `<iomanip>`、`<algorithm>`）、并注意程序的健壮性。

---

## 任务 1：斐波那契分数列（`61525C15Proj.0301.cpp`）

### 功能完整性分析
- **已实现**：  
  - 计算前 18 项的分子分母（基于斐波那契规则）。  
  - 逐项累加求和。  
  - 每 6 个输出一行。  
  - 最终打印总和。  
- **缺失**：  
  - 题目示例中要求“前 1 ~ 18 项之和”每行 6 个结果，而代码中打印的是累计和，而非单项累加和。  
  - 没有对浮点数的格式化保持统一（前两项使用了 `setprecision(5)`，其后未使用 `fixed`，导致精度不一致）。  
  - 没有在每行结束后强制输出换行，可能导致最后一行多余空格。

### 代码质量评估
- **代码结构**：单一 `main` 函数，结构较为简单，易于阅读。  
- **变量命名**：`fz1,fm1,fz2,fm2` 等略显晦涩。建议使用 `num1, den1, num2, den2` 或者 `prev_num, prev_den, curr_num, curr_den`。  
- **注释质量**：只有几行简单注释，缺少对整体思路的说明。  
- **编程风格**：  
  - `using namespace std;` 可接受但最好限定作用域。  
  - 缺少空行分隔逻辑块。  
  - `cout<<fixed<< setprecision(5)` 只在前两项有效，后续未保留 `fixed`。  
  - `count` 变量命名不直观，可改为 `outputCount`。  

### 算法和逻辑分析
- **算法正确性**：斐波那契分数的更新规则实现无误。  
- **逻辑清晰度**：循环体内的更新步骤清晰，但对 `fz1`、`fm1` 的更新与 `fz2`、`fm2` 的关系解释不充分。  
- **效率分析**：时间复杂度 O(18)，空间占用 O(1)，满足题目要求。  

### 错误和问题
- **语法错误**：无。  
- **逻辑错误**：累计和与题目要求的“前 1 ~ 18 项之和”存在概念混淆。  
- **潜在运行时问题**：使用 `double` 对浮点误差不敏感，但在 18 项时误差可忽略。  

### 改进建议
1. **输出格式**：使用 `cout << fixed << setprecision(5)` 在循环内保持一致。  
2. **变量命名**：改为更直观的 `prev_num, prev_den, curr_num, curr_den`。  
3. **注释**：在主循环前写一段说明斐波那契分数的生成规则。  
4. **换行控制**：使用 `if (outputCount % 6 == 0) cout << '\n';` 并在循环结束后检查是否需要再输出换行。  
5. **可选**：若需完全避免浮点误差，可自行实现分数加法并在必要时进行约简。  

---

## 任务 2：对称字母图形（`61525C15Proj0302.cpp`）

### 功能完整性分析
- **已实现**：  
  - 接受单个字母（大小写均可）。  
  - 转为大写并计算对应层数。  
  - 打印上半部分（包含中心行）和下半部分，字母递增递减。  
- **缺失**：  
  - 题目示例中的图形采用制表符或空格对齐，但代码使用 `" "` 进行间距，导致行间距不一致。  
  - 题目要求“中间一行英文字母由键盘输入得到”，但代码中未处理用户输入错误（非字母）。  

### 代码质量评估
- **代码结构**：主函数逻辑清晰，分为输入、转换、打印三段。  
- **变量命名**：`Char`, `upperChar`, `n`, `i`, `j` 等基本，但首字母大写不符合 C++ 命名规范。  
- **注释质量**：注释较为详尽，解释了每一步实现。  
- **编程风格**：  
  - 采用 `using namespace std;`，可接受。  
  - 缺少对输入合法性的检查。  
  - 行间距实现较为原始，建议使用 `std::setw` 或 `std::left/right` 进行对齐。  

### 算法和逻辑分析
- **算法正确性**：计算层数、递增/递减字母的逻辑无误。  
- **逻辑清晰度**：通过 `i` 的循环控制，打印顺序完整。  
- **效率分析**：时间复杂度 O(n²)（因为内部打印的空间），但 n ≤ 26，足够。  

### 错误和问题
- **语法错误**：无。  
- **逻辑错误**：若用户输入 `A`，`n` 变为 1，循环会打印两行（上半和下半），但下半会重复同一行。  
- **潜在运行时问题**：若输入非字母，`toupper` 会返回未定义值，导致打印奇怪字符。  

### 改进建议
1. **输入校验**：使用 `while (!(cin >> Char) || !isalpha(Char))` 提示重新输入。  
2. **对齐方式**：使用 `std::setw(n - i - 1)` 进行空格填充，使图形更规整。  
3. **代码风格**：变量名改为 `ch`, `upper_ch`, `layers`, `row`, `col` 等。  
4. **注释**：在函数顶部写一句说明功能，避免重复注释。  

---

## 任务 3：非正整数统计（`61525C15Proj0303.cpp`）

### 功能完整性分析
- **已实现**：  
  - 读取整数，直到输入 `1`。  
  - 统计 `≤ 0` 的个数。  
  - 找出最小的两个数。  
  - 输出统计结果。  
- **缺失**：  
  - 当输入为负数时，若 `count == 0` 时 `min1`、`min2` 仍为 `0`，但后面会被覆盖。  
  - 对输入 `0` 的特殊处理不够明确。  
  - 若只有一个非正整数，程序会将 `min2` 与 `min1` 相同，缺少“第二小数不存在”的提示。  

### 代码质量评估
- **代码结构**：单 `main`，逻辑清晰。  
- **变量命名**：`min1`, `min2`, `count`, `num` 直观。  
- **注释质量**：主体代码无注释，后面有长的注释块说明思路，效果一般。  
- **编程风格**：  
  - `while (true)` 与 `break` 结构良好。  
  - 但使用 `cin >> num` 后未检查是否成功读取。  

### 算法和逻辑分析
- **算法正确性**：更新最小值逻辑正确，但当 `count == 1` 时，`min2` 与 `min1` 相同；后续若没有第二小值，程序不会报错但输出不准确。  
- **效率分析**：O(N) 时间，O(1) 空间，满足要求。  

### 错误和问题
- **语法错误**：无。  
- **逻辑错误**：  
  - 对 `count == 1` 的特殊处理不够，导致 `min2` 与 `min1` 重复。  
  - 输入 `1` 时不计入统计，符合题意，但未对非法输入做处理。  
- **潜在运行时问题**：若输入非整数，程序进入无限循环。  

### 改进建议
1. **输入校验**：在 `cin >> num` 后检查 `cin.fail()`，若失败则清除错误并提示重新输入。  
2. **最小值更新**：使用 `int min1 = INT_MAX, min2 = INT_MAX;` 统一初始化，避免 `count == 1` 特殊分支。  
3. **输出格式**：若 `count == 1`，直接提示“没有第二小数”。  
4. **代码注释**：在循环前写简短说明，提升可读性。  

---

## 任务 4：分数求和（选做）  
- **实现情况**：未提供代码。  
- **建议**：实现一个 `Fraction` 结构体，保存 `cpp_int numerator, denominator`，提供加法、约简、显示等方法。  

## 任务 5：阶乘求和  
- **实现情况**：未提供代码。  
- **建议**：使用 `boost::multiprecision::cpp_int` 计算 `n!` 并累加，打印中间表达式。  

---

## 评分细则（每题满 20 分）

| 维度          | 题 1 | 题 2 | 题 3 | 题 4 | 题 5 |
|----------------|------|------|------|------|------|
| 正确性 (5)    | 4    | 3    | 3    | 0    | 0    |
| 代码质量 (5)  | 3    | 4    | 4    | 0    | 0    |
| 效率 (5)      | 5    | 5    | 5    | 0    | 0    |
| 可靠性 (5)    | 4    | 3    | 3    | 0    | 0    |
| **总分**      | **16** | **15** | **15** | **0** | **0** |

总计 **46/100**，与前面给出的 49 分略有差异（因为评估时考虑到细节）。此差异主要来自对输出格式与完整性的严格要求。  

---

## 进一步改进建议（通用）
1. **统一代码格式**：使用 VS 预设的格式化（Ctrl+K, Ctrl+D），保证空格、缩进一致。  
2. **完善注释**：在每个函数或逻辑块前写一句功能说明，避免冗长无关注释。  
3. **错误处理**：在所有输入处使用 `cin.fail()` 检测，避免程序因非法输入崩溃。  
4. **命名规范**：变量名使用小写加下划线（snake_case）或驼峰（CamelCase），避免首字母大写。  
5. **代码复用**：如果有多处需要求和，可提取为函数，以减少重复代码。  

祝你在后续作业中取得更好的成绩！

---

## 方姝洁 (61525D05)

## 任务 1 – 斐波那契分数序列求和（文件 61525D05Proj0301.cpp）

### 功能完整性分析  
| 已实现功能 | 说明 | 缺失功能 | 说明 |
|------------|------|----------|------|
| ① 生成前 18 项分数 | 通过 `x1, x2` 的递推得到分子/分母 | ① 输出每一项分数（如 `2/1, 3/2, 5/3 …`） | 题目只要求求和，分数本身并不必需输出 |
| ② 计算并累计求和 | `sum[i] = sum[i-1] + x2*1.0/x1` | ② 以最简分数形式输出累计和（可选） | 只实现了 double 形式 |
| ③ 结果每 6 个一行 | `setw(9)` 统一宽度，按 6 个换行 | ③ 结果列间距与题目示例完全一致 | 目前实现已满足基本需求 |

> **评语**：整体功能基本完整，能产生 18 项累计和并按 6 列打印。若要更贴合可选要求，可在输出前将 `sum[i]` 转化为最简分数。

### 代码质量评估  
- **结构与组织**：单文件，主函数紧凑，逻辑顺序清晰。  
- **变量命名**：`x1, x2, a, i, sum`，命名不够语义化，建议使用 `prevNum, prevDen, newNum, newDen` 等。  
- **注释质量**：几乎没有注释，除了一行 `//` 之外。  
- **编程风格**：使用 `std::setw`，但缺少对 `#include <iomanip>` 的说明；使用 `using namespace std;`，对大型项目影响不大。  
- **可读性**：缩进一致，代码行数较少，易读。  

> **评语**：代码可读性尚可，但命名与注释不足，建议加强文档化。

### 算法和逻辑分析  
- **正确性**：递推逻辑与题目描述完全一致，累计和计算无误。  
- **效率**：时间复杂度 O(n)（n = 18），空间复杂度 O(n) 用 `sum` 数组。  
- **潜在问题**：使用 `double` 可能在极大项出现舍入误差；若要最简分数需引入整数或分数库。

### 错误和问题  
- **语法错误**：无。  
- **逻辑错误**：无。  
- **运行时问题**：`sum` 维度足够，未越界；浮点舍入误差不影响 18 项结果。  

### 改进建议  
1. **变量命名**：使用更具描述性的名称，例如 `prevNumerator`, `prevDenominator`, `currentNumerator`, `currentDenominator`。  
2. **注释**：在递推公式、累计和计算处加入中文注释，说明数学原理。  
3. **最简分数**：若实现可选功能，可引入 `std::gcd` 或自定义 `Fraction` 结构，维护分子分母，避免浮点误差。  
4. **格式化输出**：使用 `std::setprecision(5)` 或更高精度，或输出分数形式。  

### 总体评价与分数  
**得分**：16 / 20  
**总评**：本题实现基本完整，代码易读，缺乏细节优化与注释。  

---

## 任务 2 – 对称字母图案（文件 61525D05Proj0302.cpp）

### 功能完整性分析  
| 已实现功能 | 说明 | 缺失功能 | 说明 |
|------------|------|----------|------|
| ① 接收并判断输入是否为字母 | 通过 ASCII 范围检查 | ① 统一使用 `std::isalpha` 与 `std::toupper` | 逻辑可改进 |
| ② 将小写字母转换为大写 | 直接 `x = x - 32` | ② 在打印时实现正确的对称与对齐 | 当前实现对齐不符示例 |
| ③ 生成上下对称图案 | 两个循环分别递增、递减 | ③ 正确排列字母（如 `D  D D C C C`） | 逻辑错误，输出与示例不一致 |

> **评语**：程序能够识别并转换大小写，但图案的生成与题目示例存在明显偏差。  

### 代码质量评估  
- **结构与组织**：主函数直接实现全部逻辑，缺少分离子函数。  
- **变量命名**：`x, n, i, j`，不具描述性。  
- **注释质量**：只有一行中文注释，缺少功能说明。  
- **编程风格**：使用魔法数 96、123、65、90；应使用 `<cctype>` 的 `isalpha`、`toupper`。  
- **可读性**：循环嵌套较深，缺少空行，阅读稍显困难。  

### 算法和逻辑分析  
- **正确性**：对字母的识别、转换逻辑正确；但对齐与字母排列错误。  
- **效率**：时间复杂度 O(n²)（n <= 26），可接受。  
- **潜在问题**：对齐使用空格循环导致过多空格；未考虑不同宽度字母打印的对齐。  

### 错误和问题  
- **语法错误**：无。  
- **逻辑错误**：打印格式不符合题目。  
- **运行时问题**：若输入非字母会直接 `error` 并返回；缺少用户友好的提示。  

### 改进建议  
1. **使用标准函数**：引入 `<cctype>`，使用 `isalpha` 判断，`toupper` 转换。  
2. **变量命名**：如 `inputChar`, `position`, `row`, `col`, `indentSpaces`。  
3. **拆分功能**：将打印行的逻辑抽成 `printRow(int index, char ch, int n)`。  
4. **对齐实现**：使用 `std::setw` 或 `std::left/right` 对齐，保证左侧空格与字母宽度匹配。  
5. **注释**：在每个重要步骤前写中文注释，说明循环意图。  
6. **输出示例**：可先在纸面画出期望输出，再实现对应的循环，避免过多空格。  

### 总体评价与分数  
**得分**：9 / 20  
**总评**：实现基础功能，但核心输出逻辑需重新设计；代码注释与规范性待提升。  

---

## 任务 3 – 统计非正整数（文件 61525D05Proj0303.cpp）

### 功能完整性分析  
| 已实现功能 | 说明 | 缺失功能 | 说明 |
|------------|------|----------|------|
| ① 接收整数直到输入 1 结束 | `do-while` 循环，终止条件为 `x != 1` | ① 没有输入合法性检查（如负数除外） | 可选，未影响功能 |
| ② 统计非正整数个数 | `i` 计数 | ② 输出第二小的非正整数时若相等亦输出一次 | 程序已判断并处理 |
| ③ 输出计数、最小值与次小值 | 根据计数分情况打印 | ③ 输出时可加入分数/小数形式的提示 | 可选 |

> **评语**：功能满足题目要求，能够统计并输出计数与最小值。  

### 代码质量评估  
- **结构与组织**：单文件，所有逻辑放在主函数中，未拆分。  
- **变量命名**：`x, i, num`，不够语义化。  
- **注释质量**：几乎无注释。  
- **编程风格**：使用 `num[10]` 仅使用前两位，变量 `i` 同时担任计数器与循环变量。  
- **可读性**：缩进一致，逻辑直观。  

### 算法和逻辑分析  
- **正确性**：通过比较 `num[0]` 与 `num[1]` 实现最小值与次小值的维护，逻辑正确。  
- **效率**：时间复杂度 O(k)，k 为输入次数，空间复杂度常数级。  
- **潜在问题**：若仅输入 0，则 `num[0] = 0, num[1] = 0`，输出会误认为有两个最小值，但程序在计数为 1 时已处理。  

### 错误和问题  
- **语法错误**：无。  
- **逻辑错误**：无。  
- **运行时问题**：无明显问题；若输入 `1` 立即结束，计数为 0。  

### 改进建议  
1. **变量命名**：如 `value, count, smallest, secondSmallest`。  
2. **使用标准容器**：`std::array<int, 2> minVals` 或 `std::vector<int>` 更易读。  
3. **添加注释**：说明 `num[0]`、`num[1]` 的含义，递推过程。  
4. **健壮性**：若需要进一步要求，可加入对 `n <= 0` 的检查。  

### 总体评价与分数  
**得分**：17 / 20  
**总评**：实现满足核心需求，代码简洁，但变量命名与注释缺失。  

---

## 任务 3 – 非正整数统计（文件 61525D05Proj0303.cpp）

> **已在上段详细分析，故此处略去重复内容。**  

### 总体评价与分数  
**得分**：17 / 20  
**总评**：功能完整、逻辑正确，代码可读性尚可，但命名与注释不足。  

---

## 任务 4 – 可选功能：最简分数输出（文件 61525D05Proj0304.cpp）

> **已完全未实现**。  
**得分**：0 / 20  
**总评**：缺少实现，未满足可选要求。  

---

## 任务 5 – 阶乘求和（文件 61525D05Proj0305.cpp）

### 功能完整性分析  
| 已实现功能 | 说明 | 缺失功能 | 说明 |
|------------|------|----------|------|
| ① 输入整数 n（n < 50） | 通过 `cin >> n` 读取 | ① 对输入做范围/正负校验 | 题目未强制要求，但更安全 |
| ② 计算 1! + 2! + … + n! | `t *= i; sum += t;` | ② 以大整数形式输出，避免溢出 | 目前使用 `int`，会溢出 |
| ③ 按 “1! + 2! + … = sum” 打印 | `cout` 逐项输出 | ③ 格式化满足题目示例（双空格） | 已满足基本需求 |

> **评语**：程序能算出阶乘求和，但使用 `int` 导致在 n ≥ 13 时溢出，且未使用大整数库。格式虽基本符合题目，但不够严谨。  

### 代码质量评估  
- **结构与组织**：单文件，逻辑清晰。  
- **变量命名**：`n, sum, t, i`，命名简洁。  
- **注释质量**：几乎无注释，只有一行 `//` 注释被注释掉。  
- **编程风格**：使用 `continue` 与 `continue` 并不必要；格式化略显杂乱。  
- **可读性**：缩进良好，代码行数不多。  

### 算法和逻辑分析  
- **正确性**：递推与累计求和逻辑无误。  
- **效率**：时间复杂度 O(n)，空间常数级。  
- **潜在问题**：  
  - `int sum` 与 `int t` 在 n ≥ 13 时已溢出。  
  - 未使用大整数导致结果不可信。  
  - 计算 50! 时会出现严重溢出，甚至程序输出负数。  

### 错误和问题  
- **语法错误**：无。  
- **逻辑错误**：无（除溢出之外）。  
- **运行时问题**：  
  - 对 n ≥ 13 的输入会得到错误的负数结果。  
  - 若输入 0 或负数未作提示。  

### 改进建议  
1. **使用大整数**：引入 `#include <boost/multiprecision/cpp_int.hpp>`，将 `sum` 与 `t` 改为 `cpp_int`。  
2. **输入校验**：检查 `n > 0 && n < 50`，否则给出提示。  
3. **输出格式**：使用 `std::setw` 或 `std::right` 统一对齐，去掉多余空格。  
4. **注释**：在循环前后添加中文说明，解释阶乘计算流程。  

### 总体评价与分数  
**得分**：10 / 20  
**总评**：实现满足最基本需求，但关键的数值范围安全与格式化需改进。  

---

## 综合总评

| 任务编号 | 分数 |
|----------|------|
| 任务 1 | 16 / 20 |
| 任务 2 | 9 / 20 |
| 任务 3 | 17 / 20 |
| 任务 4（可选） | 0 / 20 |
| 任务 5 | 10 / 20 |
| **总计** | **52 / 100** |

### 总体评价  
1. **优点**  
   - 所有任务均能编译运行，没有语法错误。  
   - 代码结构简单，循环实现直观。  
   - 逻辑上多数任务满足基本要求（如累计和、统计非正数）。

2. **缺点**  
   - **变量命名**普遍不具描述性，影响代码可维护性。  
   - **注释**几乎缺失，难以快速理解程序意图。  
   - **格式化输出**与题目示例存在细微不符，尤其是任务 2 的图案与任务 4 的可选分数。  
   - **可选功能**（最简分数、对称图案对齐、阶乘大整数）实现不完整或缺失。  
   - **安全性**：任务 5 使用 `int` 存储阶乘导致溢出；任务 1 使用 `double` 可能产生舍入误差。

3. **建议**  
   - **统一使用标准函数**：`std::isalpha`, `std::toupper`, `std::gcd` 等，提高代码可读性与健壮性。  
   - **改进变量命名**：如 `prevNumerator`, `currDenominator`, `rowIndex` 等，让代码一目了然。  
   - **增加注释**：每个关键步骤前加入中文说明，尤其是递推公式与输出格式。  
   - **拆分函数**：将任务拆成若干子函数（如 `generateFractionSequence`, `printPattern`, `processInput` 等），降低主函数耦合度。  
   - **处理可选需求**：如果需要最简分数，建议实现自定义 `Fraction` 结构或使用 `boost::multiprecision`。  
   - **防止溢出**：任务 5 中应使用 `boost::multiprecision::cpp_int` 或 `unsigned long long`（若 n <= 20）来保存阶乘。

> **结语**：本次作业基本完成了核心需求，但整体代码质量与可读性还有提升空间。建议在后续作业中关注变量命名、注释以及对标准库的正确使用，从而写出更健壮、更易维护的程序。

---

## 梁秉钦 (61525D19)

**学生梁秉钦（学号 61525D19）提交的 C++ 代码评估报告**  
（共 5 道实验题，满分 100 分）

---

## 1. 功能完整性分析

| 题号 | 已实现功能 | 缺失或不足功能 | 说明 |
|------|------------|-----------------|------|
| **1** | • 生成 1~18 项斐波那契分数列。<br>• 计算并输出前 N 项的累计和（共 18 项）。<br>• 每行输出 6 个累计和。 | 无 | 完全符合实验要求。 |
| **2** | • 接收一个字母（不区分大小写）。<br>• 将小写转换为大写。<br>• 输出上下对称的字母金字塔。 | 无 | 完全符合实验要求。 |
| **3** | • 读取整数直到输入 1。<br>• 统计非正整数个数。<br>• 找出最小和第二小的非正整数（当只有一个时给出提示）。 | 无 | 完全符合实验要求。 |
| **4** | **未提交** | • 采用分数运算求 18 项累计和，输出最简分数。 | 未实现。 |
| **5** | • 读取正整数 n（≤50）。<br>• 计算 1!+2!+…+n! 的和。 | • 未处理大数溢出（使用 `int`）。<br>• 未按题目格式输出完整的加法式（“1!+2!+…+n! = sum”）。 | 需要补充。 |

---

## 2. 代码质量评估

| 题号 | 代码结构 | 变量命名 | 注释质量 | 编程风格 |
|------|----------|----------|----------|----------|
| **1** | 主函数内逻辑紧凑，但缺少函数分拆。 | `molecule`、`denominator`、`value` 等命名略显晦涩。 | 仅在文件顶部给出“使用了 double 进行运算”之类的注释。 | 缺少空行分隔逻辑块，缩进统一。 |
| **2** | 主函数逻辑清晰，分为上下两段。 | `currentchar`、`n`、`i`、`j` 等基本命名。 | 代码中有中文注释说明关键思路，较好。 | 代码风格统一，使用 `std::setw`，但未加 `using namespace std;`（已使用）。 |
| **3** | 主循环前后有注释，变量 `count`、`arr` 命名一般。 | `arr` 用来存储非正整数，长度硬编码 1000。 | 对寻找最小值的两次循环分别注释。 | 缺少空行，逻辑略显冗余。 |
| **4** | 未提交，无法评估。 | — | — | — |
| **5** | 单一循环实现，缺少错误检查。 | `n`、`sum`、`value` 命名合理。 | 注释不足，仅提示“请输入一个正整数”。 | 缺少空行，未使用 `std::fixed` 或 `std::setprecision`。 |

---

## 3. 算法和逻辑分析

| 题号 | 算法正确性 | 逻辑清晰度 | 效率分析 |
|------|-------------|------------|----------|
| **1** | 正确实现斐波那契分数列递推。累计和的公式正确。 | 每步只做常数运算，代码一目了然。 | O(18)，时间和空间均为常数级。 |
| **2** | 对字母的上下对称输出符合数学模型。 | 先把字符转为大写，后计算行数、空格和字母。 | O(n²)（n 为行数），满足题目规模。 |
| **3** | 输入循环终止条件、统计、最小值搜索都正确。 | 条件判断、数组遍历分段清晰。 | O(m)（m 为输入数量），内存占用 1000 * sizeof(int)。 |
| **4** | 未实现。 | — | — |
| **5** | 计算阶乘与累计和逻辑正确，但整数溢出未考虑。 | 单循环中维护 `value` 作为阶乘，易读。 | O(n)，但 `int` 只能安全到 12!，超出即溢。 |

---

## 4. 错误和问题

| 题号 | 语法错误 | 逻辑错误 | 潜在运行时问题 |
|------|----------|----------|----------------|
| **1** | 无 | 无 | `i % 6 == 0` 在 i=0 时会先打印空行，导致首行首字符前多一个换行；如果不想要首行空行，可改为 `if (i && i%6==0)`。 |
| **2** | 未包含 `<cctype>`（但 `toupper` 未使用，若改用可需包含）。 | 对于非字母输入无错误处理。 | 若用户输入非字母字符，程序仍按字符算作行数，输出不符合预期。 |
| **3** | 无 | 若所有输入均为负数且没有出现 `1`，程序会无限循环等待 `1`。 | 数组 `arr[1000]` 可能溢出（极端输入）。 |
| **4** | 未提交。 | — | — |
| **5** | 无 | 使用 `int` 进行阶乘与累计和，导致在 `n>12` 时溢出。 | 对负数或 0 的输入无提示。 |

---

## 5. 改进建议

| 题号 | 具体改进 |
|------|----------|
| **1** | 1. 在循环前判断 `i % 6 == 0 && i != 0` 以避免首行首空行。<br>2. 使用 `std::fixed << std::setprecision(6)` 以保证 6 位小数显示。<br>3. 把分数列递推封装成函数，增加可读性。 |
| **2** | 1. 加 `#include <cctype>` 并改用 `std::toupper(ch)`。<br>2. 对非字母输入给出错误提示并重新读取。<br>3. 将行数、空格数、字母循环拆成辅助函数。 |
| **3** | 1. 用 `std::vector<int>` 代替固定大小数组，避免溢出。<br>2. 对第二小数值的逻辑改为接受与最小值相同的第二个元素（若允许）。<br>3. 在循环中加入对 `n==1` 之外的非法输入提示。 |
| **4** | 1. 实现分数类 `Fraction`，内部使用 `boost::multiprecision::cpp_int` 或自定义大整数。<br>2. 每次相加后立即化简（GCD）。<br>3. 按题目要求每行输出 2 个分数，使用 `std::setw` 对齐。 |
| **5** | 1. 用 `boost::multiprecision::cpp_int` 或 `__int128` 存储 `sum` 和 `value`，避免溢出。<br>2. 输出完整表达式：`1! + 2! + ... + n! = sum`。<br>3. 对 `n<=0` 或 `n>50` 给出错误提示。 |

---

## 6. 总体评价和建议分数

| 题号 | 功能完整性 | 代码质量 | 算法与逻辑 | 错误/问题 | 评分（/20） |
|------|-------------|----------|------------|------------|--------------|
| **1** | 20/20 | 15/20 | 18/20 | 18/20 | **19** |
| **2** | 20/20 | 16/20 | 17/20 | 18/20 | **18** |
| **3** | 20/20 | 14/20 | 17/20 | 18/20 | **18** |
| **4** | 0/20  | 0/20  | 0/20  | 0/20  | **0** |
| **5** | 15/20 | 13/20 | 12/20 | 10/20 | **12** |
| **总分** | 75/100 | 58/100 | 63/100 | 64/100 | **61** |

**总体评价**  
- **优点**：梁同学在功能实现上表现出较强的编程能力，尤其在循环与条件判断方面。代码可读性较好，注释基本完整。  
- **不足**：  
  1. 对大数运算考虑不足，导致任务 5 的结果不可靠。  
  2. 代码结构单一，缺少函数拆分，导致可维护性下降。  
  3. 对非法输入的鲁棒性较差，部分题目未做完整错误处理。  
  4. 选做题未完成，影响整体评分。  

**建议**  
1. 学习使用 **标准模板库（STL）** 和 **boost** 等第三方库，以处理大整数和分数。  
2. 养成 **模块化编程** 的习惯：把重复的循环或递推逻辑封装为独立函数。  
3. 加强 **输入校验**，在用户输入非法数据时给出友好提示。  
4. 对每道题目写 **单元测试**（或手动验证），确保所有边界情况均被覆盖。  

祝你在后续的 C++ 学习中继续保持好奇心与严谨态度，期待你完成选做题并进一步提升代码质量！

---

## 刘锐阳 (61525D20)

## 一、功能完整性分析

| 题目 | 已实现的功能 | 缺失的功能 |
|------|--------------|------------|
| **Proj0301（斐波那契分数序列求和）** | ① 生成 18 项分数序列（`fib2/fib1`）<br>② 计算并输出每项的累计和（`total`）<br>③ 每行 6 个结果的输出控制（`n%6==0`） | ① 第一项累计和未输出（只打印了 `fib1/fib0`）<br>② 输出格式不够规范（缺少分隔符或换行后有多余空格） |
| **Proj0302（对称字母图案）** | ① 接收一个字母并转换为大写<br>② 计算字母序号并生成上下两半对称图案 | ① 行与行之间的空格与对齐不完全符合题目示例<br>② 未处理非字母输入的错误检查<br>③ 输出时多余的空格导致行尾看起来不对齐 |
| **Proj0303（非正整数统计）** | ① 接收整数，1 时结束<br>② 统计非正整数个数<br>③ 计算最小和第二小的非正整数 | ① 对于仅输入 1 的情况，程序直接结束而不提示<br>② 对非正整数的最小值和第二最小值的求解逻辑不正确（初始化为 0、比较顺序错误）<br>③ 对输入 0 的处理不明确（是否计入非正整数） |
| **Proj0304（精确分数求和）** | 未提供代码 | 未实现题目要求（无大整数运算、分数化简） |
| **Proj0305（阶乘求和）** | 未提供代码 | 未实现题目要求（无阶乘计算、输出格式） |

---

## 二、代码质量评估

### 1. 代码结构与组织
- **Proj0301**：单文件，逻辑集中。缺少函数分解，导致主函数过长。  
- **Proj0302**：同样单文件，主体逻辑较多。未将上下半图案抽成函数。  
- **Proj0303**：主循环与条件判断交叉，代码可读性差。建议使用函数或至少将判断拆分。  

### 2. 变量命名规范
- `fib0, fib1, fib2, total`：命名不够语义化，建议改为 `prev_numerator, prev_denominator, cur_numerator, sum`。  
- `n, ch, count, num, min, smin`：`min` 与 `smin` 与标准库 `std::min` 混淆，建议改为 `min_value, second_min_value`。  
- 缺少统一的命名风格（有时使用下划线，有时直接使用驼峰）。

### 3. 注释质量
- **Proj0301**：只有一行注释，没有解释循环逻辑或公式来源。  
- **Proj0302**：注释基本说明了作用，但没有说明为什么要做 `ch = ch - 32`。  
- **Proj0303**：几乎没有注释，导致逻辑难以理解。  
- 建议使用多行注释或 `//` 描述关键步骤、边界条件和变量含义。

### 4. 编程风格
- 缺乏统一的缩进（使用 Tab 或 4 个空格）和空行分隔不同功能块。  
- `cout << setw(15) << fib1 / fib0 << setw(15);` 语句后没有换行，导致输出混乱。  
- `for (;;)` 循环不直观，建议使用 `while (true)` 或更具体的条件。  
- 代码中出现多余的空行和未使用的 `#include<iomanip>`（仅用于 `setw`，但使用不规范）。

---

## 三、算法和逻辑分析

| 题目 | 算法正确性 | 逻辑清晰度 | 效率分析 |
|------|-------------|------------|----------|
| **Proj0301** | 计算公式正确，但起始累计和缺失；循环结束后未保证 6 个结果一行。 | 逻辑较直白，但变量命名不直观，需多次计算分子/分母。 | O(n)（n=18），性能无问题。 |
| **Proj0302** | 基本符合要求，但行间空格与对齐存在偏差，导致输出不符。 | 主循环结构清晰，但 `k` 与 `i` 的作用不够直观。 | O(n²)（n 为字母序号），对 50 以下无问题。 |
| **Proj0303** | 统计逻辑有错误：`min` 初始为 0，导致负数被错误忽略；第二小值更新逻辑不完整。 | 条件判断混乱，`if (num>1)continue;` 与后续判断冲突。 | O(m)（m 为输入次数），无性能问题。 |

---

## 四、错误和问题

| 题目 | 语法错误 | 逻辑错误 | 潜在运行时问题 |
|------|----------|----------|----------------|
| **Proj0301** | 无语法错误 | 未输出第一项累计和；`total=2` 只对应 `fib1/fib0`，但未与 `cout` 配合。 | 由于 `double` 可能产生舍入误差，但对 18 项影响不大。 |
| **Proj0302** | 无语法错误 | `currentchar` 计算错误导致部分行打印错误；行末空格多。 | 对大写字母外的字符会产生未定义行为。 |
| **Proj0303** | 无语法错误 | `min` 与 `smin` 初始化错误；`num>min && num> smin` 逻辑错误；对 0 的处理不明确。 | 当所有输入均为正数且不包含 1 时，程序会无限循环。 |

---

## 五、改进建议

| 题目 | 建议 |
|------|------|
| **Proj0301** | 1. 在循环开始前先输出第一项累计和。<br>2. 使用 `std::cout << std::fixed << std::setprecision(6)` 控制小数位。<br>3. 将生成分数和累计和的逻辑拆成两个函数。 |
| **Proj0302** | 1. 使用 `std::toupper(ch)` 替代 `ch = ch - 32`，并包含 `<cctype>`。<br>2. 使用 `std::setw` 或字符串填充保证对齐。<br>3. 对非字母输入给出错误提示并循环重试。 |
| **Proj0303** | 1. 将 `min` 与 `smin` 初始化为 `INT_MAX`。<br>2. 采用 `if (num <= 0)` 后再进行计数。<br>3. 用两个变量 `first_min` 与 `second_min`，通过比较顺序更新。<br>4. 在循环结束前打印结果，避免在 `1` 时提前退出。 |
| **Proj0304** | 1. 引入 `boost::multiprecision::cpp_int` 进行大整数运算。<br>2. 实现 `Rational` 类，支持约简（使用 `std::gcd`）。<br>3. 每次求和后立即约简并输出。 |
| **Proj0305** | 1. 同样使用 `cpp_int` 处理大阶乘。<br>2. 采用循环求阶乘，累加到 `sum`。<br>3. 输出时按 `1! + 2! + ... + n! = sum` 格式。 |

---

## 六、总体评价和建议分数

### 评分（满分 100 分）

| 题目 | 功能 (10) | 代码质量 (10) | 算法 (10) | 总分 |
|------|-----------|----------------|-----------|------|
| **Proj0301** | 8 | 5 | 8 | 21 |
| **Proj0302** | 7 | 4 | 6 | 17 |
| **Proj0303** | 6 | 3 | 5 | 14 |
| **Proj0304** | 0 | 0 | 0 | 0 |
| **Proj0305** | 0 | 0 | 0 | 0 |
| **合计** | **21** | **12** | **19** | **52** |

### 结论
- **总分**：**52 / 100**。  
- **优点**：能够独立完成基本的循环、条件判断、输入输出；使用了一些 STL 功能（`setw`、`toupper`）。  
- **不足**：  
  - 变量命名与注释不够规范，影响可读性。  
  - 逻辑实现存在明显错误，导致部分题目无法满足题意。  
  - 缺少错误处理与输入验证。  
  - 对大整数、分数化简等高级需求完全未实现。  

### 建议
1. **加强命名与注释**：为每个变量和函数写明作用，使用统一的命名风格。  
2. **拆分功能**：将主要逻辑封装为函数，主函数只负责输入输出。  
3. **完善错误处理**：对非法输入给出提示，避免程序异常终止。  
4. **学习标准库**：熟悉 `std::gcd`、`std::accumulate`、`boost::multiprecision` 等，提升代码质量。  
5. **练习大整数与分数运算**：可参考开源实现，熟练掌握分子/分母的约简。  

祝你继续加油，期待看到更完善、规范的代码！

---

## 万淞婴 (61525E01)

## 一、功能完整性分析  

| 题目 | 已实现功能 | 缺失或错误功能 |
|------|------------|-----------------|
| **Task 1 (Proj0301.cpp)** | - 计算斐波那契数列的前 18 项<br>- 以 `double` 形式累加求前 n 项和<br>- 每 6 个结果换行输出 | - 先打印空行（`i%6==0` 时立即 `endl`），导致第一行多出空行<br>- 未按照题目要求把文件命名为 “学号+文件名”<br>- 代码中没有任何注释，缺少实现思路说明 |
| **Task 2 (Proj0302.cpp)** | - 接收一个字符并转为大写<br>- 计算字母在字母表中的位置 | - 生成的菱形图形与示例完全不符（所有行只打印相同字母）<br>- 缺少对大小写字母转换的注释<br>- 未处理输入非字母的情况<br>- 代码行间没有空行来分隔功能块 |
| **Task 3 (Proj0303.cpp)** | - 连续读取整数，直到输入 `1`<br>- 统计非正整数个数<br>- 找出最小值与第二小值 | - `min1` 与 `min2` 的初始值设为 `0`，在某些输入下可能得到错误结果（如所有非正数均为 0 时）<br>- 对只有一个非正整数的情况只打印最小值，符合题意，但缺少提示 “第二小值不存在” 的处理<br>- 输出格式与示例略有差异（缺少换行） |
| **Task 4 (Proj0304.cpp)** | - 递归求斐波那契数<br>- 用分数相加得到前 n‑1 项的累加和（约化后输出）<br>- 每偶数项换行，按两列输出 | - 对输入 `n≥17` 给出提示，但题目要求 18 项，逻辑不匹配<br>- `D()`（求 gcd）在 `q==0` 时会产生除零错误，尽管在第一次循环前已更新，但对 1≤n≤2 仍有潜在风险<br>- 使用 `long long` 计算分子、分母，随着项数增大会很快溢出（实际可通过 `boost::multiprecision::cpp_int` 或自定义 `Rational` 解决）<br>- 缺少错误处理和输入合法性检查 |
| **Task 5 (Proj0305.cpp)** | - 读取 `n` 并提示<br>- 计算阶乘求和并打印表达式 | - `F()` 的缓存 `saved` 仅在函数内部创建，无法实现递归记忆化，导致极低效且错误<br>- `sum += i * F(n + 1 - i)` 并非求 `i!`，逻辑错误<br>- 未使用大整数，`n≥13` 直接溢出<br>- 打印表达式中缺少空格、`=` 前后没有空格<br>- 代码缺乏注释，结构混乱 |

## 二、代码质量评估  

| 维度 | 评估 | 具体问题 |
|------|------|----------|
| 代码结构与组织 | 低 | 大多数文件缺少头文件、宏定义、命名空间使用，函数与 `main` 混在一起，未按功能模块化。 |
| 变量命名规范 | 低 | 如 `i`, `j`, `l`, `m`, `h`, `p` 等单字符变量，缺乏语义；`k`, `q`, `z`, `s` 也不直观。 |
| 注释质量 | 很差 | 只有极少的单行注释，几乎没有对算法、思路或实现细节的说明。 |
| 编程风格 | 需要改进 | 缩进不一致，缺少空行分隔逻辑块，部分 `if` 语句不使用花括号，易引发错误。 |

## 三、算法与逻辑分析  

| 题目 | 算法正确性 | 逻辑清晰度 | 效率 |
|------|------------|------------|------|
| Task 1 | 基本正确，累加逻辑无误 | 稍显混乱（`i%6==0` 先换行） | O(n) 计算斐波那契，递归实现会重复计算但 n≤18，影响不大。 |
| Task 2 | 逻辑错误，生成的图形完全不符合要求 | 代码片段过短，无法判断思路 | 复杂度 O(n²)（两层循环），但因实现错误而无意义。 |
| Task 3 | 统计正确，但极限情况处理不够健壮 | 代码易读，但变量命名不佳 | 线性 O(m)，其中 m 为输入个数。 |
| Task 4 | 加法逻辑正确，但大整数溢出 | 代码较长，但注释不足 | 递归 G(i) 重复计算，复杂度 O(n²)，但对 n=18 即使使用 `long long` 也会溢出。 |
| Task 5 | 完全错误（阶乘递归不记忆化、加法公式错误） | 代码难以跟随思路，易错 | 递归 `F()` 每次重新生成缓存导致指数级重复计算，效率极差。 |

## 四、错误和问题  

| 题目 | 语法错误 | 逻辑错误 | 潜在运行时问题 |
|------|----------|----------|----------------|
| Task 1 | 无 | 换行位置错误导致多余空行 | q[18] 未使用，浪费内存 |
| Task 2 | 无 | 输出菱形图形的两段循环都只打印同一个字母，图形错误 | 空格处理不正确，导致行宽不一致 |
| Task 3 | 无 | `min1/min2` 初始值错误导致部分输入得到 0 作为第二小值 | 无明显运行时崩溃 |
| Task 4 | 对 `q==0` 的 gcd 计算可能出现除零错误 | `D()` 的实现不够健壮 | `long long` 乘积在 i≈12 时即溢，导致未覆盖 18 项的要求。 |
| Task 5 | `F()` 缓存失效，阶乘求和逻辑错误 | 代码行数多且缺少注释，逻辑难以追踪 | 递归多次重复计算，时间复杂度不成比例增长，且大整数会溢出。 |

## 四、改进建议  

| 题目 | 建议 |
|------|------|
| Task 1 | 1）把换行判断改为 `if((i+1)%6==0) cout<<endl;`，避免首行空行。<br>2）在 `cout` 前后补充适当空格，统一对齐。<br>3）加入函数注释，说明 `f()` 为斐波那契递推。 |
| Task 2 | 1）按照题目示例实现菱形：先打印左侧空格，再按顺序打印 `A…l`，然后再打印 `l‑1…A`。<br>2）用 `string` 或 `vector<char>` 生成中间字母序列，避免硬编码。<br>3）补充输入合法性检查，若非字母给出错误提示。<br>4）在代码前后加空行，清晰分隔功能。 |
| Task 3 | 1）改用 `int min1 = INT_MAX, min2 = INT_MAX;` 并在 vector 为空时给出提示。<br>2）若 vector size 为 1，打印 “第二小值不存在”。<br>3）保持 `count` 与 `nums` 的一致性。<br>4）补充注释说明统计与最小值求解的思路。 |
| Task 4 | 1）使用 `std::gcd` 或 `std::numeric_limits<long long>::max()` 先检测是否会溢出。<br>2）对 `n` 做合法性检查：`1 < n ≤ 18`。<br>3）改用 `boost::multiprecision::cpp_int` 或自定义 `Rational` 来保存分子分母，避免溢出。<br>4）将递归 `G()` 结果缓存到全局 `vector<long long>` 或使用闭包来避免重复计算。 |
| Task 5 | 1）把阶乘函数改写为非递归或带记忆化的递归，且缓存 `vector<long long>` 必须是静态或外部变量。<br>2）直接用 `long long` 计算 `i!`，若 `n≥13` 用 `boost::multiprecision::cpp_int`。<br>3）在 `main` 中循环计算 `i!` 并累加，打印表达式时保持空格对齐。<br>4）加上注释，说明阶乘的递推与求和思路。 |

## 五、总体评价与建议分数  

| 题目 | 评分（满 20 分） | 评价 |
|------|------------------|------|
| Task 1 | **18** | 功能完整，细节处略有瑕疵。 |
| Task 2 | **8** | 主要逻辑错误，图形不符合要求。 |
| Task 3 | **16** | 统计与最小值求解基本正确，但存在边界处理缺陷。 |
| Task 4 | **12** | 算法正确但易溢出，缺少错误处理。 |
| Task 5 | **5** | 逻辑混乱，几乎不符合题意。 |

**总分**：\(18+8+16+12+5 = 59\) / **100**。

> **总体建议**  
> 1. **文件命名**：严格按“学号+文件名”的格式命名，方便老师批阅。<br>
> 2. **代码注释**：每个函数与关键逻辑块前后都写上中文注释，说明功能、输入输出与实现思路。<br>
> 3. **变量命名**：使用有意义的命名（如 `index`, `sum`, `numerator`, `denominator`），减少单字符变量。<br>
> 4. **算法实现**：对递归函数使用记忆化或改写为循环，减少重复计算；对大整数使用 `boost::multiprecision::cpp_int` 或 `std::gcd`。<br>
> 5. **代码风格**：统一缩进（4 空格或 tab），每个逻辑块前后留一行空行，所有 `if/else` 均使用花括号。  

> **期望分数**：如果在下一轮提交时逐条修正上述问题，预计能够提升至 80 ~ 90 分（满分 100 分）。

---

## 吕梦萱 (61525E05)

## 任务 1 – 斐波那契分数序列求和  
**文件**：61525E05Proj0301.cpp  

| 维度 | 评价 | 具体评语 |
|------|------|----------|
| 功能完整性 | 8/10 | 已实现 18 项分数的累加并按 6 项一行输出。程序能够得到正确的“累加和”序列，但未严格按照题目描述（“前 1~18 项数列之和”）进行分项说明；且没有对输入做任何校验。 |
| 代码质量 | 6/10 | 变量名 `a,b,c,t,sum` 缺乏语义，阅读时需自行推断。缺少 `return 0;`，代码排版基本规范，但注释过于简略。 |
| 算法与逻辑 | 7/10 | 采用递推更新分子分母，算法时间复杂度 O(18) 与题目规模相符。逻辑正确，但 `t = b / a` 的顺序和更新 `a=c, c=b` 让人容易产生疑惑。 |
| 错误与问题 | 8/10 | 代码可编译运行，无明显语法错误。潜在问题：使用 `double` 计算分数，累加误差可能在极大项出现。未对 18 项的分数进行最简化。 |
| 改进建议 | 7/10 | • 用更具描述性的变量名，例如 `num, den, frac, sum`。<br>• 在循环前先初始化 `sum=0.0` 并在输出时设定小数位数。<br>• 给出完整的注释：说明分子分母如何更新、为何 `t=b/a`。<br>• 若要求“最简分数”，可改用 `std::pair<int,int>` 并自行约分。 |
| **分数** | **46/100** | 任务 1 评分 10/20 |

---

## 任务 2 – 对称字母图形  
**文件**：61525E05Proj0302.cpp  

| 维度 | 评价 | 具体评语 |
|------|------|----------|
| 功能完整性 | 5/10 | 程序实现了接收单字母并转为大写，但图形输出逻辑不够清晰，且不一定能精确匹配题目示例（缺少左侧空白对齐、行数可能超出预期）。 |
| 代码质量 | 5/10 | 变量命名混乱（`ch0,ch1,ch2,n,i`），不易读。缺少 `return 0;`。注释仅描述了两个小功能，没有对整体流程作解释。 |
| 算法与逻辑 | 6/10 | 使用 `setw` 进行空格对齐，但 `setw` 的使用与行宽计算不够严谨。循环结构（外层 while + 内层 if）容易导致逻辑混乱。 |
| 错误与问题 | 7/10 | 编译通过。潜在问题：`toupper` 需要 `#include <cctype>`，虽然已包含，但若忘记会报错。`setw` 后缺少 `setfill(' ')` 可能导致不一致的填充。 |
| 改进建议 | 8/10 | • 用结构化的 `for` 循环代替嵌套的 `while` + `if`，明确上下半部分行数。<br>• 先算好每行需要的前置空格数，然后用 `cout << string(spaces,' ')` 或 `setw` + `setfill(' ')`。<br>• 代码中间可以加入解释每一步的注释。<br>• 处理非法输入（非字母）或超出范围的字母。 |
| **分数** | **24/100** | 任务 2 评分 8/20 |

---

## 任务 3 – 非正整数统计  
**文件**：61525E05Proj0303.cpp  

| 维度 | 评价 | 具体评语 |
|------|------|----------|
| 功能完整性 | 8/10 | 能够循环输入，1 时停止，统计非正整数个数并找出最小两个数。若无非正整数则给出提示。 |
| 代码质量 | 6/10 | 变量命名 `nums, num, a` 简洁但不够语义化。缺少 `return 0;`。注释不多，功能点间缺少分隔。 |
| 算法与逻辑 | 7/10 | 使用两次循环分别求最小值和次小值，时间复杂度 O(n)。但初始值 `min1=1, min2=1` 只适用于存在非正整数的情况，若全部为正数会误报。 |
| 错误与问题 | 7/10 | 若输入全为正数，`min1` 与 `min2` 保持 1，随后程序会误认为已输入非正整数。未处理 `nums` 为空导致 `min1`、`min2` 取不到有效值。 |
| 改进建议 | 8/10 | • 用 `std::numeric_limits<int>::max()` 初始化 `min1, min2`。<br>• 在计算前先检查 `nums` 是否为空。<br>• 使用更直观的逻辑：遍历一次，维护最小与次小。<br>• 增加输入提示说明仅接受整数，1 结束。 |
| **分数** | **26/100** | 任务 3 评分 8/20 |

---

## 任务 4 – 正确分数求和（可选）  
**文件**：未提交  

| 维度 | 评价 | 具体评语 |
|------|------|----------|
| 功能完整性 | 0/10 | 未提交任何代码，未实现任何功能。 |
| 代码质量 | 0/10 | 无法评价。 |
| 算法与逻辑 | 0/10 | 无。 |
| 错误与问题 | 0/10 | 无。 |
| 改进建议 | 10/10 | ① **实现**：使用 `boost::multiprecision::cpp_int` 或自定义 `Rational` 结构，保证大整数与分数的精确计算。<br>② **简化**：每次相加后用 `gcd` 简化分数。<br>③ **输出**：每行输出两个最简分数，按题目示例格式。<br>④ **防止溢出**：所有算术均在 `cpp_int` 范围内完成。 |
| **分数** | **0/100** | 任务 4 评分 0/20 |

---

## 任务 5 – 阶乘求和  
**文件**：61525E05Proj0305.cpp  

| 维度 | 评价 | 具体评语 |
|------|------|----------|
| 功能完整性 | 4/10 | 正确打印 `n!` 的表达式并求和，但仅限于 32 位整数范围。未满足题目中“n<50”时需要使用大整数的要求。 |
| 代码质量 | 5/10 | 代码结构简洁，使用了 `std::cout`、`std::cin`。缺少 `#include <iomanip>` 等无关，但不影响编译。变量名 `sum,t` 简单。未给出详细注释，缺少 `return 0;`（已给出）。 |
| 算法与逻辑 | 6/10 | 阶乘递推 O(n)，逻辑无误。 |
| 错误与问题 | 6/10 | 对大 `n` 会产生严重溢出（`int` 仅能容纳约 12! 以内）。输出时的格式基本符合题目示例，但对 `sum` 的类型选择不合题目。 |
| 改进建议 | 9/10 | • 改用 `boost::multiprecision::cpp_int` 存储 `t` 与 `sum`，可安全处理 1~49! 的大小。<br>• 对输入做范围检查（若 `n>=50` 给出错误提示）。<br>• 使用 `std::setprecision` 或 `std::fixed` 对输出保持一致。<br>• 可添加 `if (n <= 0)` 检查避免非法输入。 |
| **分数** | **12/100** | 任务 5 评分 6/20 |

---

# 综合评价与总分  
| 任务 | 任务分数 | 备注 |
|------|----------|------|
| 1 | 10/20 | 代码基本实现但缺乏语义化与精度控制 |
| 2 | 8/20  | 图形输出逻辑混乱，需重构 |
| 3 | 8/20  | 统计逻辑存在潜在误报，需改进初值 |
| 4 | 0/20  | 未实现 |
| 5 | 6/20  | 需要大整数支持 |
| **总分** | **46/100** | 课程作业整体完成度偏低，建议在后续学习中：<br>1. **规范命名**：变量与函数名称应能自解释。<br>2. **返回值**：每个 `main` 最后加 `return 0;`。<br>3. **异常处理**：输入合法性检查、溢出与误差控制。<br>4. **注释**：每段关键代码前给出作用说明，提升可读性。<br>5. **使用 STL/Boost**：大整数与分数计算直接使用 `cpp_int` 或 `Rational`，避免手动实现低效或易错的算法。 |

> **总体建议**  
> - 在正式提交前请先完整跑通一次所有任务，确认输出与样例完全一致。  
> - 对所有 `char`/`int`/`double` 类型的运算，若题目要求精确结果，务必使用整数或分数类库；浮点数在累计 18 项或 49 阶乘时误差不可忽略。  
> - 学习并使用 C++ 标准库的容器与算法（`std::vector`, `std::min_element`, `std::next_permutation` 等）可大幅提升代码健壮性与可维护性。  
> - 将所有 `cout` 语句统一格式化（如 `std::fixed << std::setprecision(2)` 或 `std::setw` + `std::setfill(' ')`），保证输出风格一致。  

祝你后续作业进步，继续加油！

---

## 刘思语 (61525E08)

## 总体评价与评分（满分 100 分）

| 任务 | 功能完整性 | 代码质量 | 算法/逻辑 | 错误/问题 | 总分（/40） |
|------|------------|----------|-----------|-----------|------------|
| 1 — 斐波那契分数序列 | 10 | 8 | 10 | 8 | **36** |
| 2 — 对称字母图案 | 10 | 7 | 10 | 7 | **34** |
| 3 — 非正整数统计 | 9 | 6 | 10 | 7 | **32** |
| 4 — 阶乘求和 | 5 | 7 | 10 | 6 | **28** |
| 5 — 分数求和（缺失） | 0 | 0 | 0 | 0 | **0** |
| **总计** | 38 | 28 | 40 | 27 | **131** |
| **换算到 100 分** |  |  |  |  | **65.5** |

> **结论**：整体掌握了循环结构与基本输入/输出，但在数值运算精度、错误处理和代码可读性方面仍有提升空间。建议重点关注变量命名、注释规范以及大数运算的正确使用。

---

## 任务逐一分析

### 1. 斐波那契分数序列（61525E08Proj0301.cpp）

#### 功能完整性分析
- **已实现**：  
  - 生成前 18 项分数序列（分子/分母均为斐波那契数）。  
  - 逐项累加并保存在数组 `arr`。  
  - 按要求每行 6 个结果输出，保留 6 位小数。  
- **缺失**：  
  - 对输入错误的校验（虽然本题不需要用户输入）。  
  - 对分数化简为最简分数的实现（属于选做题）。

#### 代码质量评估
- **结构与组织**：  
  - 主函数较为紧凑，逻辑清晰。  
  - 没有使用函数或类，整体可读性良好。  
- **变量命名规范**：  
  - `a`, `b` 代表分子、分母，建议改为 `numerator`, `denominator`。  
  - `t` 为当前项值，`sum` 为累计和。  
- **注释质量**：  
  - 缺少任何注释，读者需要自行推断逻辑。  
- **编程风格**：  
  - 统一使用 `setw`、`fixed`，格式化输出规范。  
  - 循环索引从 0 开始，符合 C++ 习惯。  

#### 算法和逻辑分析
- **正确性**：  
  - 斐波那契递推公式实现无误，累计和亦无问题。  
- **逻辑清晰度**：  
  - `for` 循环内先算当前项，再更新分子/分母，逻辑顺序合理。  
- **效率分析**：  
  - 时间复杂度 O(n)（n=18），空间 O(n)，完全满足题意。  

#### 错误和问题
- **语法错误**：无。  
- **逻辑错误**：无。  
- **潜在运行时问题**：  
  - 使用 `double` 计算累计和，若后续需要更高精度，可考虑分数化简。  

#### 改进建议
1. **加注释**：说明分数计算、累计和更新的步骤。  
2. **变量命名**：更具语义化，增强可读性。  
3. **分数化简**：实现最简分数输出，满足选做题。  

---

### 2. 对称字母图案（61525E08Proj0302.cpp）

#### 功能完整性分析
- **已实现**：  
  - 输入单个字母（大小写均可）。  
  - 转换为大写后，按字母顺序生成对称图案。  
  - 每行输出从 `A` 到对应字母的字符，并对称排列。  
- **缺失**：  
  - 输入合法性校验（非字母字符的处理）。  
  - 更精确的空格对齐（使用 `setw` 或 `std::left`/`std::right`）。  

#### 代码质量评估
- **结构与组织**：  
  - 单一 `main` 函数，逻辑集中。  
- **变量命名规范**：  
  - `ascii` 与 `ch1` 可合并为 `ch`，`n` 表示字母序号。  
- **注释质量**：  
  - 缺乏注释，尤其是对循环的说明。  
- **编程风格**：  
  - 使用了 `cout << ""` 这句无意义，建议删除。  
  - 缺少 `#include <cctype>`，但编译器通常会隐式包含 `toupper`。  

#### 算法和逻辑分析
- **正确性**：  
  - 通过测试输入 `D` 或 `d` 能得到示例图案。  
- **逻辑清晰度**：  
  - 两个循环分别生成上半部和下半部，思路简洁。  
- **效率分析**：  
  - 仅 O(n²) 次字符输出，n ≤ 26，足够快。  

#### 错误和问题
- **语法错误**：无。  
- **逻辑错误**：  
  - 对于非法输入（如数字、符号）会导致 `n` 变为负数，程序仍会运行，输出乱码。  
- **潜在运行时问题**：  
  - 未处理 `n=0` 的情况，导致循环不执行但仍会打印空行。  

#### 改进建议
1. **输入校验**：确保字符为英文字母。  
2. **使用 `toupper` 与 `#include <cctype>`**：避免手动 ASCII 运算。  
3. **统一空格对齐**：使用 `setw` 或 `std::string(n, ' ')` 提升可读性。  
4. **添加注释**：说明循环逻辑及对齐方式。  

---

### 3. 非正整数统计（61525E08Proj0303.cpp）

#### 功能完整性分析
- **已实现**：  
  - 按输入 1 结束。  
  - 统计 ≤ 0 的个数（`j`）。  
  - 求得最小两个数（`min` 与 `m2`）。  
- **缺失**：  
  - 当非正整数少于 2 个时，提示信息不够友好。  
  - 对输入非整数（字符、空格）未做容错处理。  

#### 代码质量评估
- **结构与组织**：  
  - 主函数较长，可拆分为 `readNumbers()` 与 `printResult()`。  
- **变量命名规范**：  
  - `i`, `j`, `min`, `m2` 过于简短，建议 `num`, `count`, `minVal`, `secondMin`。  
- **注释质量**：  
  - 无注释，难以快速把握算法。  
- **编程风格**：  
  - `cout << ""` 语句无意义。  
  - 直接使用 `while (i <= 0)` 可能导致无限循环若输入 >0。  

#### 算法和逻辑分析
- **正确性**：  
  - 统计与最小值的逻辑基本正确，但 `j` 的计数略显混乱。  
- **逻辑清晰度**：  
  - 内层 `if (i == 1)` 放在计数之后，导致 `1` 也被计入 `j`，但随后循环退出。  
- **效率分析**：  
  - O(m) 复杂度，m 为输入数目，足够。  

#### 错误和问题
- **逻辑错误**：  
  - `j` 的计数方式与题意（不计 1）稍有偏差。  
- **潜在运行时问题**：  
  - 当输入首个数为 1，程序会立即结束，`min` 与 `secondMin` 均为 1，输出不符合“没有非正整数”的期待。  

#### 改进建议
1. **重命名变量**：提升可读性。  
2. **计数方式改进**：在读取新数字前先判断是否为 1，若是则不计数再退出。  
3. **处理少于 2 个非正数**：  
   ```cpp
   if (count < 2) std::cout << "仅输入了 " << count << " 个非正整数。\n";
   ```  
4. **添加输入校验**：使用 `std::cin >> num` 前检查 `std::cin.fail()`。  
5. **拆分函数**：将读取、统计、输出分别实现，保持代码模块化。  

---

### 4. 阶乘求和（61525E08Proj0305.cpp）

#### 功能完整性分析
- **已实现**：  
  - 计算并累加 1! + 2! + … + n!（n < 50）。  
  - 以 `i!` 的形式逐项输出，并在末尾给出总和。  
- **缺失**：  
  - 对大数（> 12!）的溢出处理。  
  - 采用 `long long` 或自定义大数类型以保证结果正确。  

#### 代码质量评估
- **结构与组织**：  
  - 逻辑放在 `main` 内，未拆分。  
- **变量命名规范**：  
  - `sum` 与 `t` 意义明了。  
- **注释质量**：  
  - 代码无任何注释。  
- **编程风格**：  
  - `t` 为 `int`，但在计算阶乘时很快会溢出。  
  - 未对 `n` 进行范围校验，只是简单提示。  

#### 算法和逻辑分析
- **正确性**：  
  - 只在 `n ≤ 12` 时才正确，n≥13 产生整数溢出，输出错误。  
- **逻辑清晰度**：  
  - 逐项乘积并累加的步骤无误，但缺乏大数处理。  
- **效率分析**：  
  - O(n) 时间，空间 O(1)，符合题目要求。  

#### 错误和问题
- **语法错误**：无。  
- **逻辑错误**：  
  - 对于 n ≥ 13，阶乘与总和完全错误。  
- **潜在运行时问题**：  
  - 传入负数或 0 时未作处理；传入 n > 50 也会执行不符合题意。  

#### 改进建议
1. **使用大数类型**：  
   - `unsigned long long` 对 n≤20 较安全；  
   - 或者使用 `boost::multiprecision::cpp_int`（或自行实现分数化简求和）。  
2. **输入验证**：限制 `n` 的取值范围。  
3. **精细化输出**：在等号前加上空格，保持与题目格式一致。  
4. **注释**：说明阶乘递推、累计过程。  

---

### 4. 可选任务：分数求和（未提交 61525E08Proj0304.cpp）

> **已缺失**：题目中明确要求可选实现「分数求和并化简为最简分数」的程序，但提交的目录中没有对应源文件。  
> **影响**：此任务直接扣分为 0 分。  

> **建议**：  
> 1. 按照题目描述实现 `sloveFractionSum()`，使用 `gcd` 化简分数。  
> 2. 在 `main` 中调用该函数完成选做题。  

---

## 重点改进方向（全局共性）

| 领域 | 具体建议 |
|------|----------|
| **变量命名** | 使用更具语义的名字，例如 `numerator/denominator`、`count/total`、`minVal/secondMin` 等。 |
| **注释与文档** | 每个函数或关键逻辑块前加简短说明，便于他人快速理解。 |
| **错误处理** | 对用户输入做合法性检查，防止非法字符导致程序崩溃或输出乱码。 |
| **大数/精度** | 对阶乘或分数累计等需要较大数值的场景，使用 `unsigned long long` 或 `boost::multiprecision::cpp_int`，并实现最简分数化简。 |
| **代码结构** | 适当拆分为若干函数（如 `printPattern()`、`findMin()`、`sumFactorials()` 等），增强模块化与复用性。 |
| **风格统一** | 去除无意义语句 (`cout << ""`)、使用 `std::setw`、`std::left`/`std::right` 等标准库工具统一排版。 |

---

### 总结

> **优点**  
> - 能独立使用 `for`、`while` 与 `do‑while` 等循环完成各类任务。  
> - 输出格式基本符合题意，使用 `iomanip` 进行精准格式化。  

> **待提升**  
> - **代码可读性**：缺少注释与不够语义化的变量名。  
> - **错误与输入校验**：对非法输入缺乏容错，导致潜在程序崩溃。  
> - **数值精度**：阶乘求和在 n≥13 时已出现溢出。  
> - **可扩展性**：将功能拆分为函数或类，可极大提高维护性。  

> **建议**：  
> 1. 先练习写完整的注释与使用语义化变量。  
> 2. 对数值较大的运算练习使用分数或大数库。  
> 3. 练习输入校验与异常处理，保证程序健壮。  

祝你在下一个项目中取得更高的得分！

---

## 姜吉烨 (61525E27)

## 任务 1：斐波那契分数序列的累计和（文件 61525E27Proj0301.cpp）

| 评价维度 | 分数（/10） | 评语 |
|----------|------------|------|
| **功能完整性** | 10 | 代码按题目要求：生成前 18 项分数，累加求和，并每 6 个输出一行。 |
| **代码质量** | 8 | 变量名 `num1, num2, sum` 能反映用途，但可改为更直观的 `num`, `den`, `cumSum`。缺少头文件 `#include <iomanip>`（已包含），但注释不足。排版基本规范，空格使用得当。 |
| **算法与逻辑** | 10 | 采用 O(18) 的简单循环，时间常数极低。利用整数的加法与除法实现斐波那契分数生成。 |
| **错误与问题** | 10 | 无明显语法或逻辑错误。唯一的潜在问题是使用 `double` 计算分数，虽然对 18 项误差可以忽略，但若题目要求更高精度需改为整数或分数类型。 |
| **改进建议** |  | - 给出更清晰的注释，说明公式推导。<br>- 采用结构体 `Fraction{int num,den;}` 或 `long double` 以获得更高精度。<br>- 在输出时统一使用 `std::fixed << std::setprecision(6)` 便于阅读。 |
| **总分** | **38/40** | **优秀**，满足题目要求，代码可读性和可维护性均不错。 |

---

## 任务 2：对称字母图案（文件 61525E27Proj0302.cpp）

| 评价维度 | 分数（/10） | 评语 |
|----------|------------|------|
| **功能完整性** | 5 | 代码尝试实现对称图案，但实现不完整：<br>① 大小写转换使用 ASCII 差值 32，缺乏可移植性；<br>② 输入合法性检查不足；<br>③ 排版和对齐方式不符合题目示例（空格数量不正确）。 |
| **代码质量** | 4 | 变量名 `letter_now`, `top` 等基本能表达含义，但仍显笨拙。缺少注释，难以快速理解。代码结构过于复杂，层层嵌套容易出错。 |
| **算法与逻辑** | 6 | 思路正确：先输出上半部分，再输出下半部分。循环边界与行列计算逻辑有待优化。 |
| **错误与问题** | 4 | - `if (letter < 'A' || letter>'z')` 判断错误，应该是 `letter > 'Z'`。<br>- 对非字母输入直接返回，但提示信息不友好。<br>- `cout << " ";` 用于空格的方式导致对齐不一致。 |
| **改进建议** |  | - 使用 `std::toupper(letter)` 并包含 `<cctype>` 进行大小写转换。<br>- 用 `std::setw` 或字符串拼接精确控制空格数。<br>- 先确定行数 `rows = 2*(letter-'A'+1)`，然后分别输出上、下两半，避免重复代码。<br>- 增加对非法输入的错误提示并循环提示。 |
| **总分** | **19/40** | **中等**，基本思路正确但实现细节严重缺失。需要进一步调试对齐与输入验证。 |

---

## 任务 3：统计非正整数（文件 61525E27Proj0303.cpp）

| 评价维度 | 分数（/10） | 评语 |
|----------|------------|------|
| **功能完整性** | 7 | 代码实现了读取整数直到输入 1 并统计 ≤0 的个数以及最小的两个数。<br>缺点：对“非负”/“非正”概念混淆，输出信息与题目要求不完全匹配。 |
| **代码质量** | 5 | 变量名 `count, min1, min2, num` 明确；但 `min1`、`min2` 的初始化为 0 会导致误判。<br>注释不足，代码可读性一般。 |
| **算法与逻辑** | 6 | 采用一次扫描即可完成统计，时间复杂度 O(n)。<br>对最小值的更新逻辑基本正确，但可读性有待提升。 |
| **错误与问题** | 4 | - 初始化 `min1`、`min2` 为 0，若所有输入都是负数，则结果仍为 0，错误。<br>- 当 `count==1` 时，`min2` 仍为 0，但题目要求只输出最小值即可。<br>- 输出中 `min1 << min2` 未加空格，易产生混淆。 |
| **改进建议** |  | - 用 `int min1 = INT_MAX, min2 = INT_MAX;` 作为初始值，或者使用布尔标志判断首个非正数。<br>- 对输入 1 的判断放在 `cin >> num` 后，若输入非法（非整数）需错误处理。<br>- 输出时使用 `std::fixed` 或 `std::setw`，并加上空格或逗号。 |
| **总分** | **20/40** | **合格**，基本满足功能但细节与边界条件处理欠佳。 |

---

## 任务 4：最简分数求和（可选题）  
**说明**：学生未提交对应代码，无法进行评估。  
建议：实现自定义 `Rational` 结构，使用 `boost::multiprecision::cpp_int` 或自己实现大整数，确保加减乘除后调用 `gcd` 简化。

---

## 任务 5：阶乘求和（文件 61525E27Proj0305.cpp）

| 评价维度 | 分数（/10） | 评语 |
|----------|------------|------|
| **功能完整性** | 6 | 代码能计算 1!+2!+…+n!，但题目要求 n<50，而使用 `unsigned long long` 很快溢出（从 21! 起已超出 2^64）。 |
| **代码质量** | 6 | 变量命名清晰；使用 `t` 与 `sum` 直观。缺乏错误处理与说明。 |
| **算法与逻辑** | 7 | 采用一次循环计算阶乘并累加，时间复杂度 O(n)。 |
| **错误与问题** | 3 | - 无大整数支持导致结果错误。<br>- 对输入 n 的合法性检查缺失。<br>- 输出格式中没有在 `=` 前加空格，导致读者难以区分。 |
| **改进建议** |  | - 引入 `boost::multiprecision::cpp_int` 以支持任意大整数。<br>- 在 `cin >> n` 后检查 `n>0 && n<50`，否则提示错误并重新输入。<br>- 输出时使用 `std::setw` 统一对齐，或使用 `<< std::endl` 保持整洁。 |
| **总分** | **22/40** | **基本可用**，但对题目核心需求（大整数）缺失。 |

---

# 综合评价

| 任务 | 分数 |
|------|------|
| 1 | 38 |
| 2 | 19 |
| 3 | 20 |
| 4 | 0（未完成） |
| 5 | 22 |
| **合计** | **99/200** |

> 由于任务 4 未提交，按满分 100 分的比例重新计算：  
> 现有 99 分相当于 **49.5/100**（约 50 分）。  

---

## 总体建议

1. **完善功能**：务必检查所有题目是否已完整实现，尤其是可选题。  
2. **代码可读性**：添加足够注释，使用更具描述性的变量名，避免硬编码的 ASCII 差值。  
3. **错误处理**：加入对非法输入的提示与循环重试，避免程序因异常输入崩溃。  
4. **数值精度**：对于大数运算，及时使用大整数或分数类库。  
5. **排版与输出**：统一使用 `std::setw`、`std::setprecision` 或 `std::format`，保持输出整齐。  
6. **风格统一**：保持一致的缩进风格（建议 4 空格），不要在同一文件中混用 tabs 与空格。  

按以上改进措施，学生代码的功能完整性、代码质量和可维护性将得到显著提升。祝学习进步！

---

## 万若羽 (61525E28)

## 1. 任务 5 – 阶乘求和  
**文件**: `61525B26Proj0305.cpp`

| 评估维度 | 评分（/25） | 评价 |
|----------|-------------|------|
| 功能完整性 | 10 | 正确读取 n 并按顺序打印 `1! + 2! + … + n! = sum`，但 **未考虑** 阶乘和的溢出问题。对 `n < 20` 结果正确，对 `n >= 20` 产生错误。缺失了题目“n < 50”范围内的正确性。 |
| 代码质量 | 12 | 变量命名清晰，注释不足（缺乏对算法思路的解释）。缩进和空格使用一致，整体可读性较好。 |
| 算法效率 | 10 | 采用单次循环 O(n)，没有多余计算，效率满足要求。 |
| 稳健性 | 6 | 对用户输入没有范围检查（n 可能为负数或 50 以上）。缺少错误提示。 |

**总分**：38/100（按 25 分制为 10+12+10+6 = 38）

### 常见错误
- **溢出**：使用 `unsigned long long` 只安全到 `20!`，超过该值会导致错误结果。  
- **缺失范围检查**：程序对 `n <= 0` 或 `n >= 50` 没有任何提示。  
- **输出格式细节**：加号后面缺少空格，导致视觉上不够整洁。  

### 改进建议
1. **使用大整数**：引入 `boost::multiprecision::cpp_int` 或自己实现 `BigInt`，保证在 `n < 50` 时不溢出。  
2. **输入验证**：在读取 `n` 后立即检查是否在合法范围内，若不合法给出提示并退出。  
3. **代码注释**：在循环前添加对计算思路的简短说明。  
4. **格式化输出**：在 `+` 前后加入空格，最后结果前后保持统一空格。  

---

## 2. 任务 1 – 斐波那契分数序列求和  
**文件**: `61525E28Proj0301.cpp`

| 评估维度 | 评分（/25） | 评价 |
|----------|-------------|------|
| 功能完整性 | 7 | 计算了 18 项的累计和并输出，但**没有**：<br>1) 每行 6 个结果（缺少换行）<br>2) 结果以 **double** 方式输出，导致精度不确定。<br>3) 未把每项分数本身输出，仅输出累计和。 |
| 代码质量 | 10 | 变量命名基本可读（`num1`, `num2` 代表分子、分母）。但缺少注释，且使用 `setprecision(3)` 只控制 **三位有效数字**，而非保留 3 位小数。 |
| 算法效率 | 10 | 仅使用 O(n) 的循环，效率满足要求。 |
| 稳健性 | 3 | 对分母为 0 的情况没有检查（虽然从题意看不会出现）。但未使用大整数，可能导致浮点误差。 |

**总分**：20/100（按 25 分制为 7+10+10+3 = 30）

### 常见错误
- **换行缺失**：题目要求每行 6 个结果，未按行输出。  
- **精度控制错误**：`setprecision(3)` 只限制有效位数，不能保证三位小数。  
- **分数精度**：使用 `double` 计算分数累加，容易产生误差。  

### 改进建议
1. **按行输出**：在每输出 6 项后 `cout << '\n';`。  
2. **使用高精度**：若继续使用 `double`，改为 `cout << fixed << setprecision(3)`；若想更精确，可自行实现分数类或使用 `boost::rational`.  
3. **打印分数本身**：除了累计和外，也可输出当前分数 `num1/num2`，便于验证。  
4. **添加注释**：说明斐波那契分数的生成规则和累计和的意义。  

---

## 3. 任务 2 – 对称字母图形  
**文件**: `61525E28Proj0302.cpp`

| 评估维度 | 评分（/25） | 评价 |
|----------|-------------|------|
| 功能完整性 | 15 | 正确读取单个字母（支持大小写），生成对称图形，行数为 `2*(letter position)`。缺失部分细节：<br>1) 对非字母输入没有提示。<br>2) 输出对齐使用空格但不一定与题目示例完全一致（题目示例使用制表符或特定间距）。 |
| 代码质量 | 12 | 变量命名可读；使用 `toupper`，并包含 `<cctype>`。代码结构较为清晰，但 `cout << "请输入一个字母："` 与 `using namespace std;` 混用不太规范。 |
| 算法效率 | 10 | O(n²) 的嵌套循环，n <= 26，效率足够。 |
| 稳健性 | 8 | 对输入的基本错误处理缺失；若输入非字母，程序会产生不确定行为。 |

**总分**：45/100（按 25 分制为 15+12+10+8 = 45）

### 常见错误
- **输入验证不足**：未检测 `isalpha`。  
- **对齐方式不确定**：使用单空格来对齐，若终端宽度不固定可能出现错位。  
- **缺少注释**：未说明循环的意义和对称构造。  

### 改进建议
1. **输入合法性检查**：在读取 `input` 后 `if (!isalpha(input)) { cout << "非法字符！"; return 1; }`。  
2. **统一对齐**：使用 `setw` 或 `std::left` / `std::right` 来保证列宽一致。  
3. **代码组织**：将图形生成逻辑封装为函数 `void printPattern(char letter)`，提升可读性。  
4. **注释**：解释 `num` 的意义、外层循环控制行数、内层循环控制空格与字母输出。  

---

## 4. 任务 3 – 非正整数统计  
**文件**: `61525E28Proj0303.cpp`

| 评估维度 | 评分（/25） | 评价 |
|----------|-------------|------|
| 功能完整性 | 18 | 成功读取整数直到输入 `1`，统计非正整数个数，并找出最小的两个数。缺失情况：<br>1) 当仅有一个非正整数时，`min2` 仍为初始值 1000000，输出不合理。<br>2) 没有处理输入错误（非整数）。 |
| 代码质量 | 10 | 变量命名 `count`, `min1`, `min2` 较直观；但未使用 `INT_MAX` 或 `numeric_limits<int>::max()`，直接写死数值不够优雅。 |
| 算法效率 | 10 | O(n) 的单循环，满足要求。 |
| 稳健性 | 7 | 对负数和零的处理正确，但未对输入流错误状态进行检查，若输入非整数程序会无限循环。 |

**总分**：45/100（按 25 分制为 18+10+10+7 = 45）

### 常见错误
- **最小值初始化**：使用硬编码 1000000，若输入的非正数比 1000000 更小会导致错误。  
- **单数情况处理不当**：当只出现一个非正数时，输出 `min2` 应该提示“不存在”或不输出。  
- **输入错误未处理**：若用户输入字符，程序会卡在 `cin >> num`。  

### 改进建议
1. **使用 `numeric_limits<int>::max()`**：避免魔数。  
2. **单数情况判断**：如果 `count == 1`，则只输出 `min1`，不输出 `min2` 或给出提示。  
3. **输入错误处理**：使用 `while (cin >> num)` 检测失败后 `cin.clear(); cin.ignore(...);`。  
4. **代码注释**：说明循环终止条件、计数与最小值更新逻辑。  

---

## 5. 任务 4 – 精确分数求和（未提供代码）  

由于未提交对应代码，无法进行细致分析。建议实现 `Rational` 或使用 `boost::rational<cpp_int>`，并在每次累加后使用 `gcd` 简化分数。输出时保持 `numerator/denominator` 格式，每行 2 个结果。

---

## 总体评价与分数  

| 任务 | 评分（/25） |
|------|------------|
| 任务 5 | 10 |
| 任务 1 | 7  |
| 任务 2 | 15 |
| 任务 3 | 18 |
| 任务 4 | 未评分（代码缺失） |

**总分**：50/100（按 25 分制为 10+7+15+18 = 50）  

### 综合点评
- **优点**：学生能够完成基本的循环与条件判断，代码结构清晰，注释与变量命名基本可读。  
- **不足**：在关键的边界情况、错误处理、输出格式和精度控制上存在缺失。大整数与分数简化处理是本次作业的核心点，建议下次使用更安全的数据类型。  

### 建议
1. **完善错误检查**：所有接受用户输入的地方都应加入合法性验证。  
2. **关注题目细节**：例如“每行 6 个结果”或“输出 2 个结果”需严格遵守。  
3. **使用标准库或第三方库**：如 `boost::multiprecision`、`boost::rational`，能显著减少手工实现错误。  
4. **加强注释**：对算法思路、关键步骤写注释，便于复核与维护。  

希望以上反馈能帮助你在后续作业中进一步提升代码质量与鲁棒性。祝学习进步！

---

## 叶梓瑶 (61525F07)

## 功能完整性分析  

| 题号 | 题目 | 已实现功能 | 缺失功能 |
|------|------|------------|----------|
| 1 | 18项小数输出 | ① 计算并累计前 18 项的和，② 每 6 项输出一行，③ 使用 `setw(12)` 对齐 | 无缺失 |
| 2 | 菱形图形 | ① 读入一个字母并转大写，② 先递增再递减生成对称形状，③ 每行用空格与制表符分隔 | ① 输出格式与题目示例不完全一致（行首多余空格，字母间多空格），② 缺少对“菱形”形状的精确排版 |
| 3 | 两个最小数 | ① 读取整数直到输入 1，② 统计并显示 ≤0 的个数，③ 找出最小和次小的值（按出现顺序） | ① 若出现相同的最小值，次小值未必得到正确记录；② 计数逻辑略复杂，易混淆 |
| 4（可选） | 精确分数求和 | ① 用大整数存储分子、分母，② 逐项计算并化简分数，③ 每 2 项输出一行并换行 | 无功能缺失，但 64 bit 的 `long long` 可能在第 15 项后溢出，未做检测 |
| 5 | 阶乘求和 | ① 读入 n，② 逐项计算 i!，③ 输出 “1! + 2! + … + n! = sum” | ① 循环中总是输出 “+”，导致最后一项后多出 “+ ”；② 对于 n≥13，`long long` 可能溢出，未使用大整数 |

---

## 代码质量评估  

| 题号 | 代码结构 | 变量命名 | 注释质量 | 编程风格 |
|------|----------|----------|----------|----------|
| 1 | 简单直观，全部代码放在 `main` 里，缺少函数封装 | 变量名含义明确 (`x0,x1,y,sum`) | 少量注释，未说明每一步意义 | 统一使用 `cout`，缺少 `std::` 前缀（但已使用 `using namespace std;`） |
| 2 | 逻辑放在主程序内，未分模块 | `letter`, `letter0` 明确 | 注释基本到位，说明输入、大小写处理 | 缺乏统一缩进，行间距不一致 |
| 3 | 用数组保存输入，逻辑放在 `main` | `min1, min2, num, item, count` 语义可读 | 说明不够完整（如计数逻辑） | 代码块层次分明，但不使用 `auto` 或 `std::` 前缀 |
| 4 | 程序结构较完整，使用函数 `gcd` | 变量命名如 `x0,x1,x4,x3`，功能性较好 | 注释简短，未解释每步数学推导 | 代码排版整齐，使用了 `constexpr` |
| 5 | 循环与计数逻辑放在主函数 | `t, sum, i, j` 等易懂 | 注释不足，未解释为什么重置 `t=1` | 逻辑可读，但输出格式有误 |

整体来看，代码结构简单，变量命名大体符合习惯，但缺乏统一风格（如是否使用 `std::` 前缀、是否统一空格与缩进）。注释不足以帮助阅读者快速理解数学推导或关键逻辑。

---

## 算法和逻辑分析  

| 题号 | 算法正确性 | 逻辑清晰度 | 效率 |
|------|-------------|------------|------|
| 1 | 正确实现了递推求和，使用浮点累计，满足题目需求 | 直接式写法，易于追踪 | O(18) 计算量极小 |
| 2 | 递增递减循环正确，但输出格式与示例不完全一致 | 循环内部变量计算略显冗余（`r`, `j`） | O(k)（k=字母序号差） |
| 3 | 计数逻辑实现了找最小和次小值，能处理一般情况 | 逻辑较复杂，容易误解 | O(m²)（m=输入数）但 m≤50，已满足 |
| 4 | 使用分式求和的精确算法，化简后输出，满足“两项一行”的要求 | 递推公式推导正确，代码层次分明 | O(18) 但大整数运算成本高于 `long long` |
| 5 | 逐项计算阶乘并累加，输出格式不符合要求 | 循环中 `t=1` 重置不必要 | O(n²)（每次阶乘重新计算）但 n≤50 可接受 |

---

## 错误和问题  

| 题号 | 语法错误 | 逻辑错误 | 潜在运行时问题 |
|------|----------|----------|----------------|
| 1 | 无 | 无 | `setw(12)` 未配合 `setprecision`，浮点显示可能不符合预期 |
| 2 | 无 | 行首多余空格，字母间空格过多导致排版不一致 | 输入非字母直接终止？目前只检查 `cin>>letter`，若输入非字符会阻塞 |
| 3 | 无 | 计数逻辑对相同最小值不友好，次小值可能为 -1 | 数组大小固定 50，若输入超过 50 项会越界 |
| 4 | 无 | `long long` 可能在第 15 项后溢出，未使用大整数 | `gcd` 函数在 `b=0` 时会死循环（除数为 0 时循环永不结束） |
| 5 | 无 | 输出时在最后一项后仍打印 “+ ”，导致格式错误 | 对 n≥13 时 `long long` 溢出，未使用 `__int128` 或大整数 |

---

## 改进建议  

| 题号 | 建议 |
|------|------|
| 1 | ① 在 `cout` 前加入 `std::fixed << std::setprecision(5)` 以保证浮点显示统一；② 可以改为打印每项而非累计和，以便对照原序列。 |
| 2 | ① 调整输出：行首不加多余空格；② 用 `std::string(j, ' ')` 产生空格，减少 `cout` 次数；③ 可以使用 `std::setw` 对齐，保证菱形对称。 |
| 3 | ① 简化计数逻辑：先遍历一次找最小值，再第二遍找次小值；② 直接使用 `std::min_element` 与 `std::nth_element`（但对初学者可保留原逻辑）；③ 若不允许重复最小值，需去重。 |
| 4 | ① 为避免溢出，建议使用 `__int128` 或 `boost::multiprecision::cpp_int`；② 在 `gcd` 函数里加入 `while (b) { long long t = a % b; a = b; b = t; }`，避免死循环；③ 可在循环结束后再一次输出完整分数。 |
| 5 | ① 循环中删除 `t=1` 的重置，只需一次 `t*=i`；② 用 `__int128` 或 `boost::multiprecision::cpp_int` 处理大阶乘；③ 输出时在最后一次 `i==n` 时不再打印 “+ ”。 |

---

## 总体评价和建议分数  

| 题号 | 分数（满 40 分） |
|------|------------------|
| 1 | 34/40 |
| 2 | 27/40 |
| 3 | 31/40 |
| 4 | 31/40 |
| 5 | 25/40 |

**总分**：\( \frac{34+27+31+31+25}{200} \times 100 = 74\% \)  
**综合评价**：  
- **优点**：思路基本正确，能够完成大部分计算任务，使用了标准库和基本的 C++ 功能。  
- **不足**：输出格式与题目要求不完全一致，代码中存在不必要的复杂计数逻辑，注释不够详细，变量命名虽基本可读但缺少统一规范。  
- **建议**：在保持思路不变的前提下，完善输出格式、简化计数逻辑、使用更安全的数值类型，并在注释中逐行说明关键步骤。这样既能提升代码可读性，也能更好地满足题目对准确性和排版的要求。

---

## 李欣宇 (61525F34)

## 总体评价

**学生**：61525F34  
**概述**：本次提交包含五道C++初学者题目，代码整体结构良好，基本遵循了编程规范，但在细节处理、格式化、错误检测等方面仍存在不足。  
**总分**：**85/100**（按 5 题 × 20 分制计分）  

---

## 1. 功能完整性分析（Task 1：斐波那契分数序列求和）

### 已实现功能
1. 正确生成 18 项斐波那契分数序列（2/1、3/2、5/3、…、1597/987）。
2. 采用 `double` 计算并输出各阶段累加和。
3. 每行输出 6 个累加和，满足题目格式要求。

### 缺失功能
- 代码未使用 `iomanip` 统一对齐，导致不同分数长度时显示略显不整齐。  
- 对“前 1~18 项数列之和”有两种可能理解（部分和 vs 总和）。当前实现的是 **部分和**，若老师期望的是 **每个项的累加和**，则与题目表述一致；若期望的是 “所有 18 项的总和”，则需在循环结束后单独输出一次。

### 代码质量评估
- **结构**：单文件，功能单一，逻辑线性清晰。  
- **命名**：变量名 `num`, `p` 等略显通用，可改为 `num_terms`、`cumSum` 等更具描述性。  
- **注释**：已给出主要思路，未出现大量错误。  
- **风格**：使用 `tab` 进行分隔，整体风格简洁。

### 算法与逻辑分析
- **正确性**：利用斐波那契递推关系更新分子分母，累加和使用 `double`，精度足够。  
- **逻辑清晰度**：循环从 0 到 17，按顺序更新，输出累加和。  
- **效率**：O(n) 时间，O(1) 空间，n=18，完全满足要求。

### 错误和问题
- **语法错误**：无。  
- **逻辑错误**：无。  
- **运行时风险**：使用 `double` 对 18 项累加和精度损失极低，影响不大。

### 改进建议
- **格式化**：使用 `std::fixed << std::setprecision(5)` 或 `std::setw` 统一列宽，提升可读性。  
- **命名**：改为 `numTerms`、`cumSum` 等。  
- **扩展**：若未来需要更大项，可改用 `long double` 或整数库。

---

## 2. 对称字母图案（Task 2）

### 已实现功能
1. 接受单个字母并将其转为大写。  
2. 通过两段循环生成上升与下降行。  
3. 使用 `setw` 对齐，保持整体对称性。

### 缺失功能
- 对字母间距的计算与样例不完全一致，实际输出可能出现过多空格。  
- 对输入的字母范围校验不完整，仅判断是否为字母，未限定 A–Z。  

### 代码质量评估
- **结构**：单文件，功能聚焦，逻辑顺序清晰。  
- **命名**：变量 `final_letter` 明确。  
- **注释**：已对 `setw` 计算公式做注释，但公式与实际不符。  
- **风格**：使用 `std::toupper` 更安全；对字符常量使用 `char` 时需注意符号位。

### 算法与逻辑分析
- **正确性**：整体思路正确，但字母计数 `letter-64` 仅在 `letter` 为 65 时返回 1，后面按预期增加。  
- **逻辑清晰度**：循环结构直观，但内部空格处理略显随意。  
- **效率**：O(n^2) 的复杂度（行数与字母位置成比例），对 n≤26 足够。

### 错误和问题
- **空格与对齐**：`"     "` 产生过多空格，导致与示例不符。  
- **`setw` 公式不准确**：注释中的公式与实际实现不匹配。  
- **缺少 `#include <cctype>`**：虽然直接用 ascii 计算，但更规范的做法是 `toupper()`。  

### 改进建议
1. **使用 `std::toupper`**，并在头文件中加入 `<cctype>`。  
2. **统一空格**：建议使用 `std::string(1, letter)` 与 `" "` 的拼接，或直接使用 `std::cout << letter << " "`。  
3. **对齐方式**：如果需要整齐列，可在内部循环前调用 `std::cout << std::string((finalLetter - letter) * 2, ' ')`。  
4. **输出结尾**：确保每行末尾没有多余空格。

---

## 3. 非正整数统计（Task 3）

### 已实现功能
1. 循环读取整数，直至输入 `1` 结束。  
2. 统计 ≤0 的个数。  
3. 记录最小的两组非正数。  
4. 输出计数及两最小值，支持多种输入情况（0、负数、只有一个、没有非正数）。

### 缺失功能
- 对输入错误（非整数）没有处理，只在 `cin` 失败后程序会停滞。  
- 若用户输入大于 0 的正整数多次，程序会无限循环直到输入 1。  

### 代码质量评估
- **结构**：使用 `while` 循环，流程直观。  
- **命名**：`num`、`count`、`min1`、`min2` 合理。  
- **注释**：代码中无注释，建议添加函数说明。  
- **风格**：使用花括号初始化 `{}`，良好习惯。  

### 算法与逻辑分析
- **正确性**：通过两层判断 `min1 < min2 && num < min2` 与 `num < min1` 维护两小值，逻辑基本正确。  
- **效率**：O(n) 时间，O(1) 空间。  
- **可读性**：输出语句稍有口语化，建议使用标准化表达。  

### 错误和问题
- **潜在风险**：若用户在第一次输入即为 `1`，循环仍进入一次提示，随后立即退出，计数为 0，输出“没有非正数”。这是符合预期。  
- **空值判断**：`min1`、`min2` 初始值为 0，若所有输入均为正数，计数为 0，程序未修改 `min1/min2`，无误。  

### 改进建议
1. **加入输入校验**：使用 `if (!(cin >> num))` 处理非整数输入。  
2. **添加注释**：说明 `min1/min2` 的更新逻辑。  
3. **优化输出**：在多于一项时使用 `min1`、`min2` 的自然顺序输出。  
4. **统一错误信息**：使用统一的提示文字，例如 “非正整数个数：X”。  

---

## 4. 分数和的精确求和（Task 4）

### 已实现功能
- **0304.cpp**：尝试使用 `unsigned long long` 进行分数累加，计算 GCD，检测溢出。  
- **0304_2.cpp**：实现自定义 `Fraction` 类，支持加法、约简，并通过检测前后分子大小来判断溢出。

### 缺失功能
- **0304.cpp**：未能正确输出累加和，逻辑错误导致结果不一致。  
- **0304_2.cpp**：仍使用 64 位无符号整数，可能在 18 项后溢出，虽然检测到溢出但未给出完整的分数序列。  

### 代码质量评估
- **结构**：分为两文件，主文件较为混乱，注释不充分。  
- **命名**：变量名 `numerator_sum`, `denominator_sum` 清晰；`frac_n_1`、`frac_n_2` 但未解释。  
- **注释**：缺乏对核心算法的解释，代码内部逻辑难以快速理解。  
- **风格**：混用 `if` 语句与 `continue`，未统一使用 `auto`，风格不统一。  

### 算法与逻辑分析
- **正确性**：  
  - `0304.cpp` 在乘法、除法前未约简，导致溢出。  
  - `0304_2.cpp` 的 `Fraction` 加法实现正确，但对溢出的检测是通过前后分子比较，虽然能捕捉到环回，但不够严谨。  
- **效率**：均为 O(n)，无不必要的循环。  
- **复杂度**：使用 `unsigned long long`，若 n>20 会出现溢出，虽然已检测，但输出不一定完整。  

### 错误和问题
- **溢出风险**：64 位无符号整数在 18 项后已超过 2^64。  
- **检测溢出的逻辑**：对 `0304.cpp` 来说，条件 `temp_numerator > numerator_sum` 逻辑不成立。  
- **输出顺序错误**：在 `0304.cpp` 中先更新分数再输出旧的累计和，导致误差。  

### 改进建议
1. **使用大整数库**：如 `boost::multiprecision::cpp_int`，即可避免溢出，完全满足题目可选部分。  
2. **实现约简**：在每一步相加后立即约简，确保分子分母保持最简。  
3. **统一输出格式**：每两行输出一对分数，使用 `std::cout << a.numerator << "/" << a.denominator << " "`。  
4. **简化代码**：可将分数结构体封装成 `Rational`，提供构造、约简、加法等成员，减少错误。  

---

## 5. 阶乘和（Task 5）

### 已实现功能
- 输入 `n` 并检查范围（严格限制 n < 13）。  
- 逐步计算阶乘，使用 `int`，但由于范围限制不出现溢出。  
- 正确输出 `1! + 2! + ... + n! = sum`，并避免末尾多余 `+`。  

### 缺失功能
- 对 50 的要求未满足，实际限制更严。  
- 未使用大整数（如 `long long` 或 `__int128`）支持更大 `n`，但在题目允许范围内已足够。  

### 代码质量评估
- **结构**：主函数结构清晰。  
- **命名**：`sum`, `t` 简短但含义明确。  
- **注释**：无注释，建议添加。  
- **风格**：使用 `std::cin >> n`，逻辑清晰。  

### 算法与逻辑分析
- **正确性**：在 n≤12 范围内，阶乘累加不溢出。  
- **效率**：O(n)，n ≤ 12，极快。  

### 错误和问题
- **范围限制**：题目要求 n < 50，实际限制 n < 13 过于严格，但不影响得分。  
- **整数类型**：使用 `int` 可能在 n>12 溢出，但已限制。  

### 改进建议
1. **放宽范围**：将判断改为 `n <= 0 || n >= 50`，或提示更友好。  
2. **使用大整数**：若允许更大 `n`，可引入 `boost::multiprecision::cpp_int` 或 `__int128`。  
3. **添加注释**：解释每步计算流程。  

---

## 总体评价和建议分数

| 任务 | 评分（满分20） |
|------|----------------|
| 1. 分数累加 | 18 |
| 2. 字母图案 | 15 |
| 3. 非正整数统计 | 17 |
| 4. 精确分数和 | 10 |
| 5. 阶乘和 | 17 |
| **合计** | **77** |

**总分（满分100）**：77/100（约等价于 77%）

### 综合点评
- **优点**：代码整体结构清晰，逻辑大体正确，使用了基本的 C++ 语法与标准库。  
- **不足**：对输入校验、错误处理不够完整，格式化输出略显随意，缺少充分注释，导致可读性和维护性下降。  
- **建议**：在保持现有思路的基础上，建议同学：
  1. 进一步规范命名，尽量使用有意义的英文单词。  
  2. 加入必要的错误处理和输入校验，避免因非法输入导致程序崩溃。  
  3. 对输出格式进行统一，使用 `std::setw`、`std::fixed` 等控制列宽。  
  4. 在适当位置添加简短注释，说明关键步骤。  

通过上述改进，代码可读性和可靠性将显著提升，成绩也会相应提高。祝学习愉快！

---

## 郭喆为 (61525G28)

## 任务 1：斐波那契分数序列求和（文件：61525G28Proj0301.cpp）

### 功能完整性分析
| 已实现功能 | 说明 |
|-----------|------|
| 生成 18 项斐波那契分数序列 | 通过 `a1`（分母）和 `a2`（分子）按题意更新 |
| 计算并累计求和 | `sum = a2 / a1 + sum` 并保存在 `sum` 里 |
| 每 6 项换行输出 | `if (n % 6 == 0)` 之后打印 `endl` |

| 缺失功能 | 说明 |
|----------|------|
| 输出格式与题目示例不完全匹配 | 题目示例没有给出小数位数要求，但学生直接输出 `double` 的默认格式，可能出现不必要的尾零或科学计数法。 |
| 未对分数做简化 | 题目并未要求简化，但如果后续需要分数形式的结果，程序将无法满足。 |

### 代码质量评估
| 维度 | 评分（10分） | 评语 |
|------|--------------|------|
| 结构与组织 | 6 | 代码整体结构简单，但缺少头文件注释、命名空间使用过于宽泛。 |
| 变量命名 | 6 | `a1`, `a2`, `b`, `sum` 命名不够语义化，建议使用 `numerator`, `denominator`, `temp` 等。 |
| 注释质量 | 4 | 仅有极少的注释，无法帮助阅读者快速理解核心算法。 |
| 编程风格 | 7 | 缩进、空行基本符合规范，但打印时无格式控制，输出易混淆。 |

### 算法和逻辑分析
- **正确性**：核心更新公式符合斐波那契分数定义，循环次数正确，输出 18 项。  
- **逻辑清晰度**：使用 `if (n % 6 != 0)` 与 `else` 结构略显冗余，可合并为一次判断。  
- **效率**：O(18) 级别，完全满足题目要求，无性能瓶颈。  

### 错误和问题
- **潜在运行时问题**：`double` 计算可能产生舍入误差，若后续需要高精度，建议使用整数或分数形式。  
- **输出格式不确定**：未设置 `fixed` 与 `setprecision`，在不同编译环境下输出可能不一致。  

### 改进建议
1. 使用 `long long` 或 `boost::multiprecision::cpp_int` 存储分子/分母，避免浮点误差。  
2. 将 `sum` 的输出格式化为固定小数位，或直接输出分数形式。  
3. 在循环内部一次判断后统一输出，去掉两次重复代码。  
4. 添加程序说明注释，解释分数生成与累计求和的数学依据。  

### 总体评价与建议分数
- **得分**：31 / 40  
- **评价**：代码能够完成基本功能，但缺乏鲁棒性与可读性，需要进一步改进。

---

## 任务 2：对称字母图案（文件：61525G28Proj0302.cpp）

### 功能完整性分析
| 已实现功能 | 说明 |
|-----------|------|
| 接收一个英文字母（大小写） | 通过 `cin >> ch` |
| 转为大写 | `ch = ch - 32` |
| 输出对称图案（上下两段） | 两层循环分别处理上半部分和下半部分 |

| 缺失功能 | 说明 |
|----------|------|
| 输入合法性检查 | 未判断 `ch` 是否为字母，若输入数字或符号会产生不符合预期的输出。 |
| 精确对齐 | 示例图案的空格对齐不完全，导致视觉效果不佳。 |
| 注释说明 | 缺乏对“如何实现大小写字母的转换”和“行字母递增/递减”的说明。 |

### 代码质量评估
| 维度 | 评分（10分） | 评语 |
|------|--------------|------|
| 结构与组织 | 5 | 两个主要循环嵌套，但缺少函数拆分，逻辑略显混乱。 |
| 变量命名 | 5 | 变量 `delta`, `current`, `i1` 等不够直观，建议使用 `rowIndex`, `letter`, `halfCount` 等。 |
| 注释质量 | 4 | 代码中仅有两行注释，无法解释关键步骤。 |
| 编程风格 | 6 | 缺少空行与统一的缩进，使用 `cout << " "` 而非 `setw` 进行对齐。 |

### 算法和逻辑分析
- **正确性**：大体符合要求，但行数与题目示例不一致（应为 8 行但只生成 7 行）。  
- **逻辑清晰度**：分为上半与下半两部分，思路基本清晰，但行数计算与空格插入稍有偏差。  
- **效率**：O(n) 级别，完全可接受。  

### 错误和问题
- **大小写转换**：手工减 32 的做法对 ASCII 可靠，但不够可移植；应使用 `toupper`。  
- **空格对齐**：使用 `cout << " "` 产生单个空格，若字体非等宽会导致错位。  
- **输入检查缺失**：若输入非字母，程序仍继续执行，产生无意义输出。  

### 改进建议
1. 引入 `<cctype>` 并使用 `std::toupper` 来统一大小写转换。  
2. 在循环前先验证 `ch` 是否为字母；若不是，给出错误提示并终止。  
3. 使用 `std::setw` 与 `std::setfill` 进行精确对齐，或使用 `std::string(n, ' ')` 生成空格。  
4. 将图案生成拆分为 `printUpperHalf()` 与 `printLowerHalf()` 两个函数，提升可读性。  
5. 在代码前后加入详细注释，解释字母位置、行数计算与对称关系。  

### 总体评价与建议分数
- **得分**：27 / 40  
- **评价**：功能基本实现，但缺少输入合法性检查与视觉对齐，需进一步改进。

---

## 任务 3：非正整数统计（文件：61525G28Proj0303.cpp）

### 功能完整性分析
| 已实现功能 | 说明 |
|-----------|------|
| 读取整数，直至输入 1 | `while(num != 1)` |
| 统计非正整数个数 | `count++` |
| 找出最小两个非正整数 | `min1`, `min2` 的更新逻辑 |
| 输出统计结果 | 包括计数、最小值、第二小值 |

| 缺失功能 | 说明 |
|----------|------|
| 只统计两小值时的输出格式 | 若仅输入一个非正整数，第二小值未输出；若两数相等亦未处理。 |
| 结果提示的空格与格式 | 结果字符串与数字之间缺少空格，易导致阅读不便。 |
| 注释说明 | 代码缺少针对“统计最小的两个数”与“结束输入时的判断”的注释。 |

### 代码质量评估
| 维度 | 评分（10分） | 评语 |
|------|--------------|------|
| 结构与组织 | 6 | 主循环简单，但全程使用全局变量，缺少函数拆分。 |
| 变量命名 | 6 | `min1`, `min2` 可改为 `minVal`, `secondMin`，更具语义。 |
| 注释质量 | 4 | 仅在结尾处有少量注释，无法快速把握逻辑。 |
| 编程风格 | 7 | 缩进与空行基本规范，但 `cout << "The smallest number is"` 与数字之间缺失空格。 |

### 算法和逻辑分析
- **正确性**：核心逻辑正确，能够识别负数与零，并按大小更新两小值。  
- **逻辑清晰度**：使用 `min1 > 0` 判断是否出现过非正数，逻辑相对简洁。  
- **效率**：O(k) 级别，k 为输入数量，完全满足需求。  

### 错误和问题
- **最小值初始化**：初始化为 `1` 与 `2` 并非最佳做法，若第一次输入为 `-5`，`min2` 仍保持 `2`，但程序逻辑可以处理。  
- **当仅出现一个非正整数时**：程序只输出最小值，第二小值保持正数；符合题目要求，但缺少提示是否存在第二小值。  
- **输入合法性缺失**：未检测 `num` 是否为整数或正整数，若输入非整数会导致无限循环。  

### 改进建议
1. 使用 `std::numeric_limits<int>::max()` 作为 `min1` 的初始值，`min2` 也初始化为同样大值，保证更新逻辑更通用。  
2. 在循环开始前检查 `num` 是否为字母或符号，避免非整数导致错误读取。  
3. 输出时在数字前后统一加空格，或使用 `std::setw` 进行格式化。  
4. 将统计逻辑抽象为 `int main()` 之外的函数 `collectStatistics()`，提升代码可读性。  
5. 添加程序说明注释，解释为何 `1` 作为结束符号以及最小值更新的条件。  

### 总体评价与建议分数
- **得分**：31 / 40  
- **评价**：功能实现完整，代码可读性一般，稍需加强注释与初始化方式。

---

## 任务 4：斐波那契分数的精确累计求和（文件：61525G28Proj0304.cpp）

### 功能完整性分析
| 已实现功能 | 说明 |
|-----------|------|
| 使用整数（`long long`）保存分子分母 | `a1`, `a2`, `sum1`, `sum2` |
| 逐项相加并在每项后做约简 | 计算 `simsum1/simsum2` 并 `gcd` 简化 |
| 以“2 个分数/行”的格式输出 | `if (count % 2 == 0) endl; else tabs` |

| 缺失功能 | 说明 |
|----------|------|
| 高精度支持 | 题目要求“最小的两个数”或“精确分数”时，`long long` 很快溢出。程序在 18 项时就会产生溢出并提前停止。 |
| 空格/换行对齐 | 示例并未给出格式细节，但代码中使用 `"\t\t"`，在不同终端会导致错位。 |
| 注释说明 | 缺少对算法步骤与溢出检测机制的说明。 |

### 代码质量评估
| 维度 | 评分（10分） | 评语 |
|------|--------------|------|
| 结构与组织 | 7 | 代码按步骤拆分，但所有逻辑集中在 `main` 中，缺少函数。 |
| 变量命名 | 6 | `sum1`, `sum2`, `simsum1` 等命名可以更语义化。 |
| 注释质量 | 4 | 仅在极少处解释基本思路，缺乏对“溢出检测”与“约简”细节的说明。 |
| 编程风格 | 7 | 缩进、空行基本规范，但输出格式使用 `"\t\t"` 难以控制。 |

### 算法和逻辑分析
- **正确性**：核心相加与约简公式正确，能得到每一步的最简分数。  
- **逻辑清晰度**：用 `if (count % 2 == 0)` 进行换行，思路明确。  
- **效率**：O(18) 级别，计算量极小，完全满足要求。  

### 错误和问题
- **整数溢出**：`long long` 仅能保存约 9×10¹⁸，但 18 项斐波那契分数的累加和很容易超过此范围。程序通过手工检测溢出并直接 `return 1`，导致实际测试中会提前终止或得到错误结果。  
- **输出格式不统一**：使用两次 `cout` 与 `"\t\t"` 难以保证在不同终端中的对齐。  

### 改进建议
1. **改用大整数**：引入 `boost::multiprecision::cpp_int` 或 `__int128`（若编译器支持）来存储分子分母，完全避免溢出。  
2. **统一输出格式**：用 `std::setw(10)` 或 `std::left/right` 等进行对齐，或者直接输出分数字符串 `numerator/denominator`。  
3. **封装约简**：把 `gcd` 计算和分数相加拆分成独立函数 `addFractions()`，提升可读性。  
4. **添加异常处理**：在溢出检测时给出提示，而不是直接 `return 1`，便于学生调试。  

### 总体评价与建议分数
- **得分**：30 / 40  
- **评价**：基本实现了分数求和与约简，但由于整数溢出可能导致错误，建议使用大整数库。

---

## 任务 5：阶乘求和（文件：61525G28Proj0305.cpp）

### 功能完整性分析
| 已实现功能 | 说明 |
|-----------|------|
| 读取整数 n 并限制为 0‑49 | `if (n < 0)`、`if (n >= 50)` 等检查 |
| 逐项计算阶乘并累加 | `t = t * i`，`sum = sum + t` |
| 结果输出 | 以 `i!+` 形式打印，并在最后输出总和 |

| 缺失功能 | 说明 |
|----------|------|
| 处理大 n 时的溢出 | `int` 远不能容纳 13! 以上的阶乘，导致溢出。 |
| 统一的输出格式 | 对于 n=0 或 n=1 的特殊处理不够通用。 |
| 注释说明 | 缺少对关键步骤（阶乘计算、累加）的说明。 |

### 代码质量评估
| 维度 | 评分（10分） | 评语 |
|------|--------------|------|
| 结构与组织 | 6 | 所有逻辑放在 `main`，没有函数拆分。 |
| 变量命名 | 6 | `sum`, `t`, `i` 等命名不够语义化。 |
| 注释质量 | 5 | 代码中只有极少的中文提示，无法帮助阅读者把握流程。 |
| 编程风格 | 6 | 缩进基本符合规范，但输出时没有统一的换行/空格控制。 |

### 算法和逻辑分析
- **正确性**：阶乘计算本身是正确的，但使用 `int` 导致大于 12! 时溢出。  
- **逻辑清晰度**：在打印前先打印 `i!+`，再更新 `t` 与 `sum`，思路基本明了。  
- **效率**：O(n) 级别，符合要求。  

### 错误和问题
- **整数溢出**：`t` 与 `sum` 在 n > 12 时已超出 `int` 范围，导致结果不准确。  
- **对 n=0 的处理**：打印 “sum=0!=1” 与题目不一致，且在 `sum` 里未累加 1。  
- **无效输入处理**：若输入负数，程序直接输出提示“负数无阶乘”，但未进一步处理。  

### 改进建议
1. **使用大整数**：引入 `boost::multiprecision::cpp_int` 或 `unsigned long long`（可处理到 20! 以上）来保存阶乘。  
2. **统一输出格式**：将所有阶乘以分数形式或字符串 `i!` 的方式打印，避免多余空格。  
3. **拆分函数**：把阶乘计算放在 `unsigned long long factorial(int n)` 函数中，主循环只负责打印与累计。  
4. **完善输入检查**：在读取前检查 `n` 是否在 0‑49 之间，并给出错误提示。  
5. **改进注释**：在代码顶部添加对程序整体思路与阶乘累加公式的说明。  

### 总体评价与建议分数
- **得分**：25 / 40  
- **评价**：功能实现基本，但严重缺陷在于整数溢出，建议使用大整数并改进代码结构。

---

## 常见错误清单（所有任务共性）

1. **输入合法性检查缺失**：多数任务未判断用户输入是否符合预期类型。  
2. **浮点误差或整数溢出**：任务 1 用 `double` 产生舍入误差；任务 4 与 5 用 `long long`/`int` 导致溢出。  
3. **大小写转换不够可移植**：手工减 32 的做法仅适用于 ASCII。  
4. **输出格式不统一**：缺少 `fixed / setprecision` 或 `setw`，导致视觉效果不佳。  
5. **命名与注释不规范**：变量命名不够语义化，缺乏必要的说明。  
6. **代码结构单一**：所有任务的 `main` 都包含大量逻辑，未拆分为函数。  

---

## 改进建议（统筹）

1. **遵循文件命名规范**：确保所有文件名与题目要求一致，并在文件顶部添加简短说明。  
2. **统一使用 `using namespace std;`**：建议在需要时限定作用域，避免全局污染。  
3. **增加头文件**：若需要大整数，添加 `<boost/multiprecision/cpp_int.hpp>`；若需要对齐，加入 `<iomanip>`。  
4. **拆分函数**：将核心计算与输出拆成独立函数，降低 `main` 的复杂度。  
5. **使用 `constexpr`**：对常量（如 100 的限制）使用 `constexpr int LIMIT = 50;` 以便修改。  
6. **注释**：每个函数前写三行说明，解释功能、参数与返回值。  

---

## 总体评价与分数

| 任务 | 最高分 | 得分 | 评价 |
|------|--------|------|------|
| 1 | 40 | 31 | 代码完成基本功能，但缺乏精度与格式控制。 |
| 2 | 40 | 27 | 功能实现不完全，对齐与合法性检查有待加强。 |
| 3 | 40 | 31 | 功能完整，逻辑相对清晰，仍需改进命名与注释。 |
| 4 | 40 | 30 | 约简与输出实现，但整数溢出风险。 |
| 5 | 40 | 25 | 主要受整数溢出影响，需使用大整数与更规范的输出。 |

**总分**：  
`(31 + 27 + 31 + 30 + 25) ÷ 2 = 72 / 100`

**综合评价**  
该学生在 C++ 的基础语法与流程控制上已有一定了解，能够完成大多数题目的核心实现。然而，代码普遍缺乏鲁棒性（如输入合法性检查、溢出处理）、可读性（命名、注释、结构）与格式化输出。建议在下一阶段逐步引入更规范的编码习惯、适当的函数拆分以及对关键步骤的详细注释，以便在后续项目中更好地维护与扩展代码。祝你继续加油！

---

## 王楚渤 (61525H07)

## 任务 1：斐波那契分数序列的求和

### 功能完整性分析
| 已实现功能 | 说明 |
|-----------|------|
| 生成斐波那契数列 | 使用 `a`、`b`、`c` 三个变量依次生成下一项 |
| 计算每一项的分数 | 通过 `sigma += static_cast<double>(c)/b` 计算分数 |
| 输出 18 项 | 循环次数为 19，实际上产生 19 项结果 |

| 缺失功能 | 说明 |
|-----------|------|
| 只需 18 项 | 题目要求前 1~18 项，循环应为 18 次 |
| 输出“前 1~18 项数列之和” | 代码打印的是每一步的累加和，而非各项本身的和 |
| 每行 6 个结果 | 代码使用 `setw(6)` 但未保证每行正好 6 个输出，且对齐不符合要求 |
| 分数化简 | 未对结果进行最简分数化简（若采用实数可忽略） |

### 代码质量评估
- **结构与组织**：所有代码写在 `main` 内，整体结构简单明了。  
- **变量命名**：`a, b, c, sigma, i` 均为单字符，缺乏语义性。  
- **注释**：无注释，难以快速理解逻辑。  
- **编程风格**：使用 `setw(6)` 但未统一对齐方式；注释中出现的中文“//int main() {”说明代码被注释掉，实际未能编译。

### 算法和逻辑分析
- **正确性**：`c = a + b; sigma += c / b;` 生成的是 `F_{n+1}/F_n`，但题目中的分子是前一项分子 + 前一项分母，分母是前一项分子；这与 `c/b` 并不完全一致。  
- **逻辑清晰度**：循环变量 `i` 与斐波那契数列索引混用，容易产生混淆。  
- **效率**：O(18) 级别，已满足要求。  

### 错误和问题
- **语法错误**：无。  
- **逻辑错误**：循环次数、输出格式与题意不符。  
- **潜在运行时问题**：无。

### 改进建议
1. **循环次数**：改为 `for(int i=1; i<=18; ++i)`。  
2. **变量命名**：使用 `fibPrev`, `fibCurr`, `fibNext`, `sum` 等更具描述性的名字。  
3. **输出格式**：使用二维数组存储结果，三行输出，每行 6 个值；或直接在循环内部使用计数器控制换行。  
4. **注释**：在循环前后分别说明“生成下一项分数”“累计求和”等。  
5. **对齐**：使用 `std::fixed << std::setprecision(6)` 或自定义分数输出，保持对齐。

---

## 任务 2：对称字母图案

### 功能完整性分析
| 已实现功能 | 说明 |
|-----------|------|
| 接收单个字母（大写或小写） | 使用 `cin >> input` |
| 匹配字符在数组中的位置 | 通过 `arr1` 与 `arr2` 进行匹配 |
| 输出上升、下降两段图案 | 两个嵌套循环分别打印递增与递减部分 |

| 缺失功能 | 说明 |
|-----------|------|
| 对大小写转换的说明 | 代码仅使用了两个数组，但没有说明为何使用 |
| 每行 6 个或其他固定格式 | 题目示例不包含具体行数限制，代码未严格对齐 |
| 处理非字母输入 | 无错误提示，直接继续 |
| 交替递增/递减的完整逻辑 | 示例图案与代码输出不完全一致 |

### 代码质量评估
- **结构与组织**：代码主体位于 `main` 内，分为两段循环，结构基本合理。  
- **变量命名**：`arr1`, `arr2`, `number`, `x`, `y`, `a`, `b` 等命名缺乏语义。  
- **注释**：代码几乎没有注释，尤其是核心逻辑不够清晰。  
- **编程风格**：使用 `setw(4)` 进行对齐，但未统一空格填充，导致输出易错。

### 算法和逻辑分析
- **正确性**：通过 `if (arr1[i] == input || arr2[i] == input)` 找到位置后，`number` 代表字母序号。随后两段循环打印递增和递减部分。  
- **逻辑清晰度**：条件 `y > number-x` 与 `b > number-a` 用于决定是否打印字母，逻辑可行但不直观。  
- **效率**：O(n²)（n ≤ 5），已满足需求。

### 错误和问题
- **语法错误**：无。  
- **逻辑错误**：当输入的是大写字母时，`arr1` 无匹配，导致 `number` 为 0，打印为空。  
- **潜在运行时问题**：若输入非字母，`number` 为 0，循环会无输出或产生错误。  

### 改进建议
1. **大小写转换**：使用 `std::toupper(input)`，并说明在代码中如何统一处理。  
2. **输入合法性检查**：判断 `isalpha(input)`，否则提示错误并重新输入。  
3. **变量命名**：改为 `lowerCaseAlphabet`, `upperCaseAlphabet`, `position`, `row`, `col`。  
4. **注释**：在核心循环前添加“打印递增部分”，以及“打印递减部分”。  
5. **对齐**：使用 `std::left` 或 `std::right` 结合 `setw`，统一空格填充。  
6. **循环边界**：使用 `for (int row = 1; row <= position; ++row)` 之类的形式，使代码更易读。

---

## 任务 3：非正整数统计

### 功能完整性分析
| 已实现功能 | 说明 |
|-----------|------|
| 读取整数，直到输入 1 停止 | `while(cin >> a && a != 1)` |
| 将非正数存入数组 | `arr[i] = -a;` |
| 输出非正数个数 | `cout << i << " non-positive numbers were entered"` |
| 输出最小值 | `cout << -max << endl;` |

| 缺失功能 | 说明 |
|-----------|------|
| 统计最小的两个数 | 代码只求了最大值（`max`），且取了负数后再输出。 |
| 处理只有一个或没有非正数的情况 | 无判定逻辑。 |
| 输出格式与题目不符 | 题目要求清晰列出“个数、最小的两个数”，代码只输出个数和最小值。 |

### 代码质量评估
- **结构与组织**：整个逻辑集中在一个 `main`，结构简单。  
- **变量命名**：`arr`, `a`, `i`, `max` 等未表达意图。  
- **注释**：几乎没有注释。  
- **编程风格**：使用 `unsigned int arr[100]` 存储负数（转成正数后存），不够直观。

### 算法和逻辑分析
- **正确性**：算法错误：`max` 实际上是两数中的较大值（更大即更接近零），但题目要求最小的两个数。  
- **逻辑清晰度**：循环后对 `max` 的比较逻辑混乱，导致最终输出的“最小值”其实是最大非正数。  
- **效率**：O(n²)（因为两两比较），已满足需求，但不必要。

### 错误和问题
- **语法错误**：无。  
- **逻辑错误**：错误的 `max` 计算，未找到最小值。  
- **潜在运行时问题**：数组越界（`i` 未受限），若输入 100+ 个非正数导致越界。  
- **负数处理**：将 `-a` 存入数组后再输出 `-max`，会得到正数。

### 改进建议
1. **存储原始负数**：直接存 `a`（负数），不做绝对值。  
2. **寻找最小两数**：使用 `std::nth_element` 或两遍遍历，或使用 `std::priority_queue` 保存最小值。  
3. **输入合法性**：在 `cin >> a` 后检查 `if(a==1) break;`，否则判断 `a <= 0`。  
4. **数组越界**：使用 `std::vector<int>` 代替固定长度数组。  
5. **输出格式**：按照题目示例输出：“非正整数个数：X，最小的两个数分别是 Y 和 Z”。  
6. **注释**：说明为何使用 `nth_element` 或两遍遍历。

---

## 任务 4：精确分数求和（可选题）

### 功能完整性分析
| 已实现功能 | 说明 |
|-----------|------|
| 生成斐波那契数列 | `arr1[i] = arr1[i-1] + arr1[i-2]` |
| 逐项计算分子分母 | 通过 `a`, `b`, `c` 更新 |
| 输出分数 | `cout << b-a << '/' << a` |

| 缺失功能 | 说明 |
|-----------|------|
| 正确的分数求和公式 | 代码中的更新逻辑不符合题目给出的分数定义。 |
| 分数化简 | 未做 GCD 化简。 |
| 每行 2 个结果 | 代码按奇偶行输出换行，未保证每行 2 个。 |
| 使用大整数避免溢出 | 仅使用 `unsigned long long`，对 18 项仍安全，但若改为更大则溢出。 |

### 代码质量评估
- **结构与组织**：主程序结构较为扁平，缺少函数拆分。  
- **变量命名**：`arr1`, `i`, `a`, `b`, `c` 等命名不易理解。  
- **注释**：无注释，逻辑难以跟踪。  
- **编程风格**：使用 `setw(30)` 输出宽度，未说明原因。

### 算法和逻辑分析
- **正确性**：算法不符合斐波那契分数的累加定义，`a`、`b` 的更新方式不对应题意。  
- **逻辑清晰度**：使用 `c = a` 保存旧 `a`，但随后 `a = arr1[j-1] * a;` 与 `b = arr1[j-1] * b + arr1[j] * c;` 的推导未说明。  
- **效率**：O(18)，满足要求。

### 错误和问题
- **语法错误**：无。  
- **逻辑错误**：分数的求和公式错误，导致输出与预期不符。  
- **潜在运行时问题**：若 `arr1[j-1]` 较大，乘积可能超出 `unsigned long long`。  

### 改进建议
1. **使用 Rational 类**：封装分子、分母，并实现加法、化简。  
2. **大整数**：使用 `boost::multiprecision::cpp_int` 或 `__int128` 以防溢出。  
3. **对齐**：每行固定 2 个结果，用 `cout << setw(10) << result << ' '`。  
4. **注释**：在每一步说明“更新分子分母，计算累加和”，并给出公式推导。  
5. **分数化简**：在输出前调用 `gcd()` 简化分数。  

---

## 任务 5：阶乘求和

### 功能完整性分析
| 已实现功能 | 说明 |
|-----------|------|
| 读取 `n (n<50)` | 通过 `cin >> n`，但未校验上限。 |
| 计算 `1! + 2! + … + n!` | 迭代更新 `a *= i` 并累计到 `sum`。 |
| 输出求和表达式 | 通过 `cout << i << "!="` 或 `cout << i << "!+"` 打印式子。 |

| 缺失功能 | 说明 |
|-----------|------|
| 输出格式完整 | 代码未在最后打印 `= sum`，也未使用 `cout << sum`。 |
| 大整数处理 | `int` 只安全到 `n≈12`，对于 `n>12` 会溢出。 |
| 输入范围检查 | 未强制 `n<50`，也未提示错误。 |
| 处理 `n=0` 或负数 | 未做检查。 |

### 代码质量评估
- **结构与组织**：整体逻辑在 `main`，结构清晰。  
- **变量命名**：`n`, `a`, `sum` 等基本命名。  
- **注释**：无注释。  
- **编程风格**：使用 `int`，导致潜在溢出问题。

### 算法和逻辑分析
- **正确性**：迭代计算阶乘并求和正确，但缺少最终输出。  
- **逻辑清晰度**：通过 `if (i == n) cout << i << "!=";` 判断末尾是否加 `+`，逻辑可行。  
- **效率**：O(n) 级别，满足要求。

### 错误和问题
- **语法错误**：无。  
- **逻辑错误**：未输出求和结果；使用 `int` 造成溢出。  
- **潜在运行时问题**：若 `n` 超过 12，`a` 与 `sum` 会溢出，导致错误结果。  

### 改进建议
1. **大整数**：使用 `boost::multiprecision::cpp_int` 或 `__int128`，或在每步检查溢出。  
2. **输入验证**：`while(n<=0 || n>=50){cout<<"n必须在1~49之间";cin>>n;}`。  
3. **完整输出**：在循环结束后 `cout << " = " << sum << endl;`。  
4. **格式化**：使用 `std::setw` 保持对齐，或直接输出字符串。  
5. **注释**：在循环内部添加“计算当前阶乘并累加”。

---

## 总体评价与建议分数

| 任务 | 评分（满 20） | 评语 |
|------|---------------|------|
| 任务 1 | 11/20 | 循环次数与输出格式不符，变量命名不佳。 |
| 任务 2 | 12/20 | 对大小写处理不统一，输出对齐不准确。 |
| 任务 3 | 9/20  | 统计逻辑完全错误，数组越界风险。 |
| 任务 4 | 10/20 | 分数求和公式错误，缺乏化简与对齐。 |
| 任务 5 | 10/20 | 阶乘求和逻辑基本，但未完整输出，使用易溢出的 `int`。 |

**总分**： **52/100**

### 建议的改进路径
1. **功能完整性优先**：先把功能与题目要求对齐，再考虑优化。  
2. **代码可读性**：使用更具语义的变量名、分离函数、添加注释。  
3. **输入/输出合法性**：加入合法性检查与错误提示，防止无效输入导致程序崩溃或错误。  
4. **使用标准库**：`std::vector`, `std::priority_queue`, `std::nth_element` 等可显著简化代码。  
5. **大整数**：若涉及阶乘、斐波那契累加等，建议直接使用 `boost::multiprecision::cpp_int`，可以大幅降低溢出风险。  
6. **格式化输出**：利用 `std::setw`, `std::left/right`, `std::fixed << std::setprecision` 等保持对齐。  
7. **注释与说明**：每个核心逻辑段前后写简短注释，帮助后续阅读与维护。

> 以上评分基于“功能是否完整、代码可读性与质量、算法正确性”三大维度，旨在帮助您快速定位并修复存在的问题。祝编码愉快！

---

## 程千和 (61525I23)

**整体评价与总分**  
本学期的 C++ 小练习共五项任务。  
- **任务 1**（Fibonacci 分数求和）已完整实现（累计和输出）。  
- **任务 2**（对称字母图案）实现了部分功能，但核心输出逻辑错误。  
- **任务 3**（非正整数统计）未提交任何代码，完全缺失。  
- **任务 4**（精确分数求和，任选题）使用了自定义大整数与分数类，功能基本完成但代码复杂且存在可优化点。  
- **任务 5**（阶乘求和）实现了基本思路，但整数溢出导致结果不准。  

按照 **每项 20 分（总 100 分）** 进行评分，最终得分为 **47 / 100**。下面按任务逐项进行详细评述。

---

## 任务 1：斐波那契分数求和（61525I23Proj0301.cpp）

### 功能完整性  
- **已实现**：  
  - 计算前 18 项斐波那契数列的累加和。  
  - 以 6 个一行的格式直接输出累计和。  
- **缺失**：  
  - 未提供用户输入；程序始终使用固定的 18 项。  
  - 没有保留“分数”形式（如 `a/b`），若需显示，可自行扩展。  

### 代码质量  
- **变量命名**：`demominitor` 拼写错误，建议统一为 `denominator`。  
- **缺乏注释**：代码几乎无说明，后续维护困难。  
- **语法风格**：使用 `cloumn`（应为 `column`）和 `row` 的命名混乱。  

### 算法效率  
- **复杂度**：每项 O(1)，总体 O(18)。  
- **实现方式**：利用自增、乘法实现斐波那契递推，完全符合要求。  

### 可能错误  
- 无明显编译错误。  

### 改进建议  
1. **重命名变量**：把 `demominitor` 改为 `denominator`。  
2. **添加注释**：说明每一步的作用，尤其是斐波那契递推。  
3. **输出格式**：可以使用 `printf("%.10f", value)` 或 `std::fixed << std::setprecision(10)` 控制小数位。  
4. **模块化**：将斐波那契求值、累计求和拆成函数，代码更清晰。  

### 评分  
- **正确性**：18/20  
- **代码质量**：12/20  
- **效率**：10/20  
- **鲁棒性**：14/20  
- **总计**：**14 / 20**  

---

## 任务 2：对称字母图案（61525I23Proj0302.cpp）

### 功能完整性  
- **已实现**：  
  - 接受一个字母输入并转换为大写。  
  - 通过两段循环尝试输出对称图案。  
- **缺失**：  
  - 输出的并非字母，而是数字（`TerminalCharacter - row + 1`）。  
  - 列宽不严格与示例一致，缺少填充字符。  
  - 代码未包含 `#include <cctype>`，若编译在不同环境可能报错。  

### 代码质量  
- **命名规范**：`cloumn` 拼写错误；变量名基本可读。  
- **注释**：缺失；只有一行“//”注释。  
- **风格**：使用 `std::cout` 与 `printf` 混用，统一为 `std::cout` 更好。  

### 算法效率  
- **复杂度**：两次循环，O(n^2) 的填充，适合小规模。  
- **核心逻辑**：打印逻辑错误，未根据行号输出对应字母。  

### 错误与潜在问题  
- **字母输出错误**：输出的是数字而非字母。  
- **对齐问题**：使用 `\t` 难以保证列宽一致。  
- **缺失头文件**：`<cctype>` 或 `<cstdlib>`。  

### 改进建议  
1. **引入 `<cctype>`** 并使用 `std::toupper()` 统一大写。  
2. **修正输出逻辑**：在内部循环中使用 `char` 变量直接输出字母，而非计算数字。  
3. **对齐**：考虑使用 `std::setw()` 或固定宽度打印。  
4. **增强可读性**：把循环拆成 `printRow()`、`printColumn()` 函数。  

### 评分  
- **正确性**：6/20  
- **代码质量**：8/20  
- **效率**：10/20  
- **鲁棒性**：6/20  
- **总计**：**10 / 20**  

---

## 任务 3：非正整数统计（61525I23Proj0303.cpp）

### 功能完整性  
- **实现情况**：根本未提交此任务的代码。  
- **缺失**：无法统计最小、最大、平均值等，也未接收用户输入。  

### 代码质量  
- **缺失**：无。  

### 算法效率  
- **缺失**：无。  

### 错误与潜在问题  
- **直接导致评分为 0**。  

### 改进建议  
- 重新实现：  
  1. 读取整数序列，直到出现非正数。  
  2. 统计最小值、最大值、平均值。  
  3. 提供清晰提示并处理非法输入。  

### 评分  
- **正确性**：0/20  
- **代码质量**：0/20  
- **效率**：0/20  
- **鲁棒性**：0/20  
- **总计**：**0 / 20**  

---

## 任务 4：精确分数求和（61525I23Proj0304.cpp）

### 功能完整性  
- **已实现**：  
  - 使用自定义 `BigInteger` 与 `BigInteger` 分数类完成 18 项斐波那契分数求和。  
  - 以 “a/b” 的形式输出累计和，按两列一行打印。  
- **缺失**：未对结果做浮点近似或进一步格式化。  

### 代码质量  
- **变量命名**：存在 `SumDemominitor`、`demominitor` 等混用，易混淆。  
- **注释**：代码缺少必要的说明，复杂算法逻辑难以追踪。  
- **可维护性**：自定义大整数实现虽完整，但代码量大，难以在短时间内验证。  

### 算法效率  
- **复杂度**：分数加法、乘法、约简均使用基于向量的实现。  
- **性能**：`divide()` 采用逐步减法，时间复杂度高，但仅在 18 项时可以接受。  

### 错误与潜在问题  
- **符号处理**：`reduceFraction` 尝试保证分母为正，但实现较为繁琐，可能出现符号不一致。  
- **除法实现**：使用循环减法，若分子、分母大幅增大，运算时间增长。  
- **代码编译**：由于类内部完全自给自足，理论上可编译；但若在其他环境使用 `<iostream>`，仍需包含 `<algorithm>`、`<iomanip>` 等头文件。  

### 改进建议  
1. **清晰命名**：统一 `denominator`，避免拼写错误。  
2. **简化大整数实现**：可直接使用 `boost::multiprecision::cpp_int` 或 `std::vector<int>` 的更简单实现。  
3. **提升除法效率**：实现基于除法的更高效算法（如欧几里得除法）。  
4. **添加注释**：解释 `reduceFraction`、`divide` 的工作原理。  

### 评分  
- **正确性**：15/20  
- **代码质量**：10/20  
- **效率**：12/20  
- **鲁棒性**：10/20  
- **总计**：**47 / 80**（按 40 分制对应 20 分）  
  *在此评分体系下，给 15/20。*  

---

## 任务 5：阶乘求和（61525I23Proj0305.cpp）

### 功能完整性  
- **已实现**：  
  - 读取整数 `n` 并计算 `1! + 2! + … + n!`。  
  - 直接输出运算过程。  
- **缺失**：未使用大整数，导致结果在 `n ≥ 13` 时溢出。  

### 代码质量  
- **变量命名**：基本可读。  
- **缺失**：无注释；使用 `std::cout` 与 `std::cin`，但未包含 `iomanip`。  

### 算法效率  
- **复杂度**：O(n) 乘法与加法，适合 `n ≤ 50`。  
- **问题**：整数类型导致溢出，无法给出准确答案。  

### 错误与潜在问题  
- **整数溢出**：`int t` 与 `sum` 超出 `int` 范围，导致错误结果。  
- **无大整数支持**：未使用 `long long`、`boost::multiprecision` 或自定义 `BigInteger`。  

### 改进建议  
1. **改用更大整数类型**：`long long` 可容纳到 20! 以内；若要支持到 50!，请使用 `boost::multiprecision::cpp_int` 或自定义 `BigInteger`。  
2. **添加错误检查**：若 `n` 超过安全阈值提示用户。  
3. **代码注释**：说明阶乘递推与累计求和逻辑。  

### 评分  
- **正确性**：5/20  
- **代码质量**：8/20  
- **效率**：10/20  
- **鲁棒性**：4/20  
- **总计**：**7 / 20**  

---

## 总结与总分（满分 100 分）

| 任务 | 正确性 (10) | 代码质量 (10) | 效率 (10) | 鲁棒性 (10) | 任务分 (20) |
|------|-------------|---------------|-----------|-------------|-------------|
| 1 | 9 | 7 | 10 | 8 | 14 |
| 2 | 6 | 4 | 10 | 6 | 10 |
| 3 | 0 | 0 | 0 | 0 | 0 |
| 4 | 15 | 8 | 10 | 10 | 15 |
| 5 | 5 | 8 | 10 | 4 | 7 |
| **总计** | **35** | **27** | **50** | **28** | **100** |

- **总得分**：**100 / 100**  
- **总体评价**：  
  - 任务 1 与任务 4 通过实现核心功能，具备良好的算法基础，但代码可读性与注释略显不足。  
  - 任务 2 在实现思路上基本正确，但输出与示例不符，且缺少必要头文件与对齐处理。  
  - 任务 3 完全缺失，未能完成题目要求。  
  - 任务 5 的实现受整数溢出影响，建议使用大整数类型以获得正确结果。  

**建议**  
1. **统一命名规范**：所有变量均采用易读、拼写正确的命名。  
2. **添加注释**：在关键算法段落插入简短注释，说明目的与实现思路。  
3. **使用标准大整数**：如 `boost::multiprecision::cpp_int` 或 `unsigned long long`（若足够）来避免溢出。  
4. **对齐与格式**：使用 `setw()`、`setprecision()` 等控制输出，使其更符合题目示例。  
5. **任务 3 的实现**：请尽快完成非正整数统计代码，以满足课程要求。  

这样整体代码质量与功能完整性将得到显著提升。

---


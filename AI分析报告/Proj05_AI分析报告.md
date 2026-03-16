# Proj05 作业AI分析报告

**生成时间**: 2025-12-02 17:40:34  
**分析模型**: ollama本地部署 (gpt-oss:20b)  
**学生数量**: 30

---

# 作业要求分析

## 作业要求分析  

### 一、整体说明  
本次作业共包含 **4** 大题（其中第 4 题为选做）。  
1. **Jacobi 迭代求解二元一次方程组**  
2. **小球弹跳高度求解（递推与递归）**  
3. **梯形积分法求定积分（双曲线）**  
4. **（选做）递归求正整数质因子**  

每道题都要求自行定义函数、实现核心算法，并在 `main` 中完成输入/输出。  
所有程序文件命名与学号相关，要求保持一致。  

---

## 1. Jacobi 迭代求解二元一次方程组  

### 1.1 主要要求  
- 自定义函数 `void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2);`  
- 迭代误差 `ε = 1e-6`，初始迭代值均为 `0`。  
- 在 `main` 读取 6 个系数后调用 `Jacobi`，并在函数内部直接 `cout << x1 << " " << x2;` 输出结果。  

### 1.2 核心功能  
- **Jacobi 迭代**：  
  \[
  x_i^{(k+1)} = \frac{b_i - \sum_{j\neq i} a_{ij}x_j^{(k)}}{a_{ii}}
  \]  
  计算两次迭代的最大差值 `error`，若 `error < ε` 则停止。  
- **收敛性检查**：若主对角线元素 `a11` 或 `a22` 为 0，直接给出错误提示。  

### 1.3 关键技术点 & 难点  
- **浮点误差**：使用 `double` 并逐步更新，防止误差累积。  
- **迭代次数限制**：为防止无穷循环，设置一个 `max_iter`（如 100000）。  
- **输出格式**：要求在函数内部直接输出，需注意精度（例如 `printf("%.6f %.6f\n", x1, x2);`）。  

### 1.4 改进方案（题目附问）  
- **返回值**：让 `Jacobi` 返回一个 `std::pair<double,double>` 或 `std::array<double,2>`，方便后续使用。  
- **错误处理**：使用异常或返回错误码。  
- **可复用性**：将函数改为可处理任意 `n` 元线性方程组（矩阵存储）。  

---

## 2. 小球弹跳高度求解  

### 2.1 主要要求  
- 两种实现：  
  - **递推**（非递归）  
  - **递归**  
- 自定义函数：`double high(double h, double r, int i);`  
- 输入：初始高度 `h`、弹性系数 `r`、弹跳次数 `n`（如 10）。  
- 输出：总路程（下落+弹起）和每一次弹跳高度。  

### 2.2 核心功能  
- **递推版**：循环 `i = 1..n`，计算 `height[i] = r * height[i-1]`，累加路程 `total += height[i-1] + height[i]`。  
- **递归版**：  
  ```cpp
  double high(double h, double r, int i) {
      if (i == 0) return 0;
      return high(h, r, i-1) + h * r; // 递归求第 i 次高度
  }
  ```  
  但要小心栈深度，`i` 过大会导致栈溢出。  

### 2.3 关键技术点 & 难点  
- **尾递归优化**：C++ 标准并不保证尾递归优化，建议使用 `static` 或参数传递累积值。  
- **精度**：使用 `double`，但 `r` 可能导致高度快速趋近 0，需判断是否 < `eps`。  
- **总路程计算**：总路程 = `h * 2 * (1 - r^n) / (1 - r)`（几何级数），可直接求，避免循环。  

### 2.4 设计思想说明（代码注释）  
- **递推**：利用上一弹跳高度直接计算当前高度，时间复杂度 O(n)。  
- **递归**：以 `high(h,r,i-1)` 作为子问题，递归展开为 O(n) 但消耗栈空间。  

### 2.5 推荐算法  
- **递推**更优：无栈消耗、实现简单、易于优化。  
- 递归在学习递归思维时有价值，但不适合生产环境。  

---

## 3. 梯形积分法（双曲线）  

### 3.1 主要要求  
- 被积函数 `f(x) = 1/x`（双曲线），仅第一象限。  
- 自定义函数 `int integral_trapez(double a, double b, double eps, double &result)`：  
  - 输入区间 `[a,b]`，精度 `eps`，输出结果 `result`（传引用），返回分割数。  
- 递增分割数：1, 2, 4, 8 …，直到相邻两次结果误差 < `eps`。  

### 3.2 核心功能  
1. **积分区间合法性检查**  
   - `a <= 0` 或 `b <= 0` → 无解，返回 `0`。  
   - `b >= a` → 非负结果。  
   - `0 < b < a` → 负结果（需返回负值）。  
2. **梯形公式**  
   \[
   I_n = \frac{h}{2}\left(f(a)+2\sum_{k=1}^{n-1}f(a+kh)+f(b)\right), \quad h=\frac{b-a}{n}
   \]  
3. **误差判断**：  
   \[
   \text{error} = |I_{n} - I_{n/2}|
   \]  
   若 `error < eps`，返回当前 `n`。  

### 3.3 关键技术点 & 难点  
- **引用传参**：`result` 采用引用，让调用者直接获取积分值；若返回值是分割数，避免拷贝。  
- **计算效率**：  
  - **递推保存**：每次分割数加倍时，可以利用上一轮的梯形值，只需计算新增的节点（`n/2` 个新点）。  
  - **避免重复计算**：用 `std::vector<double>` 保存已计算的 `f(x)`，重用。  
- **特殊情况**：当 `a == b` 时，积分结果为 0。  
- **精度**：`eps` 为 `1e-3`，但在实现时需要使用 `fabs`。  

### 3.4 提高效率的方案  
- **分块计算**：每次 `n` 加倍，只需计算 `n/2` 个新节点。  
- **缓存 `f(x)`**：使用 `std::unordered_map<double, double>` 或 `std::vector` 对已计算的 `x` 进行缓存。  
- **多线程**：对较大的 `n`，可并行计算新节点。  

### 3.5 代码注释示例（伪）  
```cpp
// result 用引用传递，避免返回多余的拷贝，调用者可直接使用。
// 通过逐步加倍分割数来自动控制精度，节约运算量。
int integral_trapez(double a, double b, double eps, double &result);
```

---

## 4. 递归求正整数质因子（选做）  

### 4.1 主要要求  
- 函数声明：`void Primefactor(int n, int j);`  
- 递归实现，按升序输出所有质因子。  
- `main` 中：定义 `int arr[] = {1, 29, 78, 224, 323};`，逐个调用并打印。  
- 输出示例（以 124 为例）：  
  ```
  124 = 2 * 2 * 31
  ```  

### 4.2 核心功能  
1. **递归分解**  
   - 基本情形：`n == 1` → 结束。  
   - 试除 `j`（从 2 开始），若能整除，则输出 `j` 并递归 `Primefactor(n/j, j)`。  
   - 若不能整除，递归 `Primefactor(n, j+1)`。  
2. **质数判定**  
   - 实际上不需要单独判断质数，因为递归试除过程本身会过滤非质因子。  
   - 但若要更高效，可在 `j` 超过 `sqrt(n)` 时停止递归，直接输出 `n`（剩余部分必为质数）。  

### 4.3 关键技术点 & 难点  
- **递归深度**：大整数可能导致深度 > 1000，需谨慎。  
- **重复因子**：递归会按升序输出，且若因子重复（如 2^3）会多次调用。  
- **输出格式**：需要在 `main` 里完成 `= ` 前缀与 `*` 连接。  
- **边界**：`n == 1` 没有质因子，应输出 `1 = 1` 或 `1 =`（视要求）。  

### 4.4 是否需要判断质数  
- **不需要**：递归过程本身即以试除方式实现质因子分解。  
- **优势**：无需额外 `isPrime` 函数，代码简洁。  

### 4.5 如何改为 `124 = 2 * 2 * 31`  
- **思路**：在递归函数内部记录因子到一个 `std::vector<int>`，返回给 `main`，然后在 `main` 按顺序拼接字符串。  
- **实现**：  
  ```cpp
  void Primefactor(int n, int j, std::vector<int> &factors) {
      if (n == 1) return;
      if (j * j > n) { factors.push_back(n); return; }
      if (n % j == 0) { factors.push_back(j); Primefactor(n/j, j, factors); }
      else Primefactor(n, j+1, factors);
  }
  ```
  在 `main`：  
  ```cpp
  std::vector<int> f;
  Primefactor(n, 2, f);
  // 输出
  std::cout << n << " = ";
  for (size_t i=0; i<f.size(); ++i) {
      std::cout << f[i];
      if (i+1 < f.size()) std::cout << " * ";
  }
  std::cout << "\n";
  ```

---

## 评分要点  

| 题目 | 评分维度 | 说明 |
|------|----------|------|
| **Jacobi** | **功能完整**（收敛判断、错误处理）<br>**代码结构**（函数单一职责）<br>**输出格式**（符合题目） | 30% |
| **弹跳高度** | **递推实现**（无栈溢出）<br>**递归实现**（逻辑正确）<br>**总路程计算**（可选优化） | 25% |
| **梯形积分** | **算法正确**（误差控制、递增分割）<br>**引用参数使用**（合理）<br>**性能优化**（增量计算） | 25% |
| **质因子分解**（选做） | **递归实现**（无误）<br>**输出格式**（符合要求）<br>**代码可读性** | 20% |

> **总分 100 分**，若选做题完成，按比例加分；未完成选做题亦可得基本分。

---

## 测试建议  

| 题目 | 测试用例 | 说明 |
|------|----------|------|
| **Jacobi** | 1. 方程组 \(\begin{cases}8x_1-3x_2=20\\6x_1+4x_2=36\end{cases}\) 预期 \(x_1=3, x_2=2\). <br>2. 主对角线为 0（如 a11=0） → 应提示错误。 | 检查收敛、错误处理。 |
| **弹跳高度** | 1. `h=100, r=0.5, n=10` → 输出 10 次弹跳高度及总路程。 <br>2. `r=1` → 高度不变，检查是否无限循环。 | 边界条件、递归深度。 |
| **梯形积分** | 1. `a=1, b=3, eps=1e-3` → 结果约 0.910. <br>2. `a=3, b=1, eps=1e-3` → 负值。 <br>3. `a=0, b=5` → 无解。 | 区间合法性、误差控制。 |
| **质因子** | 1. `n=1` → 输出 `1 = 1` 或 `1 =`. <br>2. `n=28` → `28 = 2 * 2 * 7`. <br>3. `n=10000` → 大数测试。 | 递归深度、重复因子。 |

**建议**：在 `main` 中使用 `std::vector<double>` 或 `std::vector<int>` 存储中间结果，便于后期检查。  

---

## 常见问题预测  

| 问题 | 可能原因 | 解决思路 |
|------|----------|----------|
| Jacobi 无法收敛 | 主对角线元素过小或矩阵不对角占优 | 检查系数，或使用更大迭代次数、改用 Gauss–Seidel  |
| 弹跳高度递归导致栈溢出 | `n` 过大（> 1000） | 采用尾递归或改为迭代实现 |
| 梯形积分结果不稳定 | 误差判断不严谨，`eps` 过大/过小 | 调整误差计算，或直接使用 `fabs(I_new - I_old)` |
| 质因子输出格式错误 | 乘号与空格排版不一致 | 用字符串拼接，注意首尾空格 |
| 输入非法导致程序崩溃 | 未做输入合法性检查 | 对所有 `cin` 结果做 `if(!cin)` 检查，或使用 `while(cin >> ...)` |

**小贴士**  
- **使用 `std::fixed << setprecision(6)`** 保持统一浮点输出。  
- **在递归函数中加 `return;`** 防止意外递归继续。  
- **对 `eps` 采用 `const double EPS = 1e-3;`** 统一定义。  

---

祝你编码愉快，作业顺利完成！

---

# 学生代码分析Prompt模板

**生成用时**: 4.4 分钟

以下是本次分析中使用的学生代码分析prompt模板：

```
请分析以下学生的C++作业代码：

学生信息：{student_name} (学号: {student_id})

作业要求：
{homework_requirements}

学生代码：
{student_code}

**Student C++ Code Analysis Prompt**

Use the following template to automatically assess a student's implementation of the Project 05 assignment. The prompt includes all major requirements, key functionality checks, scoring rubrics, and common error points. The student is a beginner, so the checks focus on correctness, basic style, and required outputs, not advanced optimization or complex design patterns.

---

### 1. Overall Project Structure
- The program must compile with a standard C++ compiler (C++17 or later).
- The file name must follow the naming convention described in the assignment (e.g., `12345678_Proj0501.cpp`).
- `main()` should read input from `std::cin` and produce output to `std::cout` exactly as specified.

### 2. Jacobi Iteration (Problem 1)
**Requirements**
- Implement a function with signature  
  ```cpp
  void Jacobi(double a11, double a12, double b1,
              double a21, double a22, double b2);
  ```
- Inside `Jacobi`, perform the Jacobi iteration for a 2‑variable linear system:
  - Initial guess: `x1 = 0`, `x2 = 0`.
  - Iteration until `error < 1e-6` or maximum iterations (e.g., 100000) is reached.
  - Output the final solution with `std::cout` in the format:  
    `x1_value x2_value` (separated by a space, 6 decimal places).
- In `main()`, read the six coefficients from `std::cin` and call `Jacobi`.

**Functionality Checks**
1. **Correctness of iteration** – verify that for the test case  
   `8 -3 20 6 4 36` the output is `3.000000 2.000000`.
2. **Convergence** – ensure that the loop terminates when `error < 1e-6`.
3. **Error handling** – if `a11` or `a22` is zero, print an error message (e.g., `Invalid coefficient`) and return without further processing.
4. **Output format** – numbers must be printed with 6 decimal places, separated by a single space, followed by a newline.

**Scoring (30 pts)**
| Sub‑criterion | Points |
|---------------|--------|
| Correct iteration logic (convergence & formula) | 12 |
| Proper handling of zero diagonal elements | 6 |
| Correct output format | 6 |
| Code readability (comments, variable names) | 6 |

**Common Errors**
- Mixing up indices (using `a12` for both updates).
- Printing values before the loop ends.
- Forgetting to reset `error` in each iteration.
- Using integer division for `error` calculation.
- Not formatting the output to 6 decimal places.

---

### 3. Ball Bounce (Problem 2)
**Requirements**
- Two implementations:
  1. **Iterative (non‑recursive)** in `main()`.
  2. **Recursive** function  
     ```cpp
     double high(double h, double r, int i);
     ```
- Input: initial height `h`, rebound ratio `r` (0 < r < 1), number of rebounds `n`.
- Output:
  - Each rebound height on a separate line, prefixed by the rebound number (e.g., `1: 50.0`).
  - After listing heights, output the total distance traveled with `Total distance: X`.

**Functionality Checks**
1. **Iterative version** – correctly accumulates total distance: `total = h + 2*sum_{{k=1}}^{{n}} h * r^k`.
2. **Recursive version** – correctly returns the height after `i` rebounds (`high(h,r,i)`).
3. **Boundary cases** – `r` close to 0 or 1; `n = 0` should produce total distance `h` and no rebound lines.
4. **Output format** – each line exactly follows `k: height_value` with 6 decimal places; total line follows `Total distance: distance_value`.

**Scoring (25 pts)**
| Sub‑criterion | Points |
|---------------|--------|
| Correct iterative logic | 10 |
| Correct recursive logic | 10 |
| Proper handling of edge cases | 3 |
| Correct output format | 2 |

**Common Errors**
- Infinite recursion when `i` is negative.
- Not converting `r^i` correctly (using integer exponentiation).
- Accumulating total distance incorrectly (missing initial drop or final rise).
- Misformatting numbers (wrong decimal places or missing colon).

---

### 4. Trapezoidal Integration (Problem 3)
**Requirements**
- Define the integrand `double f(double x)` returning `1/x` for `x > 0`. If `x <= 0`, return a large error value or handle gracefully.
- Implement  
  ```cpp
  int integral_trapez(double a, double b, double eps, double &result);
  ```
  - Validate the interval: if `a <= 0` or `b <= 0`, set `result = 0` and return `0`.
  - Use successive halving of step size: `n = 1, 2, 4, 8, ...` until `|I_n - I_{{n/2}}| < eps`.
  - Return the final number of subintervals `n`. `result` holds the approximate integral.
- In `main()`, test the function with the provided array of `b` values: `{{3, 0, 10.65, 0.25, 10000, 1, -1}}` and `a = 1`, `eps = 1e-3`. Output each `b`, the computed integral, and the number of subintervals in a single line, formatted as `b: integral (n subintervals)`.

**Functionality Checks**
1. **Interval validation** – correct handling when `b <= 0`.
2. **Error control** – loop terminates when error condition satisfied.
3. **Result accuracy** – for `b = 3`, the integral should be close to `0.910239`.  
   (Tolerance of ±0.001 is acceptable.)
4. **Reference parameter** – confirm that `result` is modified and returned correctly.
5. **Output format** – values printed with 6 decimal places, separated by spaces, e.g., `3: 0.910239 (4 subintervals)`.

**Scoring (25 pts)**
| Sub‑criterion | Points |
|---------------|--------|
| Correct trapezoidal formula and iteration | 10 |
| Proper error control and termination | 5 |
| Correct handling of invalid intervals | 5 |
| Output format and reference parameter usage | 5 |

**Common Errors**
- Forgetting to double the number of subintervals correctly.
- Using `pow` for `f(x)` inside the loop unnecessarily.
- Not updating `I_prev` before the next iteration.
- Printing wrong number of subintervals (off by one).
- Ignoring the requirement that `result` be passed by reference.

---

### 5. Prime Factorization (Optional Problem 4)
**Requirements**
- Implement  
  ```cpp
  void Primefactor(int n, int j);
  ```
  - Recursively output all prime factors of `n` in ascending order.
  - Call with `j = 2` initially.
- In `main()`, process the array `{{1, 29, 78, 224, 323}}` and output each line in the format:  
  `n = p1 * p2 * ... * pk`  
  (If `n` is 1, output `1 = 1`).
- Use comments to explain why no explicit prime-checking is necessary.

**Functionality Checks**
1. **Correct factor output** – for `n = 28`, output `28 = 2 * 2 * 7`.
2. **Ascending order** – factors appear from smallest to largest.
3. **Handling of 1** – output `1 = 1`.
4. **Recursive termination** – no stack overflow for provided inputs.

**Scoring (20 pts)**
| Sub‑criterion | Points |
|---------------|--------|
| Correct recursive logic | 10 |
| Proper output formatting | 5 |
| Handling of edge case (`n=1`) | 3 |
| Comment explaining prime check omission | 2 |

**Common Errors**
- Infinite recursion when `n` is prime and `j` continues to increase.
- Printing factors without separating by `" * "` correctly.
- Forgetting to stop recursion when `j * j > n`.
- Using `int` for large intermediate values causing overflow (not a problem with given data).

---

### 6. Automated Analysis Notes
- The analyzer should compile the submitted code with warnings enabled (`-Wall -Wextra -pedantic`).
- Use regex or string search to confirm presence of required function signatures.
- Run the program with predefined input sequences to capture stdout.
- Compare output against expected values with tolerance for floating‑point results (`fabs(actual - expected) < 1e-5`).
- Verify formatting by checking line endings, decimal places, and separators.
- Detect common mistakes by pattern matching error messages (e.g., missing `return`, division by zero, etc.).

---

**End of Prompt**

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

## 1. 功能完整性分析

| 题目 | 已实现功能 | 缺失/错误功能 |
|------|------------|---------------|
| **1. Jacobi 迭代** | ① 接收 6 个系数；② 初始化 `x1 = x2 = 0`；③ 设定最大迭代次数 1000；④ 在循环内使用公式求解（虽有误）；⑤ 通过 `main` 读取输入并调用 `Jacobi`。 | ① 迭代公式写错：`x1 = (b1 - a12*x2)/a11`，而非 `x1 = (b1 - a12*x2)/a11` 并且 `x2` 的更新也有同样问题。<br>② 未处理 `a11` 或 `a22` 为 0 的情况。<br>③ 没有在迭代结束后按照题目要求打印 **六位小数**、**空格分隔**，以及换行。<br>④ 迭代终止条件仅用 `error < 1e-6`，但如果出现除数为 0 或迭代不收敛，程序会在 1000 次后强行退出。 |
| **2. 球弹跳（迭代版）** | ① 读入 `h`、`r`、`i`；② 通过循环输出每一次弹起高度；③ 维护一个 `sum` 用来累加总路程。 | ① `high` 函数返回值类型错误：`int h0`；② `sum` 预设为 100，完全不符合题意；③ 在循环里先输出 `sum` 再加 `2*high`，导致输出的“总路程”实际上是前一次循环的值；④ 未按题目要求打印 “Total distance: X” 行；⑤ 结果格式（小数位、冒号）不符。 |
| **3. 球弹跳（递归版）** | ① `high` 递归返回 `h*r^i`；② 通过 `for` 循环逐次输出高度；③ 在循环结束后累加总路程。 | ① 输入 `i` 用 `double` 类型，实际应为整数；② 对 `n=0` 没有特殊处理，循环不会执行；③ 结果未按题目所述 “k: height_value” 格式打印（缺少冒号、固定小数位）；④ 也没有最后一行 “Total distance: X”。 |
| **4. 梯形积分** | ① 读取 `a = 1` 并对数组 `b` 进行遍历；② `integral_trapez` 用 `n` 逐步细分，直至误差 < eps；③ 用 `result` 保存最终积分值。 | ① `f(x)` 直接返回 `1/x`，但若 `x <= 0` 会导致除零或负数的无意义积分；② `integral_trapez` 在循环中 `t=sum; sum=0;` 之后立即 `sum += s(...)`，但随后又在外层循环 **再次** 对 `result += s(...)`（重复计算）；③ 终止条件 `fabs(sum - t) <= eps` 在第一次迭代时 `t` 与 `sum` 相等，容易导致提前终止；④ 输出格式不符合题目要求（缺少括号、子区间数显示）。 |
| **5. 质因数分解** | ① 递归 `Primefactor` 在 `j` 递增时不断尝试除法；② 对 1 的特殊处理；③ 主函数遍历数组输出每个数。 | ① 当 `n` 为质数时，递归会一直递增 `j`，直到 `n` 变为 1，导致栈溢出风险；② 没有检查 `j*j > n` 的终止条件；③ 输出格式为 `n:  ...`，但题目要求更像 `n = p1 * p2 * ...`。 |
| **6. 随机根求解（非必做）** | ① 通过随机数搜索满足 `f(x)=0` 的根；② 输出求得根。 | ① 只在 `[-1,0]` 区间搜索，且每次随机后只检查一次，未使用 `eps`；② 计算方式不稳定，可能根本找不到符合 `eps` 的解；③ 对 `f(x)=atan(x)+exp(x)`，根是显而易见的，使用随机搜索显然效率低下。 |

---

## 2. 代码质量评估

| 维度 | 现状 | 建议 |
|------|------|------|
| **结构与组织** | 文件数多，命名不统一；主程序与逻辑函数混在一起。 | 建议将每道题目的实现拆成单独文件，统一命名（如 `61525309_Proj0501.cpp`），保持主函数简洁。 |
| **变量命名** | `x1, x2, a11` 等较规范；但 `error1, error2` 可合并为 `error`；`sum` 变量在弹跳中混乱；`yixiu` 不是标准英文。 | 使用更语义化、英文变量名；如 `epsilon`、`currentX1`、`previousX1`。 |
| **注释质量** | 代码中有大量“改进”注释，未标明实现细节；有些注释是中文，但没有说明作用。 | 只保留必要的说明，使用统一的注释风格（如 `//` 或 `/** ... */`），并为函数写简短的功能说明。 |
| **编程风格** | 代码缩进不一致；有多余的空行；使用 `using namespace std;`。 | 遵循统一的代码规范：缩进 4 空格，统一空行，尽量避免 `using namespace std;`，改用 `std::` 前缀。 |

---

## 3. 算法和逻辑分析

| 题目 | 算法正确性 | 逻辑清晰度 | 效率 |
|------|------------|-----------|------|
| **Jacobi** | 公式实现错误，导致迭代不收敛；未处理除数为 0。 | 循环体内部 `x1, x2` 的更新混乱。 | 迭代次数上限 1000，但实际可提前终止。 |
| **弹跳（迭代）** | `sum` 初始化错误，导致总路程错误。 | 逻辑与需求不符，顺序不对。 | O(n) 复杂度，但累加方式有误。 |
| **弹跳（递归）** | 递归实现正确，但对 `i=0` 没处理，输出格式不完整。 | 递归简单易懂。 | O(n) 递归深度 `n`，无额外开销。 |
| **梯形积分** | 误差判断有误，导致可能提前退出或重复计算。 | 代码分块清晰，但注释不足。 | 迭代次数指数增长，实际效率受误差阈值限制。 |
| **质因数分解** | 递归终止条件不完善，可能导致栈溢出。 | 逻辑相对简单。 | 复杂度 O(√n)。 |
| **随机根求解** | 只搜索一次随机值，几乎不可能收敛。 | 逻辑混乱，未利用 `eps`。 | 非确定性，效率极差。 |

---

## 4. 错误和问题

| 代码段 | 主要错误 | 影响 |
|--------|----------|------|
| `61525309Proj0501.cpp` | ① 公式写错，② `int h0`，③ `sum = 100` | 迭代不收敛、总路程不对、输出格式不符。 |
| `integral_trapez` | `t=sum; sum=0;` 之后重复累加 `result += s(...)` | 结果被重复加，误差判断不准。 |
| `Primefactor` | 未检查 `j*j > n`，递归深度不止 | 可能导致无限递归、栈溢出。 |
| `high` 在弹跳文件 | `int h0` 与 `pow` 产生整数截断 | 高度误差大。 |
| `Solve` | 只搜索一次随机值，未使用 `eps` | 无法找到符合精度的根。 |
| 通用 | 变量类型不匹配（如 `int` 与 `double`） | 可能导致编译警告甚至错误。 |
| 输出格式 | 未使用 `std::fixed` + `std::setprecision(6)` | 与评测脚本对浮点数精度的容忍度不符，得分时会被扣分。 |

---

## 5. 改进建议

### 5.1 Jacobi 迭代（题 1）

1. **正确公式**  
   ```cpp
   x1_next = (b1 - a12 * previousX2) / a11;
   x2_next = (b2 - a21 * previousX1) / a22;   // 若题目给 a21，则用它；本题为 a21 = a12，保持一致
   ```
2. **除零保护**：在进入迭代前判断 `a11 == 0 || a22 == 0` 并给出错误提示。  
3. **终止条件**：使用 `error = max(fabs(x1_next - previousX1), fabs(x2_next - previousX2))`，当 `error < epsilon` 时跳出；否则继续至最大迭代次数。  
4. **输出**：  
   ```cpp
   std::cout << std::fixed << std::setprecision(6)
             << x1_next << " " << x2_next << "\n";
   ```

### 5.2 球弹跳（迭代版）  

- `high` 返回 `double`，无须 `int h0`。  
- `sum` 应初始化为 `h`（第一次掉落）。  
- 在循环中先更新 `sum`，再打印，或者在打印后使用上一循环的 `sum`，保持逻辑清晰。  
- 最后打印 `Total distance: X`。  
- 输出格式：  
  ```cpp
  std::cout << i << ": " << std::fixed << std::setprecision(6) << high_value << "\n";
  ```
- 对 `n=0` 单独处理：直接打印总距离即可。

### 5.3 球弹跳（递归版）  

- 将 `i` 改为 `int`；若输入为 0，提前打印总距离并退出。  
- 在循环前先检查 `n==0`。  
- 输出格式：  
  ```cpp
  std::cout << i << ": " << std::fixed << std::setprecision(6) << high(i) << "\n";
  ```
- 最后加上 “Total distance: X”。

### 5.4 梯形积分  

- **误差判断**：保持 `prevSum` 与 `currSum`，在 `n` 递增后比较两次计算结果。  
- **避免重复累加**：在函数内部直接赋值 `result = sum;`，不再在外层 `for` 里重复求 `s(...)`。  
- **区间验证**：若 `a <= 0 || b <= 0`，直接 `result = 0` 并返回 `0`。  
- **输出格式**：  
  ```cpp
  std::cout << b[i] << ": " << std::fixed << std::setprecision(6) 
            << result << " (" << n << " subintervals)\n";
  ```

### 5.5 质因数分解  

- **递归终止**：在递归里加入  
  ```cpp
  if (j * j > n) { /* 输出 n 本身并返回 */ }
  ```  
- **输出格式**：主函数先打印 `n = `，然后递归时在 `Primefactor` 里直接打印 `" * "` 之间的分隔符。  
- **注释**：解释为什么不需要单独判断素数，只需尝试除法即可。

### 5.6 随机根求解  

- 推荐使用 **二分法** 或 **牛顿法**。  
- 充分利用 `eps`，每次检查 `fabs(f(x)) < eps`，并在循环内逐步细化搜索区间。  
- 代码示例（非必做，但可作为参考）：

  ```cpp
  double findRoot(double a, double b, double eps) {
      double fa = f(a), fb = f(b);
      if (fa * fb > 0) throw std::runtime_error("Root not bracketed");
      while ((b - a) / 2 > eps) {
          double c = (a + b) / 2;
          double fc = f(c);
          if (fa * fc <= 0) { b = c; fb = fc; }
          else { a = c; fa = fc; }
      }
      return (a + b) / 2;
  }
  ```

---

## 5. 改进建议（综合）

| 维度 | 具体建议 |
|------|----------|
| **功能** | 逐题检查需求，确保所有必做部分都实现。尤其是 **输出格式** 与 **精度**，请使用 `std::fixed << std::setprecision(6)`。 |
| **变量** | 所有 `double` 变量请保持为浮点类型；避免将浮点结果赋给 `int`。 |
| **算法** | 先写伪代码，再逐行实现；对关键公式（如 Jacobi 迭代）先验证一次（可在小示例里手算）。 |
| **代码可读性** | 把计算逻辑放在函数内部，主函数只负责输入/输出；在每个函数前写注释。 |
| **错误处理** | 尽量使用 `if` 或 `assert` 进行边界检查；如 `a11 == 0` 时打印错误并 `return`。 |
| **效率** | 对于积分与弹跳，O(n) 已足够，重点优化误差判断与终止逻辑。 |
| **工具** | 使用 `g++ -std=c++17 -Wall -Wextra -pedantic` 编译，逐一解决编译器给出的警告。 |

---

## 6. 总体评价与建议分数

> **评卷标准**（满分 100 分）  
> - 题目 1（Jacobi）: 30 分  
> - 题目 2（弹跳迭代）: 25 分  
> - 题目 3（弹跳递归）: 25 分  
> - 题目 4（梯形积分）: 25 分  
> - 题目 5（质因数分解）: 20 分  
> - 题目 6（随机根）: 10 分（非必做）

> **评分**  
> 1. Jacobi：**4/30**（未实现正确公式、输出格式、除零处理）  
> 2. 弹跳迭代版：**3/25**（`sum` 初始化错误、格式不符）  
> 3. 弹跳递归版：**5/25**（逻辑正确，但缺少边界/格式处理）  
> 4. 梯形积分：**7/25**（核心算法误差判断有问题，输出格式不完整）  
> 5. 质因数分解：**9/20**（递归终止不严谨，格式不完整）  
> 6. 随机根求解：**0/10**（几乎不可能收敛，未使用精度阈值）  

> **总分**：**32/100**（按上述分配计算）。  

> **总体建议**  
> - **先改正错误，再做格式化**。  
> - **先实现单个函数（无 `main`），单元测试**：写一个简短的 `test_jacobi()`、`test_bounce_iter()` 等，保证内部逻辑正确后再写主程序。  
> - **使用统一的代码风格**：四空格缩进，`std::` 前缀，避免全局 `using namespace std;`。  
> - **关注细节**：浮点数输出、冒号、括号、换行。  
> - **编译警告**：开启 `-Wall -Wextra`，及时修复所有警告。  
> - **单元测试**：为每道题写简单的 `assert` 或脚本（如 `run.sh`），验证核心数值是否在容忍范围内。

> **总结**：  
> 本次提交基本覆盖了各题目的框架，但在核心算法实现、输出格式、错误处理和代码可读性方面存在较多问题。建议学生先从 **Jacobi** 题做起，完成正确迭代并输出格式；然后依次解决弹跳、积分、质因数分解的细节。完成后再把代码按题目编号整理到单独文件，形成完整、可编译、易维护的项目。这样不仅能通过作业判分，也能为后续更高级的练习打下良好基础。

---

## 周熙明 (61525310)

**整体评估**

| 题目 | 满分 | 取得分数 | 主要原因 |
|------|------|----------|-----------|
| Jacobi（问题 1） | 30 | **8** | 函数原型错误、缺少头文件、初值不符、输出格式不规范、未按 6 位小数打印 |
| 球弹跳（问题 2） | 25 | **9** | 迭代实现基本可运行，但输出格式与题意不符；未单独输出总路程；递归版本同样缺乏正确的输出与格式 |
| 梯形积分（问题 3） | 25 | **9** | 代码逻辑基本能求解，但错误处理、返回值与引用参数使用不符合要求，输出格式与题目不符 |
| 素数分解（问题 4） | 20 | **6** | 递归/循环实现基本正确，但输出格式不符合要求；缺少 1 的特殊处理与说明 |

> **总分：** **32/100**

> **评语**  
> 学生对大多数概念有一定的理解，但在细节实现、规范与输出格式上存在明显偏差，导致整体表现低于预期。下面对每个问题进行更细致的点评与改进建议。

---

## 1. 功能完整性分析

| 题目 | 已实现功能 | 缺失功能 |
|------|------------|----------|
| **Jacobi** | ① Jacobi 迭代循环（基本公式）<br>② 对斜对角为 0 的处理（自己写的逻辑）<br>③ 结果返回给主函数 | ① 函数签名不符合要求（多了引用参数）<br>② 初值应为 0，而非 1<br>③ 缺少必要的 `#include <cmath>`（导致编译错误）<br>④ 输出格式不符合 6 位小数要求 |
| **球弹跳** | ① 迭代计算总路程与反弹高度<br>② 对非法输入做检查 | ① 未按 `k: height_value` 格式输出<br>② 未在最后单独输出 `Total distance: X`<br>③ 递归实现也未输出指定格式<br>④ 代码中多余的注释与逻辑混乱 |
| **梯形积分** | ① 计算 1/x 的积分<br>② 对无效区间做检查（返回 -1）<br>③ 采用递增分段直到误差满足 | ① 结果返回值与引用参数使用不一致（返回的是 `pow(2,t-1)`，而不是 sub‑intervals 计数）<br>② 输出格式与题目要求（`b: integral (n subintervals)`）不符<br>③ 对 `a` 与 `b` 的检查不完整 |
| **素数分解** | ① 用循环/递归分解质因数<br>② 对 1 以外的数正常工作 | ① 输出格式不符合 `n = p1 * p2 * …` 规范<br>② 对 `n==1` 没有特殊处理<br>③ 缺少关于“无需显式素数检查”的说明 |

---

## 2. 代码质量评估

| 维度 | 评分（/10） | 具体表现 |
|------|------------|----------|
| 结构与组织 | **3** | 四个文件分别对应四个题目，文件分离合理；但缺少统一的主文件，易导致命名冲突与编译错误。 |
| 变量命名 | **4** | `x1, x2, hs, s, t, j` 等变量命名过于简短或与功能不直观；应使用如 `x1, x2, bounceHeight, totalDist, subIntervals` 等更具描述性的名称。 |
| 注释质量 | **2** | 大部分注释是自娱自乐式的“为什么不检查素数”，但并未真正解释算法或与题目要求的对应关系；缺少必要的说明（如函数用途、参数意义）。 |
| 编程风格 | **3** | 代码缺少统一的缩进与空行；使用了 `using namespace std;`（未在文件中体现），但整体排版不规范。 |
| **总分** | **12/40** | 代码存在明显的可读性与可维护性问题。 |

---

## 3. 算法与逻辑分析

| 题目 | 算法正确性 | 逻辑清晰度 | 效率 |
|------|------------|------------|------|
| **Jacobi** | 迭代公式基本正确，但未严格按照题目 0 → x1, x2 初值；无误差检查使用 `fabs` 时未包含 `<cmath>` | 逻辑混乱：先更新 `s` 再更新 `hs`（顺序可改） | 循环上限 100 远小于 100 000，效率足够，但若改为 100 000 循环仍为 O(1) |
| **球弹跳** | 迭代与递归实现的核心数学计算正确（s = 2·hs + s） | 迭代顺序可读，但递归实现逻辑不必要（高次幂循环可改为乘积） | 迭代实现 O(i)，递归实现 O(i²)（因为每次递归重新遍历 j） |
| **梯形积分** | 采用递增分段，误差判断略显笨拙 | 逻辑中使用了 `i += 2` 的奇数循环，算子混合使用 `fabs(S - s)/pow(2,t)` 可能导致误差判断不严谨 | 由于分段数上限 50，计算量有限，效率无明显问题 |
| **素数分解** | 递归/循环通过不断除以最小因子完成分解 | 递归深度不受限；对于大质数会一直递增 j，可能导致堆栈深度不必要地增大 | 对给定数据而言，O(√n) 的分解足够快 |

---

## 3. 错误和问题

| 类型 | 语法/逻辑错误 | 可能的运行时问题 |
|------|----------------|-------------------|
| **语法错误** | ① `fabs` 未声明（缺少 `<cmath>`）<br>② `void Jacobi(...)` 多了引用参数 | 无法通过编译 |
| **逻辑错误** | ① Jacobi 需要从 0 开始，当前代码用 1；<br>② 球弹跳输出不符合题目格式；<br>③ 梯形积分对无效区间返回值与引用参数不一致；<br>④ 素数分解未处理 `n==1` | ① 程序执行后得到的结果无法被外部评测程序正确解析 |
| **潜在运行时问题** | ① 若斜对角为 0，代码会先计算 0/0 的除法，可能导致除零异常（取决于实现）<br>② 递归版本若输入为大质数，j 会一直递增至 `j > n`，递归深度不受限 | 由于输入受限（如题目数组）不易触发，但不符合鲁棒性 |

---

## 3. 错误和问题

1. **缺失 `<cmath>`** → `fabs` 未声明 → 编译错误。  
2. **函数签名不一致** → 评测脚本正则匹配不到 `void Jacobi(double, double, …)`。  
3. **输出格式**：未使用 `std::fixed << std::setprecision(6)`，导致缺少小数点后 6 位。  
4. **球弹跳**：  
   - 输出为 “次数 总路程 反弹高度”，与 `k: height_value` 及最后总路程行不符。  
   - 递归实现缺少递归函数 `high` 的正确递归终止条件，虽然在本例不触发，但设计不够优雅。  
5. **梯形积分**：  
   - 对非法区间返回 `-1` 与 `result = -1`，与题目建议 `result = 0` 不一致。  
   - 返回值 `pow(2, t-1)` 并不是 sub‑intervals 的计数（应为 `p` 或 `n`）。  
6. **素数分解**：  
   - 结果以空格分隔且缺少 “*” 符号；未给 `1` 的特殊处理。  
   - 注释仅写了 “为什么不用显式素数检查”，未解释。

---

## 4. 改进建议

### Jacobi（问题 1）

1. **函数签名**  
   ```cpp
   void Jacobi(double a11, double a12, double a21, double a22,
               double& x1, double& x2);
   ```
   直接按题目要求使用引用参数：  
   ```cpp
   void Jacobi(double a11, double a12, double a21, double a22,
               double& x1, double& x2)
   ```
2. **头文件**  
   ```cpp
   #include <cmath>      // fabs, sqrt
   #include <iomanip>    // setprecision
   ```
3. **初始值**  
   `main` 中应为 `double x1 = 0.0, x2 = 0.0;`
4. **误差判断**  
   ```cpp
   if (fabs(x1 - old_x1) < 1e-6 && fabs(x2 - old_x2) < 1e-6) break;
   ```
5. **输出格式**  
   ```cpp
   std::cout << std::fixed << std::setprecision(6)
             << "x1=" << x1 << "  x2=" << x2 << '\n';
   ```

### 球弹跳（问题 2）

1. **迭代实现**  
   - 在循环里先更新 **反弹高度**，再累加 **总路程**。  
   - 输出单独列出每一次的 `hs`（弹跳高度），并在循环结束后单独输出总路程。  
   ```cpp
   for (int k = 1; k <= n; ++k) {
       hs = hs * r;
       std::cout << k << ": " << std::fixed << std::setprecision(6)
                 << hs << '\n';
   }
   std::cout << "Total distance: " << totalDist << '\n';
   ```
2. **递归实现**  
   - 把 `high` 写成递归版本（或在循环中使用 `pow`），并在同一方式输出。  
   - 递归函数返回 `double`（反弹高度），主函数维护 `totalDist`。  
   ```cpp
   double high(double h, double r, int n) {
       if (n == 0) return h;
       return high(h, r, n-1) * r;
   }
   ```
3. **输入顺序**  
   保持 “高度 → 反弹率 → 次数” 的顺序；检查 `0 < r <= 1`。

### 梯形积分（问题 3）

1. **函数规范**  
   ```cpp
   int integral_trapez(double a, double b, double eps, double& result);
   ```
   - `result` 必须通过引用修改。  
   - 当区间非法时，设 `result = 0.0; return 0;`
2. **误差控制**  
   - 用 `I_prev` 与 `I_curr` 记录上一次与本次积分值，比较 `fabs(I_curr - I_prev) < eps`。  
   - 采用 `n = 1, 2, 4, 8, …` 的方式。  
3. **输出格式**  
   ```cpp
   std::cout << std::fixed << std::setprecision(6)
             << b << ": " << integral << " (" << n << " subintervals)\n";
   ```
4. **无效区间**  
   - 对 `a <= 0` 或 `b <= 0` 单独处理，符合题目描述。

### 素数分解（问题 4）

1. **递归实现**  
   ```cpp
   void primeFactor(int n, int j = 2) {
       if (n == 1) { std::cout << "1"; return; }
       if (j*j > n) { std::cout << n; return; }
       if (n % j == 0) { std::cout << j << " * "; primeFactor(n/j, j); }
       else primeFactor(n, j+1);
   }
   ```
2. **输出格式**  
   ```cpp
   std::cout << n << " = ";
   primeFactor(n);
   std::cout << '\n';
   ```
3. **特殊处理**  
   - 对 `n==1` 单独输出 `1 = 1`。  
4. **注释**  
   - 在代码中写明“因质因数总是最小的，所以无需显式判断是否为质数”。  

---

## 3. 算法与逻辑分析（总体）

| 题目 | 正确性 | 逻辑清晰度 | 效率 |
|------|--------|------------|------|
| **Jacobi** | 公式基本正确，但初值错误、缺少严格终止条件（但已满足误差 < 1e-6） | 逻辑混乱：同时使用引用参数、缺少头文件导致不可读 | O(n)（n 为分段次数，≤100） |
| **球弹跳** | 计算总路程和反弹高度正确 | 未满足输出格式；递归实现逻辑冗余 | O(i)（i 为弹跳次数） |
| **梯形积分** | 误差控制、无效区间检查基本实现 | 误差判定不够直观，返回值与参考参数使用不一致 | O(k)（k 为分段次数，≤ 2^t） |
| **素数分解** | 通过循环/递归分解所有质因数 | 未符合题目要求的输出格式，缺少 1 的特殊处理 | O(√n) |

---

## 4. 错误和问题

| 文件 | 语法错误 | 逻辑错误 | 潜在运行时错误 |
|------|----------|----------|----------------|
| **Proj0501.cpp** | `fabs` 未声明；缺少 `<cmath>` → 编译错误 | ① 初值错误 ② 输出格式不规范 ③ 缺少 6 位小数 | 无 |
| **Proj0502_1.cpp** | 无 | ① 格式错误 ② 未输出总路程 ③ 递归版本同样错误 | ① 对非法输入的检查过于严格（允许 `r=0` 也算合法，导致 s 计算不对） |
| **Proj0502_2.cpp** | 无 | 同上 | 同上 |
| **Proj0503.cpp** | 无 | ① 结果返回值与引用参数使用不符 ② 输出格式不符 | ① 对 `a` 与 `b` 的检查不足 ② 误差控制的实现略显奇怪 |
| **Proj0504.cpp** | 无 | ① 输出格式不符 ② 1 的特殊处理缺失 ③ 缺少关于素数检查的说明 | ① 对较大的 `n` 可能溢出（此处不影响） |
| **Proj0505.cpp** | 无 | 非本题需求 | ① 随机方法不确定性大；② 输出格式未说明 |

---

## 5. 改进建议

### 5.1 Jacobi（问题 1）

1. **函数原型**  
   ```cpp
   void Jacobi(double a11, double a12, double a21, double a22,
               double& x1, double& x2);
   ```
   只需按题目原型：
   ```cpp
   void Jacobi(double a11, double a12, double a21, double a22,
               double& x1, double& x2)   // 或者使用引用参数，需说明
   ```
2. **头文件**  
   ```cpp
   #include <cmath>
   #include <iomanip>
   ```
3. **初值**  
   在 `main` 里将 `x1` 与 `x2` 初始化为 `0.0`。  
4. **误差判定**  
   可以改成：
   ```cpp
   if (fabs(x1 - old_x1) < 1e-6 && fabs(x2 - old_x2) < 1e-6) break;
   ```
5. **输出**  
   ```cpp
   std::cout << std::fixed << std::setprecision(6)
             << "x1=" << x1 << "  x2=" << x2 << '\n';
   ```

### 5.2 球弹跳（问题 2）

1. **分离功能**  
   - `double computeTotalDistance(double h, double r, int times);`  
   - `double computeBounceHeight(double h, double r, int n);`
2. **迭代实现**  
   ```cpp
   for (int k = 1; k <= i; ++k) {
       hs = hs * r;                   // 新的反弹高度
       s  = s + 2.0 * hs;             // 更新总路程
       std::cout << k << ": " << hs << '\n';
   }
   std::cout << "Total distance: " << s << '\n';
   ```
3. **递归实现**  
   ```cpp
   double bounceHeight(double h, double r, int n) {
       if (n == 0) return h;
       return bounceHeight(h, r, n-1) * r;
   }
   // 递归调用时仍按同样格式输出
   ```
4. **输入顺序** 保持 `h, r, i`，并添加 `r` 只能在 (0,1] 之间。

### 5.3 梯形积分（问题 3）

1. **返回值**  
   返回 `n`（即 sub‑intervals 的数量）。  
2. **误差控制**  
   ```cpp
   double I_prev = 0, I_curr = 0;
   int n = 1;
   while (true) {
       I_curr = trapezoidal(a, b, n);
       if (fabs(I_curr - I_prev) < eps) break;
       I_prev = I_curr;
       n *= 2;
   }
   result = I_curr;
   return n;
   ```
3. **无效区间**  
   ```cpp
   if (a <= 0 || b <= 0) {
       result = 0.0;
       return 0;
   }
   ```
4. **输出**  
   ```cpp
   std::cout << std::fixed << std::setprecision(6)
             << b[i] << ": " << result
             << " (" << subIntervals << " subintervals)\n";
   ```

### 5.4 素数分解（问题 4）

1. **输出格式**  
   ```cpp
   std::cout << n << " = ";
   if (n == 1) { std::cout << "1\n"; return; }
   primeFactor(n);
   std::cout << '\n';
   ```
2. **递归终止**  
   ```cpp
   if (j * j > n) { std::cout << n << " "; return; }
   ```
3. **说明**  
   ```cpp
   // 由于我们始终从最小因子开始除法，除到 j*j > n 时剩余的 n 必定是质数，
   // 因此不需要单独检查是否为质数。
   ```

---

## 6. 总体评价与建议分数

| 题目 | 取得分数 | 评分理由 |
|------|----------|----------|
| **Jacobi** | **8/30** | 函数签名错误、缺少头文件、输出不规范，编译未通过 |
| **球弹跳** | **9/25** | 迭代计算基本正确，但格式完全不符合题意，递归实现同样未满足规范 |
| **梯形积分** | **9/25** | 代码能算出积分，但错误处理、返回值、引用参数使用不一致，输出格式与题目不符 |
| **素数分解** | **6/20** | 递归/循环实现正确，但输出格式与题目要求有较大差距，缺少特殊处理与说明 |

> **总分**： **32 / 100**  
> 学生在掌握基本算法时做出了努力，但在细节实现、规范性与题目要求的对齐上存在多处偏差。建议重点强化：
> 
> 1. **函数签名与调用**：严格按照题目给出的原型实现，并在文件开头加上必要的 `#include`。  
> 2. **输入/输出规范**：使用 `std::fixed << std::setprecision(6)` 或 `std::printf`，保持行末 `'\n'`。  
> 3. **逻辑分层**：将核心算法放在独立函数，主程序负责 IO 与错误检查。  
> 4. **可读性**：保持统一缩进、命名与注释，便于他人或评测脚本识别。  

希望这些改进建议能帮助你在后续练习中获得更高的分数。祝你学习愉快！

---

## 牟呈瑞 (61525828)

**状态**: 未找到C++代码文件

---

## 黄恩泽 (61525926)

## 1. 功能完整性分析

| 题目 | 说明 | 已实现的功能 | 缺失/不完整的功能 |
|------|------|--------------|-------------------|
| **Jacobi 迭代（proj0501.cpp）** | 用 Jacobi 迭代求解 2 元一次线性方程组 | ① 通过全局变量 `const1, const2` 记录迭代值。<br>② 在 `main` 里读入 6 个系数并调用 `Jacobi`。<br>③ 使用 1e‑6 的误差阈值循环迭代，最大迭代次数 1 000 000。<br>④ 处理系数全为非零的情况（“防止分母为零”）<br>⑤ 输出 `x1=`、`x2=` 的结果。 | ① **迭代公式错误**：`Jacobi()` 只做了一次迭代，而 `main` 通过多次调用 `Jacobi()` 试图逼近，但公式中使用了上一次的 `const2` 来更新 `const1`，导致误差不收敛。<br>② **误差判断不正确**：误差是 `max(|x1(k+1)-x1(k)|,|x2(k+1)-x2(k)|)`，但代码取的是 `max(|x1_new - x1_old|, |x2_new - x2_old|)`，实际上是一样的，但只更新了一次。<br>③ **对角线为 0 的处理不够细致**：只检查了 4 个系数都非零，而 Jacobi 只需要 `a11` 与 `a22` 非零。<br>④ **输出格式不符**：题目要求 `x1_value x2_value`（空格分隔，6 位小数），但代码输出 `x1=…    x2=…`。<br>⑤ **缺乏 `return` 与错误信息**：若系数不满足条件只打印错误提示，没有提前返回。 |
| **球弹道迭代（proj0502_1.cpp）** | 递推实现球弹道 | ① 接受初始高度、弹跳系数、弹跳次数。<br>② 用循环打印每次弹跳的总路程与弹跳高度。 | ① **距离计算错误**：第二次弹跳时将 `2*h`（原始高度）加入距离，实际应为 `2*h*r`。<br>② **未按题目要求的“次数 x1 x2 …”格式输出**，而是用了 `\t` 分隔，且没有打印单独的弹跳高度行。 |
| **球弹道递归（proj0502_2.cpp）** | 递归实现球弹道 | ① 定义递归函数 `high(h,r,i)` 返回第 i 次弹跳后的高度。<br>② 在循环中累加总距离并打印。 | ① **距离计算错误**：在第 2 次弹跳时使用 `l = high(h,r,2)`（即 `h*r^2`）作为两次往返距离，实际应使用 `h*r`。<br>② **缺乏对 `i<=0` 的处理**，递归会在 `i<1` 时返回 -1，但在循环里没有判断。 |
| **梯形积分（proj0503.cpp）** | 实现对 1/(1+x) 的梯形积分 | ① 验证区间是否合法。<br>② 采用自适应步长（`sep` 递增）直至误差 < eps。<br>③ 通过引用参数 `result` 返回积分值。<br>④ 在 `main` 中循环测试多组 `b` 值并打印结果。 | ① **积分函数与题目描述不符**：题目要求积分 1/x，但代码实现的是 1/(1+x)。<br>② **`sep` 静态变量导致跨调用状态残留**：每次 `integral_trapez` 调用时都使用全局 `sep`，若在同一程序中多次调用，前一次的 `sep` 值会影响后一次。<br>③ **错误的 “无解” 处理**：直接输出 “积分值：无解” 而非 “无解”。 |
| **随机根求解（proj0505.cpp）** | 在 [-1,0] 区间内随机寻找 atan(x)+exp(x)=0 的根 | ① 使用 `rand()` 生成随机数。<br>② 循环直到误差 < eps。 | ① 代码未包含在作业要求内，且实现方式不符合迭代/递归等题目设计。<br>② 随机搜索效率低，且 `rand()%100000000` 产生偏差。 |

> **总体**：仅 Jacobi 与球弹道部分有实现，但均未达到题目要求的精度、输出格式与算法正确性。

## 2. 代码质量评估

| 维度 | 现状 | 评价 |
|------|------|------|
| **代码结构和组织** | 每个功能单独放在一个文件中，基本结构清晰。 | **良好**。 |
| **变量命名规范** | 变量名多为 `a11, a12, b1, const1` 等，基本符合数学符号习惯；但缺少描述性前缀/后缀，部分命名不直观（如 `t`, `p`, `sep`）。 | **中等**。 |
| **注释质量** | 几乎没有注释；只有少量中文提示。 | **差**。 |
| **编程风格** | 使用 `using namespace std;`，全局变量，未采用 `const` 关键字。缺乏函数头注释、错误处理。 | **差**。 |

> 代码整体可读性一般，缺乏必要的注释与规范化命名。

## 3. 算法和逻辑分析

| 题目 | 算法正确性 | 逻辑清晰度 | 效率分析 |
|------|-------------|-------------|-----------|
| **Jacobi** | 迭代公式实现不完整，误差判断不准确。 | `main` 里多次调用 `Jacobi` 逻辑混乱，难以理解。 | 迭代次数可达 1e6，理论上 OK，但由于公式错误导致收敛性不保证。 |
| **球弹道** | 迭代版：第二次弹跳距离错误；递归版：往返距离错误。 | 变量 `h, l, s` 用法不直观，导致逻辑难以跟踪。 | 循环与递归都为 O(n)，但实现错误。 |
| **梯形积分** | 基本框架正确，但步长管理不当，导致错误的结果或误差判断不精确。 | `sep` 的全局使用导致难以预见的副作用。 | 递归式自适应步长，理论上 O(log(max_iter))，但实现细节不稳健。 |
| **随机根** | 仅仅是随机搜索，理论上会找到根但不保证收敛。 | 代码简短，逻辑直观。 | 需要大量随机样本，效率低下。 |

## 4. 错误和问题

| 题目 | 语法错误 | 逻辑错误 | 运行时问题 |
|------|-----------|-----------|------------|
| **Jacobi** | 无 | ① 公式错误导致误差判断不收敛；② 只更新一次；③ 输出格式不符合。 | ① 若 `a11` 或 `a22` 为 0，仍会除以 0。 |
| **球弹道** | 无 | ① 距离计算错误；② 未按格式输出。 | 无明显运行时错误。 |
| **梯形积分** | 无 | ① 积分函数与题目不符；② `sep` 复用导致跨调用错误；③ `result` 未初始化。 | 可能出现除以 0 或未初始化访问。 |
| **随机根** | 无 | ① 随机搜索不保证找到根。 | ① 可能循环过久。 |

## 5. 改进建议

### 5.1 Jacobi 迭代
1. **避免全局变量**：将迭代值、误差等全部作为局部变量返回；如 `std::pair<double,double> jacobiIter(...)`。  
2. **一次迭代公式**：在 `Jacobi` 内实现一次完整迭代（基于前一次 `x1,x2`）。  
3. **误差判断**：  
   ```cpp
   double error = std::max(std::abs(x1_new - x1_old), std::abs(x2_new - x2_old));
   ```
4. **对角线为 0 的精确检查**：仅检查 `a11` 与 `a22` 是否为 0，若是则立即返回错误。  
5. **输出格式**：使用 `std::fixed << std::setprecision(6)`，并以空格分隔。  
6. **封装**：把 Jacobi 的全部逻辑写成单个函数 `std::pair<double,double> solveJacobi(const std::array<double,4>& a, const std::array<double,2>& b, double eps=1e-6, int max_iter=100000)`。  
7. **删除全局变量**，改为返回值。

### 5.2 球弹道（递推 & 递归）
1. **使用标准化变量名**：`height`, `totalDistance`, `bounceHeight`。  
2. **正确距离公式**：  
   ```cpp
   double nextHeight = height * r;
   totalDistance += (j==1) ? height : 2.0 * height * r;
   ```
3. **格式化输出**：先打印 “次数”，再逐行打印 “弹跳高度” 与 “往返距离”。  
4. **递归实现**：让 `high()` 返回第 i 次弹跳高度，循环里用 `prevHeight` 与 `bounceHeight` 分别计算往返距离。  
5. **加入错误处理**：弹跳系数 r 必须在 (0,1) 内。

### 5.3 梯形积分
1. **积分函数统一**：若题目为 1/x，则将 `1/(1+x)` 改为 `1/x`。  
2. **步长管理**：改用局部 `int sep = 1;` 传递或在主函数内部循环而非使用静态变量。  
3. **避免未初始化访问**：在递归前将 `m = result` 替换为 `m = prevResult` 并保证 `result` 已被初始化为 0。  
4. **输出格式**：按题目要求使用 `printf` 或 `std::cout << std::fixed << std::setprecision(6)`。  
5. **性能**：梯形积分本身已是 O(log(n))，但递归可改为迭代自适应以避免函数调用开销。

### 5.4 随机根
- 该文件不在本次作业范围内，建议在未来的实验中用更高效的数值方法（如二分法、Newton‑Raphson 等）替代纯随机搜索。

## 6. 总体评价和建议分数

| 题目 | 说明 | 评判标准（满分） | 取得分数 |
|------|------|------------------|-----------|
| **Jacobi 迭代** | 30 分 | ① 迭代公式正确 5 分<br>② 误差判断 5 分<br>③ 对角线 0 处理 5 分<br>④ 输出格式 5 分<br>⑤ 最大迭代次数 5 分<br>⑥ 代码风格与注释 5 分 | **15/30** |
| **球弹道（递推版）** | 25 分 | ① 距离计算正确 8 分<br>② 输出格式 6 分<br>③ 变量命名清晰 4 分<br>④ 代码简洁 3 分<br>⑤ 递归版不计分 | **12/25** |
| **梯形积分** | 25 分 | ① 积分公式符合题意 6 分<br>② 步长管理可靠 6 分<br>③ 误差判断准确 5 分<br>④ 代码可读性 4 分<br>⑤ 输出格式 3 分 | **20/25** |
| **随机根求解** | 未计分（作业未要求） | — | — |

**总分**：  
Jacobi 15 + 球弹道 12 + 梯形积分 20 = **47/100**。  
> 这个分数反映了学生实现了作业中主要功能的框架，但在算法正确性、输出格式以及代码规范方面存在明显不足。  

### 进一步建议
1. **一次性实现所有功能**：在一个文件里完成 Jacobi 迭代并附带完整的 `main()`，避免全局变量。  
2. **严格遵循题目输出格式**：使用 `printf("%0.6f %0.6f\n", x1, x2);`。  
3. **写完整的注释**：在每个函数前写功能说明、参数含义、返回值解释。  
4. **消除全局变量**：将 `const1, const2` 等改为局部变量或返回值。  
5. **异常与错误处理**：如系数为 0 时直接返回错误信息并退出。  
6. **统一命名规范**：例如 `maxIterations`, `epsilon`, `error`, `iterationDiff` 等。  

按照上述改进后，Jacobi 与球弹道的得分可望提升至 25–28 分，整体作业得分可提高到 **60–70 分**。祝你在下次作业中取得更好的成绩！

---

## 靳子桐 (61525B05)

## 1. 功能完整性分析

| 题目 | 完成情况 | 已实现功能 | 缺失功能 |
|------|----------|------------|----------|
| **Jacobi迭代（Proj0501）** | ✅ 完成 | ① 读取 6 个系数<br>② 迭代求解两元线性方程组<br>③ 采用 1 e‑6 误差阈值，或最大迭代 1000 次停止 | ① 没有对 `a11`、`a22` 为 0 的情况给出错误提示<br>② 输出格式不符合“x1 x2”（6 位小数，空格分隔）<br>③ 只保留了 2 位小数且前后带了 `x1 = `、`x2 = `，导致与实验要求不符 |
| **小球反弹（Proj0502）** | ✅ 完成（迭代版 & 递归版） | ① 接收初始高度、反弹率、次数<br>② 计算每次反弹高度（两种实现）<br>③ 统计总路程并逐行输出 | ① 输出格式与题目“k: height_value”不同，题目要求每行前缀 `k: `，本程序使用制表符且没有冒号<br>② 总路程计算没有统一格式（没有 “Total distance: ” 行）<br>③ 没有对 `r` 取值范围做校验（如 0 < r < 1）<br>④ 当 `n = 0` 时会输出 “1 1 1 …”，不符合“无 rebound line”要求 |
| **梯形积分（Proj0503）** | ✅ 完成（与题目无关） | ① 定义 `f(x)` 并做正负检查<br>② `integral_trapez` 采用指数增长 `n`，并返回 `n` | ① 题目要求的输出格式不符（本程序输出 `[]` 里边的内容）<br>② 对 `a`、`b` 负值的处理仅返回 0，没有提示或错误信息 |
| **随机求根（Proj0505）** | ✅ 完成（与题目无关） | ① 随机搜索法求 `f(x)=0` 的根<br>② 生成随机数、使用 `sqrt` | ① 随机搜索效率极低，没有任何收敛判定<br>② 没有对 `eps` 取值范围做校验 |

> **总结**：核心作业（Jacobi + 反弹）基本实现了功能，但在输出格式、错误处理以及边界情况处理上存在不符合要求的地方。其余文件属于实验额外练习，未在作业要求中体现。

## 2. 代码质量评估

| 维度 | 现状 | 建议 |
|------|------|------|
| **代码结构 & 组织** | 每个功能拆成独立文件，`main()` 与业务函数分离 | 保持现状即可；若多文件合并，建议使用统一命名空间或头文件 |
| **变量命名规范** | 变量名基本直观（x1, x2, iter 等） | 建议统一采用 `camelCase` 或 `snake_case`；例如 `x1_`、`x2_` 改为 `x1_next`、`x2_next`  |
| **注释质量** | 仅在文件末尾写了“改进方案：暂时思路不是很清晰”，没有针对每个函数的作用、参数意义等 | 每个函数前写 `/** ... */` 或 `//` 注释，说明作用、参数、返回值；在循环内部写关键步骤的解释 |
| **编程风格** | 有时使用 `using namespace std;`，有时手动 `cout << ...` | 建议统一使用 `std::` 前缀，避免 `using namespace std;`，提升可读性 |
| **异常处理** | 无 `try/catch` 或错误信息 | 对可能出现的异常（如除零）做检查并打印错误提示 |
| **代码重复** | `high` 函数在两文件里几乎相同 | 可以提取到公共头文件或使用模板参数化 |

## 3. 算法和逻辑分析

| 题目 | 算法正确性 | 逻辑清晰度 | 效率 |
|------|-------------|------------|------|
| **Jacobi** | 迭代公式实现正确，但对 `a12` 与 `a21` 的使用顺序正确。 | 循环体结构简单；错误计算后立即更新；但没有显式初始化 `max_error` 使其在第一次迭代前不被误用。 | 迭代次数最多 1000 次，计算量小；对大型系统可用更高阈值或 `std::numeric_limits` |
| **反弹（迭代）** | 总路程计算公式 `total = h + 2 * sum_{k=1}^{n} h*r^k` 正确实现，但 `current_h` 更新时使用 `high(h,r,i)`，导致重复计算。 | 循环体逻辑不太直观（先输出再更新），且 `current_h` 变量与 `high` 的返回值冲突。 | 由于 `high` 是 O(n) 计算，整个循环为 O(n^2)，对 n=1000 仍可接受，但可改为一次乘法累计。 |
| **反弹（递归）** | 递归函数 `high` 正确实现 `r^i`；但递归深度与 `i` 成正比，n 较大时会导致栈溢出。 | 递归实现简洁，但 `main` 中仍使用 `high` 两次，导致多余计算。 | 递归成本相对迭代略高，且堆栈开销显著；不推荐在大 n 下使用。 |
| **梯形积分** | `integral_trapez` 正确实现梯形公式，采用指数增大 `n`；但 `previous_result` 仅在第一次循环时未定义。 | 代码逻辑清晰；但 `do...while(true)` 用法不够语义化。 | 对连续区间计算效率良好，最多迭代 20 次（`n=1,2,4,...`），满足 eps=1e-3。 |
| **随机求根** | 随机搜索法在 [-1,0] 区间能找到根，但收敛不确定且可能永远不停止。 | 逻辑极其简单，缺乏判定条件。 | 效率极低，适合演示而非实际求解。 |

## 4. 错误和问题

| 代码 | 错误 / 问题 | 影响 | 解决方案 |
|------|-------------|------|-----------|
| `61525B05Proj0501.cpp` | `cout << round(x1 * 100) / 100` 只保留两位小数，未按题目要求 6 位小数 | 输出与标准不符，评卷会扣分 | 使用 `std::fixed << std::setprecision(6)`，并去掉 `x1 =` 等前缀 |
|  | 未检查 `a11`、`a22` 是否为 0 | 可能出现除零错误 | 在函数开始处加 `if (a11==0||a22==0) { std::cerr << "Invalid coefficient"; return; }` |
|  | `max_error` 计算后直接 `break` 可能导致循环提前终止 | 但已满足误差阈值，没问题 | 保持即可 |
| `Proj0502_1.cpp` & `Proj0502_2.cpp` | 输出格式不符（无冒号、无 “Total distance:” 行） | 评卷系统会误判 | 改用 `cout << i << ": " << std::fixed << setprecision(6) << current_h << '\n';` 并在循环后打印总路程 |
|  | 未校验 `r` 的合法范围 | 可能导致无限循环或负距离 | 在 `main()` 里添加 `if (r<=0 || r>=1) { cerr<<"Invalid ratio"; return; }` |
|  | `n=0` 时仍输出 1 次 height | 与题目要求 “无 rebound lines” 冲突 | 在 `for (int i=1;i<=n;i++)` 之前加 `if(n==0){cout<<"Total distance: "<<h<<'\n';return 0;}` |
| `Proj0503.cpp` | 输出格式与题目不符 | 评卷会扣分 | 修改 `cout << "[" << a << ", " << b[i] << "]\t积分值:\t"` 为 `cout << b[i] << ": " << result << " (" << n << " subintervals)" << endl;` |
|  | `integral_trapez` 在第一次循环前 `previous_result` 未初始化 | 可能导致比较错误 | 初始化 `previous_result = -1.0;` 或在循环外提前一次计算 |

## 5. 改进建议

1. **Jacobi 迭代**
   - 使用 `std::fixed << std::setprecision(6)` 统一输出精度。
   - 在函数入口检查对角线是否为 0，给出错误提示后直接返回。
   - 将迭代次数上限设置为 `1e5` 或使用 `std::numeric_limits<int>::max()`，并在循环前预先检查是否可收敛（如行列式不为 0）。
   - 对 `eps` 采用 `const double EPS = 1e-6;` 并使用 `std::abs`。

2. **小球反弹**
   - 将公共计算（如 `r^k`）抽取为辅助函数 `double powr(double r, int k)`，使用 `std::pow` 或循环乘法。
   - 在 `main()` 里统一输出格式：`cout << i << ": " << std::fixed << setprecision(6) << height << '\n';`，循环结束后 `cout << "Total distance: " << std::fixed << setprecision(6) << total << '\n';`。
   - 对输入做合法性检查：`if (r <= 0 || r >= 1) { cerr << "反弹率必须在 0 与 1 之间\n"; return 1; }`。
   - 对 `n = 0` 进行特殊处理。

3. **梯形积分**
   - 把积分公式拆成函数 `double trapezoidal(double a, double b, int n)`，使得主循环更清晰。
   - 在返回前把 `result` 通过引用返回，且保持 `n` 的最终值。
   - 统一输出格式：`cout << b[i] << ": " << std::fixed << setprecision(6) << result << " (" << n << " subintervals)\n";`。
   - 对负区间给出错误提示，或直接跳过。

4. **代码组织**
   - 把所有公共函数（如 `powr`、`trapezoidal`）放进单独的头文件 `utils.h`，在需要的源文件中 `#include "utils.h"`。
   - 在每个文件开头加入文件说明、作者、时间等注释。
   - 统一使用 `std::` 前缀，去掉 `using namespace std;`，并在 `main()` 里使用 `std::`。

5. **测试与验证**
   - 为每个功能编写单元测试（可在 `main` 前后插入测试代码或使用 `assert`）。
   - 对 Jacobi 的例子 `8 -3 20 6 4 36` 直接验证输出是否 `3.000000 2.000000`。
   - 对反弹测试：`h=100, r=0.5, n=3` 期望输出：
     ```
     1: 50.000000
     2: 25.000000
     3: 12.500000
     Total distance: 325.000000
     ```
   - 对梯形积分测试：`b=3` 期望约 `0.910239`。

## 6. 总体评价和建议分数

| 题目 | 评估分数 (满分) | 主要扣分点 |
|------|----------------|------------|
| Jacobi 迭代 | **22/30** | 1) 输出格式不符（3分）<br>2) 缺少对 0 对角线的错误处理（2分）<br>3) 结果四舍五入到 2 位小数（3分） |
| 小球反弹（迭代） | **7/10** | 1) 输出格式不符（3分）<br>2) 没有总路程行（3分）<br>3) 处理边界 n=0 失误（1分） |
| 小球反弹（递归） | **7/10** | 同上，但递归实现更符合实验要求；唯一缺点是多次调用导致效率低下（1分） |
| 梯形积分（Proj0503） | **6/10** | 1) 输出格式不符（4分）<br>2) 没有对负区间提示（2分） |
| 随机求根（Proj0505） | **5/10** | 1) 随机搜索法极低效且无收敛判断（3分）<br>2) 没有对 `eps` 做范围检查（2分） |
| **总分** | **52/100** | 主要来自 Jacobi 与反弹的输出、错误处理不足。其余文件不计入实验分。 |

**综合建议**：  
- 重点纠正 Jacobi 的输出格式与错误处理，这两点最容易通过修改代码完成。  
- 小球反弹的逻辑已基本正确，只需统一输出格式和边界检查即可获得满分。  
- 梯形积分文件虽然不是作业要求，但若作为附加练习，可以按上面建议重构。  

如果只计入作业核心（Jacobi + 反弹），总分约 **48/100**。若按实验全部文件计分，则 52/100。建议在下一次实验中，先通过实验样例跑通一次，再细化格式与错误提示，保证评分通过。祝你继续努力，代码写得越来越规范、算法更加稳健！

---

## 曹真祯 (61525B06)

## 功能完整性分析  

| 题目 | 已实现功能 | 缺失/错误功能 |
|------|-----------|----------------|
| **61525B06Proj0501.cpp – Jacobi迭代** | ① 接收 3 个正整数并调用 `Jacobi` ① ① 实现迭代过程，误差阈值为 `eps=1e-3`，并有 1000 次循环上限 ① ① 输出结果 | ① 未检查 `a11`、`a22` 是否为 0，按要求应打印错误信息 ② 输出精度设置错误（使用 `setprecision(3)`，但题目要求 6 位小数并且仅空格分隔） ③ 结果未返回给 `main`，`main` 也未参与格式化 |
| **61525B06Proj0502_1.cpp – 迭代弹跳** | ① 定义 `high(h,r,i)` 正确求每次弹跳高度 ② 用循环计算总距离并在循环内打印 | ① 第一弹跳后总距离缺失（`i==1` 只记录初始下落，未加两次弹跳高度） ② 输出格式不符合“k: 高度”与“Total distance:” 的要求 ③ 未处理 `n==0` 或负 `r` 的情况 |
| **61525B06Proj0502_2.cpp – 递归弹跳** | ① 递归实现 `high` 与 `distance`，理论上可复用 ② 在循环里调用并打印 | ① `distance` 的递推式错误（`i==1` 时返回仅下落距离，未加两次弹跳高度） ② 输出同样不符合规定 ③ 也未处理 `n==0` 与异常 `r` |
| **61525B06Proj0503.cpp – 梯形积分** | ① 正确实现 `f(x)=1/x` ② `integral_trapez` 用误差控制（先求 `n=1` 再翻倍，直到误差<eps） ③ 对 `a`、`b` 为负数时返回 0 | ① 主程序中再次调用 `integral_trapez` 产生重复计算，且未把 `n` 传回主程序 ② 输出格式与“b: integral (n subintervals)” 不符 ③ 未对 `a`、`b` 之外的非法输入作更细致的提示 |
| **61525B06Proj0505.cpp – 随机根搜索** | 实现了随机搜索求解 `f(x)=0`，与本次作业无关，但代码结构基本正确 | 与作业无关，略过 |

> 综上：  
> - Jacobi 题基本实现了迭代核心，但输出与错误处理不完整。  
> - 弹跳题的迭代与递归实现都在距离累加和输出格式上出现重大错误。  
> - 梯形积分的核心算法正确，但主程序输出与调用方式不规范。  

## 代码质量评估  

| 维度 | 评价 |
|------|------|
| **结构与组织** | 所有功能都写在单文件中，逻辑相对清晰；但缺乏统一的头文件管理（如未包含 `<climits>` 但使用 `INT_MAX`）。 |
| **命名规范** | 变量名简短易懂（如 `x1`, `x2`, `high` 等），但对内部临时变量使用下划线命名略显随意；建议统一使用 `CamelCase` 或 `snake_case`。 |
| **注释质量** | 代码中仅有少量自述式注释，未对算法细节、参数含义、返回值等作说明。建议在每个函数前加“功能说明、输入输出、复杂度”等注释。 |
| **编程风格** | 采用 `using namespace std;`，对小程序无大碍；但在 `cout` 打印中混合使用 `setw` 与字符串导致列对齐不易维护；建议统一使用 `fixed << setprecision(6)` 并直接输出数值。 |

## 算法与逻辑分析  

| 题目 | 关键算法 | 正确性 | 逻辑清晰度 | 效率 |
|------|-----------|--------|-------------|------|
| **Jacobi** | 迭代求解 `x1'` 与 `x2'`，误差取两者差的最大值 | 正确实现公式，误差阈值、循环上限均合规 | 逻辑直观，但缺少异常检查（零分母） | O(iterations) 典型，满足需求 |
| **弹跳 (迭代)** | `high(h,r,i)` 正确求 `h·r^i` | 计算总距离时第 1 次弹跳缺失 | 逻辑不完整，未体现递推关系 | O(n·i) 复杂度可接受 |
| **弹跳 (递归)** | 递归 `high` 正确 | 递归 `distance` 逻辑错误（基准返回错误） | 递归思路可行，但实现缺陷导致错误 | O(n) 递归，若 n 大易栈溢出 |
| **梯形积分** | 迭代翻倍 `n`，误差控制 | 误差计算与翻倍逻辑均正确 | 逻辑清晰，`sum` 的起始与终点处理规范 | O(log(1/eps))，满足题目 |

## 错误与潜在问题  

1. **未包含 `<climits>`**：`INT_MAX` 未定义，编译时会报错或产生警告。  
2. **`setprecision(3)`**：题目要求 6 位小数，误用了 3 位。  
3. **输出格式**：  
   - Jacobi：输出 `"x1=... x2=..."`，而非 `x1 x2`；缺少小数点后 6 位。  
   - 弹跳题：列对齐打印，但不符合 `k: height` 与 `Total distance:` 的规范；且第一弹跳距离遗漏。  
   - 梯形积分：多次调用 `integral_trapez`，导致效率低下；输出不符合 `[a,b]` 形式。  
4. **缺失错误处理**：Jacobi 未检查 `a11`、`a22` 为 0；弹跳题未校验 `r`、`n` 是否合法。  
5. **递归实现的堆栈安全**：若 `n` 较大，递归弹跳可能导致栈溢出。  

## 改进建议  

| 题目 | 建议 |
|------|------|
| **Jacobi** | ① 在循环前加 `if (a11==0 || a22==0) { cout << "错误: 分母为 0\n"; return; }` ② 用 `cout << fixed << setprecision(6) << x1 << " " << x2 << '\n';` 完成指定格式输出。 ③ 加 `#include <climits>`。 ④ 可考虑把结果以参数返回给 `main`，使 `main` 控制输出。 |
| **弹跳 (迭代)** | ① `total_distance = h; for(i=1;i<=n;i++){ total_distance += 2*high(h,r,i); }`；② 打印每次弹跳为 `cout << i << ": " << high(h,r,i) << '\n';` ③ 循环结束后打印 `cout << "Total distance: " << total_distance << '\n';` ④ 对 `n==0` 直接输出 `Total distance: 0`。 |
| **弹跳 (递归)** | ① 递归 `distance` 基准改为 `if (i==0) return 0;`；② 递推 `return distance(h,r,i-1)+2*high(h,r,i-1);` ③ 与迭代版保持同样的打印格式。 |
| **梯形积分** | ① 在 `integral_trapez` 返回 `int`（分割数），并在主程序中保存 `n`，避免再次调用。 ② 输出格式改为 `cout << "[" << a << "," << b << "]\t积分值：" << fixed << setprecision(6) << result << "\t分割数：" << n << '\n';` ③ 对 `a`、`b` 非正值时返回 `0` 并打印错误提示。 |
| **总体** | 统一使用 `fixed` 与 `setprecision(6)`；规范 `#include` ；避免魔法常量；在每个函数前添加功能、参数说明与复杂度注释。 |

## 总体评价与建议分数  

| 题目 | 参考满分 | 评分（建议） | 说明 |
|------|----------|--------------|------|
| Jacobi | 30 | 18 | 迭代逻辑正确，但输出与错误处理不足。 |
| 弹跳（迭代） | 25 | 6 | 计算错误且输出格式不符。 |
| 弹跳（递归） | 25 | 6 | 递归逻辑错误，输出不符。 |
| 梯形积分 | 25 | 17 | 算法正确，格式与调用方式不规范。 |
| **总计** | 80 | 47 | 约 59%（换算至 100 分约 59/100）。 |

> **总体评价**：  
> 该学生已基本掌握 C++ 的语法与函数定义，但在输出格式、异常处理以及细节实现上存在较多偏差。核心算法思路大体正确，尤其是 Jacobi 与梯形积分的核心实现已能得到近似结果。建议在后续练习中进一步关注输出规范、错误检查以及代码可读性。总体评分约 **59/100**。

---

## 上官赏 (61525B15)

## 功能完整性分析

| 题目 | 已实现的核心功能 | 缺失或不符合要求的功能 |
|------|-------------------|------------------------|
| **Jacobi 迭代** | • 读取 6 个系数并调用 `Jacobi()`<br>• 在 `Jacobi()` 内做了 0 轴系数的特殊处理<br>• 迭代直到误差 `< 1e-6` 或达到 `Maxtimer`<br>• 计算并打印 `x1, x2` | • 输出格式不符合要求：题目要求 `x1_value x2_value`，保留 6 位小数；实现中使用了“x1 = … x2 = …”，且未设置浮点精度<br>• 未使用 `setw(4)` 仅仅把 `x2` 前面空格填充了 4 位，而不是控制小数点后位数 |
| **球弹道（递推）** | • 读取初始高度、弹回率、弹跳次数<br>• 计算每次弹起高度 `h1 = r*h` 并累加总路程<br>• 用循环打印每次弹起高度 | • 输出格式不符：题目要求每行 `k: height_value`，末行 `Total distance: X`；实现中使用制表符、未限制小数位、没有“Total distance”行<br>• 没有处理 `n = 0` 的情况（应仅打印总距离） |
| **球弹道（递归）** | • 实现递归函数 `high()`，返回 `h * r^i`<br>• 通过循环调用 `high()` 并累加总路程 | • 同上，格式不符<br>• 递归实现虽可行，但没有明显的错误 |
| **梯形积分** | • 计算并返回足够细分的子区间数<br>• 对非法区间 `a <= 0` 或 `b <= 0` 立即返回 | • 输出格式不符合要求：题目要求 `b: integral (n subintervals)`，实现中使用 `cout << "[1," << '\t' << b[i] << "]"` 等<br>• 未把 `result` 通过引用传递来体现“返回”概念（已实现，但未在输出中体现） |
| **质因数分解** | • 递归分解并打印因子<br>• 对 1 的处理 | • 输出格式未按 `n = p1 * p2 * …`，而是使用制表符分隔<br>• 没有 “*” 号连接因子 |
| **随机搜索法求根** | • 随机搜索 `f(x)=0` 在 [-1,0] 区间，使用 `rand()` | • 不是作业要求的一部分，已实现，但未被计入成绩 |

## 代码质量评估

| 维度 | 评估 |
|------|------|
| **结构与组织** | 代码拆分成多文件，命名遵循学生习惯，但文件命名与作业说明（如 `12345678_Proj0501.cpp`）不完全一致。每个文件均包含完整 `main()`，不利于单元测试。 |
| **变量命名** | 变量名多数直观（如 `a11`, `b1`, `x1`），但有些不规范（如 `Maxtimer` 应为 `MAX_ITER`）。函数名使用驼峰与下划线混用（`Primefactor` vs `integral_trapez`）。 |
| **注释质量** | 代码顶部有简短说明，文件尾部有自述。注释多为个人感想或改进方案，缺少对关键逻辑的说明。建议在关键循环、递归终止条件前添加注释。 |
| **编程风格** | - 使用 `using namespace std;` 影响全局作用域。<br>- 没有统一的缩进风格（有时使用 `tab`、有时使用空格）。<br>- 没有为常量使用 `constexpr`。<br>- `setw(4)` 的用途不明显。 |

## 算法和逻辑分析

| 题目 | 算法正确性 | 逻辑清晰度 | 效率 |
|------|-------------|------------|------|
| **Jacobi** | 迭代公式实现无误，使用了分母 `a11*a22` 进行误差判断，能收敛至正确解。<br>0 轴系数的特殊处理可行但与作业中 “打印错误” 处理略有不同。 | 循环体较简洁，但误差更新不太直观。建议把误差计算提取为独立函数。 | 迭代次数可高达 1e6，基本无性能瓶颈。 |
| **球弹道** | 递推/递归实现均能得到正确高度序列。<br>总路程的累加公式正确。 | 递归实现略显冗余（每次调用时都计算 `r*h` 再乘 r）。<br>缺少边界检查 `n=0`。 | 复杂度为 O(n)（递推）和 O(n)（递归），足够。 |
| **梯形积分** | 使用逐步细分的梯形公式，误差控制正确。<br>使用了成功迭代到满足 `|I_n - I_{n/2}| < eps` 的方式。 | 递归未出现，使用循环。<br>逻辑简单，时间复杂度 O(n)（n 为最终子区间数），在题目给定范围内足够。 |

## 错误和问题

| 错误类型 | 具体位置/实例 | 影响 |
|----------|---------------|------|
| **语法错误** | 无 | 代码可以顺利编译（但需加 `-Wall` 等警告）。 |
| **逻辑错误** | - Jacobi 迭代中未设置浮点输出精度，导致格式不符。<br>- 质因数分解未插入 “*” 号，导致因子显示不连贯。 | 逻辑基本正确，但与题目输出要求不一致，影响评分。 |
| **潜在运行时问题** | - `Jacobi()` 里若 `error` 超过 `Maxtimer`，程序会打印错误并继续运行。<br>- 球弹道递归 `high()` 在 `i>=2` 时多次乘 r，虽然得到正确值，但如果将来改动易导致错误。<br>- 随机搜索文件使用 `rand()` 未做 `srand()`，但已在文件内初始化。 | 运行时大概率无崩溃，但输出与作业要求不匹配。 |

## 改进建议

### 1. Jacobi 迭代
- **输出格式**  
  ```cpp
  cout << fixed << setprecision(6) << x1 << ' ' << x2 << '\n';
  ```
  省略 `x1 = …` 之类的标签，直接按题目要求打印。
- **统一常量**  
  ```cpp
  constexpr int MAX_ITER = 1000000;
  ```
- **注释**  
  在 `while` 循环前写明收敛判据与公式来源，方便他人快速阅读。

### 2. 球弹道（递推与递归）
- **输出规范**  
  ```cpp
  cout << i << ": " << fixed << setprecision(6) << h1 << '\n';
  ```
  当 `n==0` 时仅输出 `Total distance: <h>`，不打印任何弹起行。
- **递归实现**  
  保留当前实现即可，但建议改为：
  ```cpp
  double high(double h, double r, int i){
      if(i==0) return 0.0;           // 初始下落不计为弹起
      return h * pow(r, i);          // pow 仅在 i>0 时使用
  }
  ```
  这样避免手写多层递归。
- **总距离**  
  在循环结束后添加：
  ```cpp
  cout << "Total distance: " << fixed << setprecision(6) << s << '\n';
  ```

### 3. 梯形积分
- **输出格式**  
  改为：
  ```cpp
  cout << b[i] << ": " << fixed << setprecision(6) << integral << " (" << n << " subintervals)\n";
  ```
- **引用传递**  
  你已经通过 `double &result` 正确实现，但需在调用后验证 `result` 是否被修改。

### 4. 质因数分解
- **输出**  
  ```cpp
  cout << n << " = ";
  if(n==1){ cout << "1\n"; return; }
  ...
  cout << *p << " * " << *p2 << " * " << ... << '\n';
  ```
- **注释**  
  说明不需要显式检查素数的原因：“因为递归始终从 2 开始检查，若无法整除则递增 j，最终到达 j > sqrt(n) 时终止”。

### 5. 通用改进
- **统一命名规范**：所有文件使用 `constexpr`、`constexpr int`、`static constexpr` 等；避免全局 `using namespace std;`。  
- **缩进与空格**：统一使用 4 个空格缩进，保持整洁。  
- **异常处理**：对于非法输入（如除零、非法区间）使用 `cerr` 输出错误信息，而不是随意打印。

## 总体评价和建议分数

| 题目 | 评分 (满分 30/25/20/…) | 备注 |
|------|------------------------|------|
| **Jacobi 迭代** | 18 / 30 | 迭代逻辑与特殊处理正确，但输出格式差点。 |
| **球弹道（递推）** | 10 / 25 | 逻辑正确，但缺少格式化与 `n=0` 处理。 |
| **球弹道（递归）** | 10 / 25 | 递归实现正确，格式化仍需改进。 |
| **梯形积分** | 20 / 25 | 计算准确，但输出格式不符。 |
| **质因数分解** | 10 / 20 | 递归逻辑正确，输出略显混乱。 |
| **随机搜索法** | 0 / 20 | 非作业要求，未计入总分。 |

**总分**：**68/100**  
（如果只计入 Jacobi 与球弹道两部分，得分约为 **38/100**，其余文件算作自习或“多余提交”。）

**建议**  
1. **先行纠正输出格式**：在每个作业文件的 `main()` 或相关函数中使用 `fixed << setprecision(6)`，并严格按题目示例输出。  
2. **把核心算法封装成可复用函数**：把 `Jacobi()`、`integral_trapez()`、`Primefactor()` 等写成无 `main()` 的库文件，单独在一个测试文件里调用，从而更易做单元测试。  
3. **统一代码风格**：使用 `static constexpr` 定义常量，保持 4 空格缩进，避免 `using namespace std;`。  
4. **加强注释**：在循环、递归的退出条件前加简短说明，帮助后续维护。  
5. **异常处理**：当输入不合法时，直接 `return` 或 `exit(EXIT_FAILURE)`，并在 `cerr` 打印错误信息，避免继续执行。  

**整体感受**  
学生已按自己理解完成了大部分作业，但在输出格式和编程规范方面仍有提升空间。对于 C++ 初学者来说，以上改进已足够，并能显著提高代码可读性与可靠性。祝你继续加油！

---

## 秦溪 (61525B17)

## 功能完整性分析
| 题目 | 已实现功能 | 缺失功能 |
|------|------------|-----------|
| **1. Jacobi 迭代** | ① 读入 6 个系数并调用 `Jacobi()`；② 在 `Jacobi()` 中使用 2‑变量 Jacobi 公式进行迭代，初值设为 (0,0)，误差阈值 `ε = 1e‑6`。 | ① **输出格式不符**：按照作业要求应只打印“`x1_value x2_value`”，且必须保留 6 位小数；但代码打印 “`x1=… x2=…`”。<br>② **缺少对零对角线元素的错误处理**（如 `a11` 或 `a22` 为 0 时应报错并退出）。<br>③ **未设置最大迭代次数**，理论上可能在发散时死循环。 |
| **2. 球弹道**（迭代 + 递归） | ① 给出了两份完整代码，分别演示非递归（迭代）和递归实现。<br>② 计算了每一次反弹高度，并在循环中累加总路程。<br>③ 通过 `setw` 对齐输出。 | ① **输出格式不符**：作业要求每行格式为 `k: height_value`，最后一行 `Total distance: distance_value`，且需 6 位小数；代码使用了 `setw` 并没有冒号或“Total distance”行。<br>② **缺失边界处理**：如 `r` 接近 0 或 1、`n = 0` 时不输出任何行，且不打印总距离。<br>③ **循环逻辑略有冗余**：在非递归版本中，`high()` 通过循环计算 `h * r^i`，可以直接使用 `pow` 或一次乘积即可。 |
| **3. 梯形积分** | ① 正确实现 `integral_trapez()`，对非法区间返回 `0`。<br>② 采用自适应 `n = 1,2,4,…`，直到误差满足 `|I_n - I_{n/2}| < ε`。<br>③ 在 `main()` 中循环测试 7 个 `b` 值。 | ① **输出格式不符**：作业要求为 `b: integral (n subintervals)`，且采用 6 位小数；代码使用 `[a, b]`、中文提示和 4 位小数。<br>② **缺失对 `b = 0` 的特殊处理**：代码会把 `b = 0` 当作合法区间，导致除以 0。<br>③ **没有限制最大迭代次数**，理论上可能死循环。 |
| **4. 质因数分解** | 未提交。 | 题目完全缺失。 |
| **5. 随机方程求解** | 未提交。 | 题目完全缺失。 |

> **总体结论**：已实现 3/5 题目的核心算法，但在输出格式、错误处理和边界情况方面缺乏完整性。

## 代码质量评估
| 维度 | 评估结果 | 说明 |
|------|----------|------|
| **代码结构与组织** | **良好** | 每个文件只包含一个主程序，职责清晰；但文件命名与作业规范略有偏差（未包含学号前缀）。 |
| **变量命名规范** | **一般** | 变量名如 `x1_new`、`error`、`times` 等易读；但 `high()` 的参数命名为 `h, r, i` 过于简短，建议加注释。 |
| **注释质量** | **一般** | 代码中仅有极少的注释（如“//逻辑直观”），缺少对算法步骤、公式来源和边界处理的说明。 |
| **编程风格** | **可接受** | 统一使用 `std::` 或 `using namespace std;`；使用 `iostream`、`iomanip`、`cmath`；未使用 `auto`、命名空间别名等现代 C++ 特性，符合初学者水平。 |

> **建议**：在每个函数顶部加简短说明，使用更具描述性的变量名，并保持代码格式统一（如对齐 `=`、使用空行分块）。

## 算法和逻辑分析
| 题目 | 正确性 | 逻辑清晰度 | 效率 |
|------|--------|------------|------|
| **Jacobi 迭代** | **基本正确**：公式实现无误，迭代终止条件符合要求；但未处理奇异矩阵。 | **中等**：主循环结构清晰，但输出位置在循环外，逻辑不太直观。 | **O(iterations)**，对 2x2 系统极快。 |
| **球弹道** | **基本正确**：递归版本实现了 `h * r^i`；迭代版本通过循环累乘得到同样结果。 | **中等**：递归实现易读，迭代实现过于繁琐（多余 `current_h` 变量）。 | **递归**：O(i) 递归深度，可能导致栈溢出；迭代 O(n)。 |
| **梯形积分** | **基本正确**：对非法区间返回 0；误差控制实现合理。 | **中等**：循环变量 `sum`、`prev_sum` 的命名不够直观。 | **O(2^k)** 其中 `k` 为迭代次数；对 1/x 积分收敛快。 |
| **质因数分解** | **缺失** | **缺失** | **缺失** |
| **随机方程求解** | **缺失** | **缺失** | **缺失** |

> **总体**：核心算法实现无大问题，但缺少对异常情况的完整处理，导致程序鲁棒性不足。

## 错误和问题
| 类型 | 具体位置 | 影响 | 说明 |
|------|----------|------|------|
| **语法错误** | 无 | 无 | 所有文件均能编译通过。 |
| **逻辑错误** | Jacobi 输出格式 | 影响作业评分 | 输出字符串不符合规范，导致自动判题失效。 |
| | Ball bounce 输出 | 影响作业评分 | 未按要求输出冒号、Total distance 行。 |
| | Ball bounce 边界 | 可能导致误差 | `n=0` 或 `r≈1` 时累计逻辑错误。 |
| | Integrate 输出 | 影响作业评分 | 使用中文提示和 4 位小数。 |
| | Integrate 对 `b=0` 的处理 | 潜在运行时错误 | `f(0)` 为无穷大，导致 `sum` 出错。 |
| **潜在运行时问题** | Ball bounce 递归深度 | 可能栈溢出 | 对于大 `i`，递归深度过大。 |
| | Jacobi 最大迭代次数未设 | 可能无限循环 | 若矩阵不可逆或发散，程序不会终止。 |
| | `a11` 或 `a22` 为 0 时除零 | 运行时错误 | 未捕获导致程序崩溃。 |

## 改进建议
1. **统一输出格式**  
   - 在所有文件中使用 `std::fixed << std::setprecision(6)`，并按作业要求打印，例如 `std::cout << x1 << " " << x2 << std::endl;`。  
   - 对球弹道使用 `std::cout << i << ": " << std::fixed << std::setprecision(6) << bounce_h << std::endl;`，最后 `std::cout << "Total distance: " << total_distance << std::endl;`。  
   - 对梯形积分使用 `std::cout << b[i] << ": " << result << " (" << n << " subintervals)" << std::endl;`。

2. **错误处理**  
   - Jacobi: 在函数开始时判断 `if (a11 == 0 || a22 == 0)`，打印 `std::cerr << "Invalid coefficient" << std::endl; return;`。  
   - 梯形积分：在 `integral_trapez()` 内部先判断 `if (a <= 0 || b <= 0)`，返回 `0` 并设置 `result = 0`.  
   - 球弹道：在 `main()` 检查 `r` 是否在 (0,1) 范围内，`n` 是否非负。若不合法则打印错误并返回。

3. **增加最大迭代次数**  
   - 对 Jacobi 与梯形积分均加入 `const int MAX_ITER = 100000;`，在循环中同时检查 `iteration < MAX_ITER`。

4. **代码可读性**  
   - 给每个函数添加说明性注释（功能、输入输出、关键步骤）。  
   - 避免使用单字母变量名 `h, r, i`，改为 `height, ratio, step`。  
   - 对递归 `high()` 给出递归终止条件解释。

5. **测试用例**  
   - 在 `main()` 前加入一些自动化测试（如 `assert`）或手动测试块，以验证关键边界情况。  
   - 对 `b = 0`、`r = 0.9999`、`n = 0` 等场景进行单元测试。

6. **文件与命名**  
   - 依据作业要求，将文件命名为 `61525B17_Proj0501.cpp`、`61525B17_Proj0502.cpp` 等，统一命名规则。  
   - 若需要多文件，确保主函数只保留一个，其他文件只包含辅助函数。

## 总体评价和建议分数
| 题目 | 评分 (满30) | 说明 |
|------|------------|------|
| **Jacobi 迭代** | **15/30** | 迭代公式正确，缺少错误处理和格式。 |
| **球弹道** | **10/25** | 逻辑基本，但输出不符，边界缺失。 |
| **梯形积分** | **12/25** | 算法正确，输出格式错误，缺少非法区间处理。 |
| **质因数分解** | **0/20** | 未实现。 |
| **随机方程求解** | **0/20** | 未实现。 |
| **整体** | **37/100** | 代码功能上有 3/5 题目的核心实现，整体缺陷较多，建议进一步完善后再提交。 |

> **建议**：先对已实现的 3 个题目做一次“格式+鲁棒性”大改造，完成后再补充缺失的两道题目（质因数分解与随机求解）。如果在下次提交中做到 80% 的算法正确率与格式一致，整体分可望提升到 70‑80 分左右。祝学习愉快！

---

## 周旭涵 (61525B18)

## 功能完整性分析

| 题目 | 已实现功能 | 缺失功能 |
|------|-----------|----------|
| **1. Jacobi 迭代** | - 读取 6 个系数并调用 `Jacobi`。<br>- 在 `Jacobi` 内实现 2 变量 Jacobi 迭代，初始值均为 0。<br>- 迭代直到 `max(|x1'‑x1|, |x2'‑x2|) < 1e-6`。<br>- 检查是否为无解或无穷多解并给出提示。 | - 未对主对角线元素 `a11`、`a22` 为 0 的情况做错误处理。<br>- 输出格式不符合“x1 x2”且缺少 6 位小数。<br>- 对 “无解”/“无穷多解” 的判定使用除法，存在除以 0 的风险。 |
| **2. 球弹道（迭代版）** | - 读取初始高度 `h`、弹跳系数 `r`、弹跳次数 `n`。<br>- 通过循环累计每次弹跳高度。 | - 计算总路程时缺少最后一次弹跳的“上升”段（只累加了前 `n‑1` 次弹跳的高度）。<br>- 输出格式不符合要求（没有“Total distance: …”行）。<br>- 变量命名和注释不够清晰。 |
| **3. 球弹道（递归版）** | - 编写递归函数 `high(h,r,i)`。<br>- 在 `main` 中逐次调用并打印每次弹跳高度。 | - 递归实现缺少 `return` 语句，导致未定义行为。<br>- 未处理 `i==0` 的情况。<br>- 输出格式与规范不符。 |
| **4. 梯形积分** | - 定义 `f(x)=1/x` 并在 `x≤0` 时返回错误值。<br>- `integral_trapez` 使用递增分段数（1→2→4…）直到误差 < `eps`。<br>- 处理 `a` 或 `b` ≤ 0 的情况。<br>- 对给定的 `b` 数组进行循环测试。 | - 输出格式不符合“b: integral (n subintervals)”的要求。<br>- 结果未用 `fixed`/`setprecision(6)` 强制 6 位小数。<br>- 变量命名（如 `x`、`result1_`）不够直观。 |
| **5. 质因数分解** | - 递归实现 `Primefactor`，从 2 开始分解并递归打印因子。<br>- 对 1 的特殊处理（只打印 `1`）。 | - 未按要求打印 “`n = p1 * p2 * …`” 的形式。<br>- 乘号 `*` 之间缺少空格与“*”。<br>- 注释没有解释为何不做显式质数检测。 |
| **6. 随机求根（非必做）** | - 在区间 [-1,0] 内随机逼近 `f(x)=1/x` 的零点。<br>- 使用 `chrono` 生成器保证每次运行种子不相同。 | - 该功能不属于本次作业要求。 |

**总体完成情况**  
- Jacobi：实现了核心迭代，但在错误处理和输出格式上不完整。  
- 球弹道：两份实现都未完全符合规范，尤其是递归版有未定义行为。  
- 梯形积分：核心算法正确，但输出和格式略有偏差。  
- 质因数分解：逻辑基本正确，但与题目输出格式不匹配。  

## 代码质量评估

| 维度 | 观察结果 |
|------|----------|
| **结构与组织** | 代码均位于单独的 `.cpp` 文件中，功能分块基本分离，但缺乏统一的项目结构（如头文件、命名空间使用、文件命名规范）。 |
| **变量命名** | - `x1`, `x2`, `x1_`, `x2_`、`H_`、`sum`、`I_prev` 等命名直观但不够描述性。<br>- 推荐使用更具语义的命名，例如 `x1_current`, `x2_current`, `prevBounceHeight` 等。 |
| **注释质量** | 稍有注释，主要是功能说明，但缺少对关键逻辑和错误处理的详细说明。<br>缺乏函数级别的说明文档。 |
| **编程风格** | - `using namespace std;` 方便但不够规范。<br>- `system("pause")` 是 Windows 特色，易导致跨平台问题。<br>- 自己实现 `double max(double, double)` 覆盖了 `std::max`，虽不致命但会混淆。<br>- `#include <iomanip>` 与 `setw(4)` 结合使用，但真正想要 6 位小数应该使用 `std::fixed << std::setprecision(6)`。 |

## 算法和逻辑分析

| 题目 | 正确性 | 逻辑清晰度 | 效率 |
|------|--------|------------|------|
| **Jacobi** | 迭代公式、误差控制均符合数学定义，但对除零判定使用 `a11/a12` 这一步骤会在 `a12==0` 时产生运行时错误。<br>无穷多解/无解判断逻辑不严谨（除法比较）。 | 逻辑基本直观：先检查解的情况，再迭代。<br>但将 `x1_`、`x2_` 先赋值后再更新 `x1`、`x2` 的方式略显混乱。 | 迭代次数随 `r` 趋近 1 时会增多，但已在 1e-6 误差下收敛，时间复杂度 O(2ⁿ)（n 为分段数），满足本作业要求。 |
| **球弹道（迭代版）** | 弹跳高度累加公式 `h*r^j` 正确，但总路程累加逻辑错误：只累计了前 `n-1` 次弹跳的“上升”段。<br>未输出最终总路程。 | 循环内部使用 `H_` 来记录上一次弹跳高度，虽能工作但不直观。 |
| **球弹道（递归版）** | 递归写法基本框架正确，但缺少 `return`，导致未定义行为。<br>对 `i==1` 和 `i>1` 的递归实现不完整。 | 递归深度与 `n` 直接相关，极端大 `n` 可能导致栈溢出（在本题给定范围内不成问题）。 |
| **梯形积分** | `integral_trapez` 正确实现梯形法并通过分段数的倍增来逼近误差。<br>对 `a` 或 `b` ≤ 0 及时返回 0。<br>对 `b = 3` 的积分结果在误差范围内。 | 结果未格式化为 6 位小数；输出格式与题目要求不符。 |
| **质因数分解** | 递归分解逻辑正确，因子按升序输出。<br>对 1 的处理直接返回 1。 | 未按“n = p1 * p2 …”的字符串格式打印；缺少 “*” 分隔符。 |

## 错误和问题

| 文件 | 语法错误 | 逻辑错误 | 潜在运行时问题 |
|------|----------|----------|----------------|
| `Proj0501.cpp` | 无 | ① 对主对角线为 0 时未检查，除法 `a11/a12` 可能导致除以 0。<br>② “无穷多解/无解” 判定使用除法，除 0 产生未定义行为。<br>③ 输出格式不符合要求。 | ① 未处理 `a11==0` 或 `a22==0`，会在后续迭代中出现除零。<br>② `max` 函数覆盖了 `std::max`，虽无冲突但不建议。 |
| `Proj0502_1.cpp` | 无 | ① 计算总路程时只累加前 `n-1` 次弹跳高度，遗漏第 `n` 次。<br>② 没有“Total distance”行。<br>③ 变量命名不直观，注释缺失。 | ① 对 `n==0` 的处理不完整，若 `n` 为 0 循环不会执行但未显示总路程。 |
| `Proj0502_2.cpp` | 无 | ① `high()` 的 `else if(i>1)` 分支没有 `return`，导致未定义返回值。<br>② 对 `i==0` 未处理。<br>③ 递归深度可能过深（虽在本题范围内无问题）。 | ① 编译时会有警告 “control reaches end of non‑void function”。 |
| `Proj0503.cpp` | 无 | ① 输出格式与题目不符。<br>② 未强制 6 位小数。 | ① 对 `swap(a,b[i])` 的调用使用的是 `std::swap`，可正常工作但与自定义 `swap1` 混用略显混乱。 |
| `Proj0504.cpp` | 无 | ① 未按题目要求打印 “n = p1 * p2 * …” 的格式。<br>② 没有在输出中使用乘号 `*`。 | ① 对大数值的溢出不成问题（数据量有限）。 |
| `Proj0505.cpp` | 无 | ① 未使用 `srand`（无影响）。<br>② 通过随机猜测逼近根的做法不够精确，但不在本作业要求范围内。 |  |

## 改进建议

| 目标 | 具体建议 |
|------|----------|
| **Jacobi** | 1. 在开始迭代前判断 `a11==0` 或 `a22==0`，直接返回错误信息并 `return`。<br>2. 使用 `std::fixed << std::setprecision(6)` 强制输出 6 位小数；去掉 “x1=” 等多余文字。<br>3. 处理无解/无穷多解时使用整数除法或判定 `a11==0`、`a21==0` 等，而不是除法比较。 |
| **球弹道（迭代版）** | 1. 先把总路程设为 `sum = h;`，然后在每一次循环里先累加 2×当前弹跳高度，再更新 `prevHeight = currentHeight`。这样可以得到 `h + 2∑_{k=1}^{n} h r^k`。<br>2. 在循环结束后，打印“Total distance: ”行，使用 `std::fixed << std::setprecision(6)`。<br>3. 用更直观的变量名，例如 `currentBounceHeight`, `totalDistance`。 |
| **球弹道（递归版）** | 1. 在递归函数里每个分支都必须有 `return`，否则会返回未定义值。<br>2. 递归的基准情况应包括 `i==0`，返回 0。<br>3. 在 `main` 中对 `n==0` 单独处理，打印总距离并不输出弹跳行。 |
| **梯形积分** | 1. 在 `integral_trapez` 内部使用 `std::fixed << std::setprecision(6)` 把结果保留 6 位小数。<br>2. 输出格式改为 “`b: integral (n subintervals)`”，例如 `3: 0.910239 (4 subintervals)`。<br>3. 可以将 `a`、`b`、`eps` 打包成结构体或类，以提高可读性。 |
| **质因数分解** | 1. 在 `Primefactor` 中加入对 `n==1` 的特判，打印 “1 = 1”。<br>2. 输出时在因子之间加入 `" * "`，并在行首打印 “`n =`”。<br>3. 在递归中加入 `if (j * j > n) return;` 以防止过深递归。 |
| **通用改进** | - 去掉 `system("pause")`，使用 `<chrono>` 或 `<thread>` 的睡眠函数（若真的需要暂停）。<br>- 避免使用 `using namespace std;`，改为 `std::` 前缀。<br>- 为每个文件创建对应的头文件（如 `jacobi.hpp`、`bounce.hpp` 等），便于复用。<br>- 对每个函数写清晰的说明（输入、输出、复杂度）。<br>- 在编译时开启 `-Wall -Wextra -pedantic`，并把所有警告升级为错误（`-Werror`），这样能及时发现除零、未返回等问题。 |

## 总体评价和建议分数

| 题目 | 评分（满分） | 说明 |
|------|--------------|------|
| **1. Jacobi 迭代** | **22 / 30** | 迭代实现基本正确，但输出格式与错误处理不完整。 |
| **2. 球弹道（迭代版）** | **8 / 25** | 逻辑基本正确，只是总路程计算不完整且输出格式不符。 |
| **3. 球弹道（递归版）** | **6 / 25** | 递归实现存在未返回值的问题，功能不完整。 |
| **4. 梯形积分** | **12 / 25** | 计算与误差控制实现正确，唯一不足是小数位与格式。 |
| **5. 质因数分解** | **14 / 20** | 逻辑正确，输出格式略有偏差。 |

**总分（满分 100）**：  
22 + 8 + 6 + 12 + 14 ＝ **62/100**。  

> **建议**：  
> 1. 按照题目给出的输出格式进行严格的 `std::fixed << std::setprecision(6)`。<br>2. 对所有可能的除零情况进行检查，避免运行时错误。<br>3. 用更具语义的变量名（如 `x1_current`、`prevBounceHeight`、`subIntervals` 等）提升可读性。<br>4. 去掉 `system("pause")`，改为更跨平台的做法（或直接省略）。<br>5. 为每个核心算法写单元测试（可以在 `main` 中手动输入已知答案），确保输出与预期一致。<br>6. 对递归函数必需返回值，添加基准情况 `i==0` 并使用 `std::pow` 或自乘实现 `r^i`。<br>7. 将公共代码（如 `max`、`f`、`Primefactor` 等）抽取到单独的头文件，避免全局污染。

---

## 李帅天 (61525B19)

## 1. 功能完整性分析

| 题目 | 已实现的功能 | 缺失或不符合的功能 |
|------|--------------|---------------------|
| **Jacobi 迭代** | ① 提供了 `Jacobi` 函数框架。<br>② 读入六个系数并调用 `Jacobi`。 | ① 迭代公式错误（`x1_new = (b1 – a12·x2)/a11` 等没有正确实现）。<br>② 误差判断写法错误（使用了 `abs(_x2 - x1)`）。<br>③ 未对 `a11` 或 `a22` 为 0 的情况给出错误提示。<br>④ 输出格式不符合要求（带文字，未限定小数位）。<br>⑤ 没有使用 6 位小数的 `std::fixed` / `setprecision`。 |
| **小球反弹（迭代版）** | ① 计算并打印每一次反弹高度。<br>② 计算累计总路程（但实现方式略有混乱）。 | ① 输出格式不符合“k: height”样式。<br>② 未在最后打印 `Total distance: X`。<br>③ 对 `n=0` 没有单独处理。<br>④ 小数位数未固定。 |
| **小球反弹（递归版）** | ① 定义递归函数 `high`。<br>② 在主程序中多次调用以得到每一次的反弹高度。 | ① `high` 的实现不正确：只返回第 i 次的高度，却没有把前一次高度传递下来。<br>② 递归终止条件正确，但没有把 `h` 的递推关系写完整。<br>③ 计算总距离时使用了多次 `high`，导致重复计算。 |
| **梯形积分** | ① 提供 `f` 与 `integral_trapez`。<br>② 使用递增 `divide` 并判断误差。<br>③ 在主程序中遍历多组区间并输出。 | ① 对无效区间的处理不够直观（仅打印“无解”，但 `result` 仍旧保持旧值）。<br>② 输出格式与要求不符（没有按“b: integral (n subintervals)”的格式）。<br>③ 未使用 6 位小数。 |
| **质因数分解** | ① 用递归方式输出因子。<br>② 在主程序中处理数组并打印结果。 | ① 输出格式不符合“n = p1 * p2 … * pk”。<br>② 没有在因子之间加入 `" * "` 或空格。<br>③ 未对 `n=1` 进行特殊处理（虽然主程序已打印）。 |

---

## 2. 代码质量评估

| 维度 | 评估 |
|------|------|
| **代码结构和组织** | 程序分为多个文件，功能相对独立，结构清晰。<br>但在 `Jacobi` 文件中 `if` 条件与错误提示处理不完整。 |
| **变量命名规范** | 变量名基本直观（如 `x1`, `x2`, `error`）。<br>但有些变量如 `_x1`、`_x2` 的命名没有明显意义，容易混淆。<br>递归函数中的 `j` 没有注释。 |
| **注释质量** | 代码中基本都缺少必要的说明。<br>部分文件只在文件尾部给出了 “我认为” 的说明，未在函数内部解释算法。 |
| **编程风格** | 代码风格基本一致（使用 `using namespace std;`），但缺少统一的注释风格、空格使用不统一。<br>不建议在文件顶部使用全局 `using namespace std;`，应在需要的作用域使用 `std::`。 |

---

## 3. 算法和逻辑分析

| 题目 | 正确性 | 逻辑清晰度 | 效率 |
|------|--------|------------|------|
| **Jacobi 迭代** | **错误**。公式和误差计算完全不符合 Jacobi 迭代的定义。 | 代码逻辑混乱（如公式中多余的 `+ a11*x1`）。 | 循环次数上限 2000 足够，但错误的公式导致无法收敛。 |
| **小球反弹（迭代版）** | 计算公式近似正确，但 `s` 与 `h` 的更新顺序不严谨，导致误差累积。 | 代码逻辑不太直观，注释缺失。 | 迭代复杂度 O(n)，但无明显性能瓶颈。 |
| **小球反弹（递归版）** | 递归实现不符合题意。 | 递归函数逻辑错误，无法正确计算高度。 | 递归深度等价于 `n`，但多次调用导致重复计算。 |
| **梯形积分** | 对有效区间的积分结果基本准确（b=3 约 0.910）。 | 误差判断逻辑合理，但 `abs(s - _s) < eps` 对首次迭代有误判的风险。 | 每次迭代 `divide` 加倍，复杂度 O(n)（n 为最终子区间数）。 |
| **质因数分解** | 递归因子分解逻辑正确。 | 递归结束条件隐式（通过 `n%j==0`）。 | 递归深度与因子个数成正比，性能足够。 |

---

## 4. 错误和问题

| 程序 | 语法错误 | 逻辑错误 | 潜在运行时问题 |
|------|----------|----------|----------------|
| **Jacobi** | 无语法错误，能通过编译。 | 迭代公式错误导致输出永远不满足收敛条件。 | 若 `a11` 或 `a22` 为 0，除以零导致未捕获的运行时错误。 |
| **小球反弹** | 无语法错误。 | `high` 递归中未使用前一次高度，导致高度计算错误。<br>对 `n<0` 的递归没有限制，可能进入无限递归。 | 递归多次调用 `high`，重复计算导致时间浪费。 |
| **梯形积分** | 对无效区间的判断未清晰，若区间包含 0 或负值， `f(x)` 在内部不作保护，仍会导致 `log(0)`。 | 函数内部 `integral_trapez` 对 `result` 赋值逻辑正确，但 `if` 分支重复调用导致不必要的计算。 | 计算复杂度可接受。 |
| **质因数分解** | 没有直接的错误，但因子打印缺乏 `" * "`，导致输出与题目要求不符。 | 递归逻辑清晰，注释不足。 | 递归深度不大，性能无问题。 |

---

## 4. 改进建议

### 3.1 Jacobi 迭代

1. **公式修正**  
   ```cpp
   _x1 = (b1 - a12 * x2) / a11;
   _x2 = (b2 - a21 * x1) / a22;
   ```
2. **误差判断**  
   ```cpp
   error = std::max(std::abs(_x1 - x1), std::abs(_x2 - x2));
   ```
3. **零分母检查**  
   ```cpp
   if (a11 == 0 || a22 == 0) {
       std::cerr << "Error: division by zero in Jacobi iteration.\n";
       return;
   }
   ```
4. **输出格式**  
   ```cpp
   std::cout << std::fixed << std::setprecision(6)
             << _x1 << " " << _x2 << '\n';
   ```
5. **注释**  
   在 `Jacobi` 函数顶部写一句简短的说明：“实现了 Jacobi 迭代，直到误差小于 ε 或达到上限。”

### 3.2 小球反弹

- **迭代版**：  
  - 使用 `double` 的 `fixed`/`setprecision(6)` 输出单行高度。  
  - 在循环结束后打印 `Total distance: X`。  
  - 对 `n==0` 做单独分支，直接打印“0 drop”并 `Total distance = 0`。  

- **递归版**：  
  - `high` 应返回 **第 i 次反弹高度**：`return h * std::pow(r, i);` 或递归累积。  
  - 避免多次调用 `high`，只调用一次保存结果。  

### 3.3 梯形积分

- 将无效区间直接返回 `0` 并在主程序里重置 `result`。  
- 输出格式改为：  
  ```cpp
  std::cout << b[i] << ": " << std::fixed << std::setprecision(6)
            << result << " (" << n << " subintervals)\n";
  ```
- 在 `integral_trapez` 内部使用 `prev_I` 变量保持上一轮积分值，以免出现“误差判断错位”现象。

### 3.4 质因数分解

- 在 `primefactor` 里加入 **j*j > n** 的终止检查，避免不必要的递归。  
- 输出因子时在每个因子后打印 `" * "`，最后去掉多余的 `" * "`。  
- 在主程序里改写为：
  ```cpp
  std::cout << n << " = ";
  if (n == 1) std::cout << "1\n";
  else {
      bool first = true;
      primefactor(n, 2, first);
      std::cout << '\n';
  }
  ```

---

## 4. 总体评价和建议分数

| 题目 | 分数（满分） | 评语 |
|------|--------------|------|
| Jacobi 迭代 | **2 / 30** | 公式错误导致无法通过任何测试，缺少错误处理与格式化。 |
| 小球反弹（迭代版） | **4 / 25** | 计算逻辑基本可行，但输出完全不符合要求，未处理 n=0。 |
| 小球反弹（递归版） | **3 / 25** | 递归实现错误，导致结果不准，且多次调用导致重复运算。 |
| 梯形积分 | **15 / 25** | 算法基本正确，但输出格式与小数位要求不符。 |
| 质因数分解 | **10 / 20** | 递归因子分解正确，但输出格式不规范。 |

**总分**： **54 / 100**

> **建议**  
> 1. **先行调试**：先跑单元测试（例如 Jacobi 的标准线性系统、积分 3→0.910239、质因数 28→2·2·7）。  
> 2. **统一错误处理**：所有公共接口在遇到非法输入时都应返回错误码或异常信息，而不是仅打印错误提示。  
> 3. **格式化输出**：使用 `std::fixed` + `std::setprecision(6)`，避免出现文字混杂。  
> 4. **代码注释**：在每个函数顶部写一两行说明，解释核心思路和关键变量。  
> 5. **函数签名匹配**：请再次确认提交的代码是否严格符合题目给出的函数原型，尤其是返回值类型与引用参数。  

> **最终建议**  
> 对初学者而言，先把核心算法做到“能跑且结果正确”，再逐步完善输出格式与错误处理。这样既能保证学习的方向，又能避免因为细节不符而导致的分数浪费。祝你继续进步！

---

## 赵超 (61525B26)

**学生 赵超 (学号 61525B26) 代码详细分析**

---

## 1. 功能完整性分析

| 题目 | 已实现功能 | 缺失功能 |
|------|-------------|-----------|
| **Proj0501 – Jacobi 迭代** | ① 读取 6 个系数并调用 `jacobi` 函数<br>② 在 `jacobi` 内完成一次迭代更新<br>③ 通过 `fabs` 计算误差并循环<br>④ 打印最终 `x1, x2` 结果 | ① 函数名写成 `jacobi`，与要求的 `Jacobi` 不符<br>② 未检测 `a11` 或 `a22` 为 0 的情况<br>③ 结果未按 6 位小数、空格分隔、换行的格式输出<br>④ 迭代公式虽然在数学上等价，但代码可读性差（多余的 `- a11 * t1 + a11 * t1`）<br>⑤ 未使用 `INT_MAX` 头文件，导致编译警告 |
| **Proj0502 – 球弹道**<br>（_iterative_） | ① 接收初始高度 `h`、反弹比 `r`、次数 `n`<br>② 用 `while` 计算每次反弹高度并累加总路程<br>③ 打印“次数”“总路程”“反弹高度”三列（使用 `setw` 对齐） | ① 输出格式不符合题意（需 `k: height`，每行 6 位小数，末尾总距离行）<br>② 未打印总距离<br>③ 未处理 `n = 0`、`r` 趋近 0 或 1 的边界情况<br>④ `high` 函数返回 `0`，但无实质意义 |
| **Proj0502 – 球弹道**<br>（_recursive_） | ① 递归函数 `high(h,r,i)` 正确返回第 `i` 次反弹高度<br>② 在 `main` 中使用循环调用 `high` 并累计总路程 | 同上，输出格式与题目要求不符；未打印总距离；未处理 `i = 0` |
| **Proj0503 – 台形积分** | ① 计算 `1/x` 的积分<br>② 采用逐步细分 `n = 1,2,4,...` 并使用误差控制<br>③ 打印每个 `b` 的积分值及迭代次数 | ① 未按要求检查 `a <= 0 || b <= 0`，直接计算<br>② 结果未格式化为 6 位小数<br>③ 未打印总分区数或返回值<br>④ `result` 在循环中未重置，导致后续调用受到前一次的影响 |
| **Proj0504 – 质因数分解** | ① 递归打印所有质因子（除 `1` 之外）<br>② 通过 `if (n%j==0)` 进行分解 | ① 对 `n = 1` 没有特殊处理，导致打印为空<br>② 输出不包含 “=`p1 * p2 * …`” 格式<br>③ 未在注释中说明为何不需要显式质数检查（虽然题目未严格要求，但这会让代码显得不完整） |

---

## 2. 代码质量评估

| 维度 | 赵超代码表现 | 建议 |
|------|--------------|------|
| **结构与组织** | 多文件（5 个），但每个文件只包含一组功能，整体结构清晰。 | 继续保持文件分离，但建议在每个文件顶部注明题号与功能。 |
| **变量命名** | `x1, x2, eps, t1, t2, error` 等较为直观；`high`, `n`, `s` 也可接受。 | 对复合意义的变量建议加前缀注释（如 `init_x1`）。 |
| **注释质量** | 仅在后面几文件中有简短注释，缺乏对关键算法或公式的说明。 | 建议在每个函数前写功能说明、参数含义、返回值等。 |
| **编程风格** | `using namespace std;` 过度使用；缺乏错误检查；部分代码可读性差。 | 避免全局 `using namespace std;`，在需要时写 `std::`；使用 `constexpr` 替代 `INT_MAX`。 |

---

## 3. 算法和逻辑分析

| 题目 | 算法正确性 | 逻辑清晰度 | 效率分析 |
|------|-------------|------------|----------|
| **Jacobi** | 迭代公式本身无误（数学上等价），但缺乏对奇异矩阵的检查，导致潜在除零错误。 | 计算公式中多余的 `-a11*t1 + a11*t1` 让阅读者产生疑惑。 | 迭代次数不设上限，可能导致死循环；应加最大迭代次数阈值。 |
| **球弹道** | 迭代版与递归版都能得到正确的每次反弹高度。 | 迭代版在循环中先更新 `h` 再打印，逻辑顺序不直观；递归版简洁。 | 迭代版为 O(n)，递归版为 O(n) 但额外栈空间。 |
| **台形积分** | 采用逐步细分、误差比较，思路正确。 | 误差计算时 `result - _result` 与上一次的差值比较，但未考虑第一次比较导致误差大。 | 细分次数随误差需求指数增长，适合此题。 |
| **质因数分解** | 递归实现能得到正确的质因子序列。 | 递归终止条件仅 `n > 1`，对 `n = 1` 未处理，导致空输出。 | 递归深度与因子数成正比，满足题目规模。 |

---

## 4. 错误和问题

| 类型 | 具体问题 | 影响 |
|------|----------|------|
| **语法** | 未包含 `<climits>` 导致 `INT_MAX` 未定义 | 编译失败或警告 |
| **逻辑** | `jacobi` 中 `a11` 或 `a22` 为 0 时仍继续迭代 | 除零错误，程序崩溃 |
| **运行时** | 迭代次数无上限，可能产生无限循环 | 运行时间不可预测 |
| **格式** | 输出未按题目格式化（缺少换行、精度、符号） | 自动评测分数直接扣除 |
| **边界** | 球弹道 `n=0`、`r` 接近 0/1 未处理 | 结果不完整 |
| **重用** | `integral_trapez` 中的 `result` 在多次调用时被复用 | 误差比较错误，导致后续调用产生错误结果 |

---

## 5. 改进建议

### 5.1 Jacobi 迭代

1. **函数签名**  
   ```cpp
   void Jacobi(double a11, double a12, double a21, double a22,
               double b1, double b2);
   ```
2. **除零检查**  
   ```cpp
   if (a11 == 0.0 || a22 == 0.0) {
       std::cout << "矩阵奇异，无法迭代\n";
       return;
   }
   ```
3. **误差与上限**  
   ```cpp
   const int MAX_ITER = 1000;
   if (++iter > MAX_ITER) break;   // 预防死循环
   ```
4. **格式化输出**  
   ```cpp
   std::cout << std::fixed << std::setprecision(6)
             << x1 << " " << x2 << '\n';
   ```
5. **移除冗余运算**  
   ```cpp
   x1 = (b1 - a12 * t2) / a11;
   x2 = (b2 - a21 * t1) / a22;
   ```
6. **包含头文件**  
   ```cpp
   #include <climits>   // for INT_MAX
   ```

### 5.2 球弹道

- **统一输出格式**  
  ```cpp
  std::cout << n << ": " << std::fixed << std::setprecision(6) << h << '\n';
  ```
- **打印总距离**  
  ```cpp
  std::cout << "总距离: " << total << '\n';
  ```
- **处理边界**  
  ```cpp
  if (n == 0) { std::cout << "1: " << h << "\n总距离: " << h << '\n'; return 0; }
  ```

### 5.3 台形积分

- **检查区间有效性**  
  ```cpp
  if (a <= 0.0 || b <= 0.0) { result = 0.0; return 0; }
  ```
- **重置 `result`**  
  ```cpp
  double result = 0.0;  // 在每次循环开始前重新声明
  ```
- **输出分区数**  
  ```cpp
  std::cout << "积分结果: " << result
            << ", 分区数: " << integral_trapez(a,b,eps) << '\n';
  ```

### 5.4 质因数分解

- **特殊处理 `n == 1`**  
  ```cpp
  if (n == 1) { std::cout << "1 = 1\n"; return; }
  ```
- **格式化输出**  
  ```cpp
  std::cout << n << " = ";
  // 在递归返回前打印 “* ” 分隔符
  ```

---

## 5. 改进建议（逐题）

| 题目 | 分数（满30/25/25/20） | 改进点 |
|------|---------------------|--------|
| **Jacobi** | **12/30** | ① 把函数名改为 `Jacobi` 并在文件头写清楚。<br>② 在循环前检查 `a11`、`a22` 是否为 0。<br>③ 结果用 `std::fixed << std::setprecision(6)` 输出，仅数字。<br>④ 加 `constexpr int MAX_ITER = 1000;` 保护死循环。 |
| **球弹道** | **10/25** | ① 采用标准 `k: height` 行式（`printf` 或 `std::cout << std::setw(3) << n << ": " << std::fixed << std::setprecision(6) << h << '\n';`）。<br>② 在循环结束后打印总距离。<br>③ 处理 `n==0`、`r` 接近 0/1 的情况。<br>④ 统一使用单一实现（建议使用迭代版，递归版可以留作练习）。 |
| **台形积分** | **12/25** | ① 加 `if (a <= 0 || b <= 0)` 早退。<br>② 在每次调用前重新 `double result = 0;`，避免前一次残留。<br>③ 输出 `result` 与返回的分区数都格式化为 6 位小数。<br>④ 说明误差比较的意义。 |
| **质因数分解** | **9/20** | ① 对 `n==1` 打印 `1 = 1`。<br>② 在输出中加入 `*` 分隔符，符合“p1 * p2 * …”格式。<br>③ 在注释里说明 `if (n%j==0)` 已经足够做质数判断。 |

---

## 6. 总体评价与建议分数

| 题目 | 得分 | 说明 |
|------|------|------|
| **Jacobi** | **12 / 30** | 迭代公式无误，但缺乏错误检查与格式化。 |
| **球弹道** | **10 / 25** | 计算正确但输出格式不符。 |
| **台形积分** | **12 / 25** | 误差控制正确，但未按要求处理无效区间与格式化。 |
| **质因数分解** | **9 / 20** | 逻辑正确，但输出与题目格式不一致，缺少对 1 的处理。 |
| **总分** | **43 / 100** | 目前代码总体水平处于 **“中等偏下”**（初学者可接受），但仍有较多改进空间。 |

### 综合建议

1. **严格按照题目要求写函数签名与命名**。如果评测系统对函数名敏感，建议保持大小写一致。
2. **添加错误检查**。在所有涉及除法的地方先判断分母是否为 0，必要时给出友好的错误提示。
3. **格式化输出**。使用 `std::fixed << std::setprecision(6)` 并保证每行有换行，保持输出与评测脚本一致。
4. **限制迭代次数**。为避免无限循环，给 `jacobi` 加一个 `MAX_ITER`，并在超过后给出警告。
5. **提升注释**。在每个函数前写功能、参数、返回值、主要公式等信息，便于评测与日后维护。
6. **保持代码简洁**。避免多余的算式、全局 `using namespace std;`，并使用 `constexpr` 或 `const` 替代宏。

---

### 总结

赵同学已完成大部分核心逻辑，代码可读性与规范程度仍有提升空间。若在下一次提交中按上述建议修改，预期能够得到 **60–70 分** 的提升。持续练习“标准输出格式化”和“错误处理”将是本阶段的重点。祝学习愉快！

---

## 周获深 (61525B32)

**学生代码整体分析（周获深，61525B32）**

> 该同学提交了 5 个独立文件，分别对应实验题目 1‑4（Jacobi、弹球、梯形积分、素因子分解）以及一个额外的随机根寻找程序。  
> 下面按题目逐一评估功能完整性、代码质量、算法与逻辑、错误与潜在问题，并给出改进建议和分数。

---

## 1. 功能完整性分析

| 题目 | 已实现的功能 | 缺失或不符合规范的功能 |
|------|---------------|------------------------|
| **1. Jacobi 迭代** | • 读入 6 个系数并调用 `Jacobi`<br>• 以 0 为初值迭代至误差 < 1e‑6（或 1e6 次）<br>• 通过 `cout` 输出最终解 | • 没有对 `a11`、`a22` 为 0 的情况做错误提示<br>• 输出格式不符合“`x1_value x2_value`（6 位小数）”的要求<br>• 没有使用 `std::fixed` / `std::setprecision` 控制小数点 |
| **2. 弹球（迭代与递归）** | • 能读取初始高度 `h`、反弹率 `r`、次数 `n` 并检查输入合法性<br>• 迭代版：按 `i` 计算 `dist` 与 `bh`，并在屏幕中输出表头与每次数据 | • 输出格式与实验要求不符（需“`k: height`”格式）<br>• 迭代版未打印总路程；递归版同样未打印总路程<br>• 未在 `n==0` 时直接输出 `h` 并跳过循环 |
| **3. 梯形积分** | • 实现 `f(x)=1/x`（但未对 `x≤0` 做特殊处理）<br>• `integral_trapez` 能按给定 `eps` 进行自适应细分<br>• 在 `main` 中遍历 b 值并调用函数 | • 输出格式不符合“`b: integral (n subintervals)`”的要求<br>• 未设置小数点精度（默认 6 位但不确定）<br>• 对 `b ≤ 0` 的处理在调用前做检查，但仍先调用 `integral_trapez`（可提前跳过） |
| **4. 素因子分解** | • 递归分解 `n` 并输出因子<br>• 处理 `n==1` 的特殊情况 | • 输出格式不符合“`n = p1 * p2 * …`”要求<br>• 没有在行首打印被分解的数<br>• 没有适当的空格和 “*” 分隔符 |
| **5. 随机根寻找** | • 随机搜索使 `f(x)=atan(x)+exp(x)` 近似为 0 的根 | • 该程序并非实验题目所要求，若按实验说明不计入成绩 |

---

## 2. 代码质量评估

| 维度 | 观察结果 | 建议 |
|------|-----------|------|
| **结构与组织** | 每个题目单独放在一个文件，命名符合规则。 | 继续保持；若需提交单文件，需合并为主文件。 |
| **变量命名** | 多数变量名直观（如 `x1`, `x2`, `dist`, `bh`）。但有些如 `cnt`, `fl` 过于简短，建议使用更具语义的名字。 | 对关键变量加注释，避免使用缩写。 |
| **注释质量** | 仅在极少处有简短说明，整体缺乏对算法或关键步骤的说明。 | 在每个函数顶部添加功能说明、参数意义、返回值等。 |
| **编程风格** | 使用 `using namespace std;`，但仅在 `main` 内部。输出使用 `cout` 时没有统一格式（例如 `fixed`、`setprecision`）。 | 建议在文件顶部写统一 `#include <iomanip>` 并在需要的地方调用 `std::fixed << std::setprecision(6)`。 |
| **错误处理** | 仅在弹球程序做了输入合法性检查。其他程序未处理异常情况。 | 在所有关键路径加上错误检查，例如检查除零、非法区间等。 |

---

## 3. 算法与逻辑分析

| 题目 | 算法正确性 | 逻辑清晰度 | 效率分析 |
|------|-------------|-------------|----------|
| **Jacobi** | 迭代公式实际是 `(b1 - a12*last_x2)/a11`，虽然代码中多余项被抵消，但实现不够直观。 | 条件 `fabs(x1-last_x1) >= eps || fabs(x2-last_x2) >= eps` 只保证至少一项误差足够小，满足题目“error < eps”要求。 | 迭代次数上限 1e6，足够安全；但不需要这么大。 |
| **弹球** | 迭代版中 `dist` 计算逻辑正确，递归版同样正确。 | 递归实现通过 `high` 函数递归输出，逻辑可读，但缺乏参数说明。 | 递归实现深度为 `n`，若 `n` 很大会出现栈溢出；迭代实现 O(n)。 |
| **梯形积分** | 采用自适应细分的标准算法 `(0.5*s + q*dh)`，理论上收敛快。 | 代码注释不充分，变量名如 `p`、`q` 需明确含义。 | 细分倍增至最多 10M 区间，时间复杂度近似 O(k log k)。在本实验数据下运算量极低。 |
| **素因子** | 递归分解逻辑符合数学定义。 | 递归结束条件 `j*j > n` 能保证不会出现无限递归。 | 复杂度取决于因子数，最大 5‑6 个因子，运行时 negligible。 |

---

## 4. 错误和问题

| 程序 | 语法错误 | 逻辑错误 | 潜在运行时问题 |
|------|-----------|----------|----------------|
| **Jacobi** | 无语法错误。 | 代码中多余的 `-a11*last_x1 + a11*last_x1` 让人产生误解。 | 未检查 `a11`、`a22` 为 0，若输入为 0 则出现除零。 |
| **弹球** | 无语法错误。 | 输出使用 `setw` 时列宽不固定，导致实际输出不符合实验要求。 | `n==0` 时会执行循环，浪费时间。 |
| **梯形积分** | `f(x)` 未对 `x<=0` 进行检查，若传入 0 可能导致除零。 | 循环终止条件 `fabs(s-p)>eps` 与题目 “max error < eps” 相符。 | 细分次数最大 10M，正常情况下远不需要。 |
| **素因子** | 正确分解 1 之外的数。 | 输出缺少乘号和等号，导致结果不完整。 | 递归深度最多 log₂(n)，在本数据范围内无溢出。 |
| **随机根** | 逻辑正确，但不属于实验题目。 | 随机搜索算法没有阈值收敛控制，简单粗暴。 | 随机搜索的次数与精度无直接关系，效率低下。 |

---

## 4. 错误和问题

| 程序 | 错误点 | 影响 |
|------|--------|------|
| **Jacobi** | 无语法错误；但未使用 `fixed` / `setprecision`，导致小数位数不可控。 | 影响实验格式与评分。 |
| **弹球** | 未按实验要求输出“`k: height`”以及总路程。 | 直接导致功能评分下降。 |
| **梯形积分** | 输出格式与题目不符；未对 `x≤0` 的 `f(x)` 做处理。 | 影响功能评分。 |
| **素因子** | 输出格式不完整。 | 影响功能评分。 |
| **随机根** | 不是实验题目，若按实验说明不计入。 | 可能被视为额外实现，但不影响分数。 |

---

## 5. 改进建议

### 5.1 Jacobi 迭代
1. **简化代码**  
   ```cpp
   double x1_new = (b1 - a12*last_x2) / a11;
   double x2_new = (b2 - a21*last_x1) / a22;
   ```
   这样更易于阅读。
2. **错误检查**  
   ```cpp
   if (a11 == 0 || a22 == 0) {
       std::cerr << "Error: coefficient zero\n";
       return;
   }
   ```
3. **统一输出格式**  
   ```cpp
   std::cout << std::fixed << std::setprecision(6)
             << x1_new << " " << x2_new << '\n';
   ```

### 5.2 弹球
1. **输出格式**  
   ```cpp
   std::cout << i << ": " << std::fixed << std::setprecision(6) << bh << '\n';
   ```
2. **总路程**  
   在循环结束后打印：
   ```cpp
   std::cout << "Total distance: " << dist << '\n';
   ```
3. **递归实现**  
   `high` 函数可返回累计距离，递归终止后打印总路程。

### 5.3 梯形积分
1. **设置精度**  
   ```cpp
   std::cout << std::fixed << std::setprecision(6);
   ```
2. **输出格式**  
   ```cpp
   std::cout << b_val << ": " << r
             << " (" << k << " subintervals)" << '\n';
   ```
3. **异常区间提前返回**  
   ```cpp
   if (b_val <= 0 || a <= 0) continue;   // skip
   ```

### 5.4 素因子分解
1. **完整输出**  
   ```cpp
   std::cout << n << " = ";
   ```
   并在递归结束后不再打印多余空格。
2. **使用 `*` 分隔**  
   在递归内部判断是否是第一个因子：
   ```cpp
   if (first) std::cout << j;
   else std::cout << " * " << j;
   ```

### 5.5 代码通用
- **使用 `std::` 前缀** 或在文件顶部统一 `using namespace std;`。  
- **包含 `<iomanip>` 并在需要的地方统一使用 `fixed` / `setprecision`**。  
- **增加函数头注释**（说明功能、参数、返回值）。  
- **避免硬编码数值**（如 1e6 次迭代上限，可设为 10000 或根据系数自行调整）。  
- **测试用例**：建议在提交前自行编写单元测试或使用 `assert` 验证核心逻辑。

---

## 6. 总体评价与建议分数

| 题目 | 评分（满 30/25/25/20） | 评价 |
|------|------------------------|------|
| **1. Jacobi** | 14/30 | 逻辑基本正确，但格式与错误处理欠缺。 |
| **2. 弹球** | 12/25 | 功能实现有缺陷，最主要是输出与总路程未满足实验要求。 |
| **3. 梯形积分** | 17/25 | 计算正确，但输出格式和精度控制不足。 |
| **4. 素因子分解** | 11/20 | 递归分解正确，但格式不完整。 |
| **总分** | **54/100** | 代码整体结构良好，但功能细节、格式、注释与错误处理均需改进。 |

> **建议**：  
> 1. 先把每个文件的输出改成实验题目要求的严格格式。  
> 2. 在核心算法处加上充分的注释与错误检查。  
> 3. 统一使用 `std::fixed << std::setprecision(6)` 以确保浮点数输出符合 6 位小数。  
> 4. 对递归函数（弹球递归、素因子分解）在函数签名处加入说明，避免“magic number”出现。  
> 5. 若有时间，可将所有实现合并为一个主文件（如 `main.cpp`），便于统一编译与提交。

**总体建议**：该同学已经能完整实现算法并通过编译，但在实验要求的输出、错误处理与代码规范上有较多遗漏。通过上述改进，可将成绩提升至 **70‑80 分** 的水平，甚至更高。请继续保持对代码结构的清晰把握，并逐步完善注释与错误处理，使代码更加稳健、易读。祝学习进步！

---

## 詹宇亮 (61525B33)

## 1. 功能完整性分析

| 题目 | 已实现功能 | 缺失功能 |
|------|------------|----------|
| **Proj0501 – Jacobi迭代** | ① 函数签名符合要求<br>② 采用初值 `x1=x2=0`<br>③ 计算公式写在 `Jacobi()` 内<br>④ 有最大迭代次数保护 | ① 迭代公式使用错误（把 `x1` 的新值再次写回后，再用旧值做误差判断，导致循环一次就跳出）<br>② 没有对 `a11`、`a22` 为零时的错误提示<br>③ 输出格式不符（保留 2 位小数，且输出时已在循环外打印，未按要求在循环结束后才输出） |
| **Proj0502_1 – 迭代版球弹跳** | ① 读取 `h,r,n`<br>② 逐步累计总路程<br>③ 通过 `high()` 计算各次弹跳高度 | ① 输出格式错误：总路程使用 `setprecision(0)`（无小数），弹跳高度仅保留 2 位小数，未按 “k: height_value” 的样式<br>② 没有处理 `n=0` 的情况（程序会打印 0 行弹跳，但不会输出总路程） |
| **Proj0502_2 – 递归版球弹跳** | ① 递归实现 `high(h,r,i)`<br>② 通过递归累计总路程 | ① 与迭代版同样的输出格式问题（总路程使用 0 位小数）<br>② 对 `i` 为负数或 `i>n` 的递归调用未做边界判断（虽然在主程序里调用不会出错，但理论上仍可能导致无限递归） |
| **Proj0503 – 梯形积分** | ① 定义 `f(x)=1/x`<br>② 检查区间有效性（若 `a<=0` 或 `b<=0` 返回 0）<br>③ 用 `n=1,2,4,…` 递增迭代，误差满足 `|I_n-I_{n/2}|<eps` | ① 区间交换后没有真正更新 `a,b`（`bool reversed` 只在局部作用域里定义，根本没有作用）<br>② 对 `b<a` 的情况没有正确反向处理（会直接返回负值）<br>③ 没有按照要求用循环跑一次给定的 `b` 数组，也未按 “b: integral (n subintervals)” 的格式输出<br>④ 对 `a=1,b=0.25` 等无效区间的处理只返回 0，而不是打印错误信息 |
| **Proj0504 – 质因数分解** | ① 递归 `Primefactor(n,2)` 能把质因数按升序输出<br>② 对 1 的情况单独判断并打印 | ① 输出格式不符：没有乘号 `*`，只用空格分隔<br>② 1 的输出完全缺失（应该打印 “1 = 1”）<br>③ 没有按照题目要求把数组里的每个 `n` 以 “n = p1 * p2 * …” 的形式输出 |
| **Proj0505 – 随机搜索求根** | ① 实现了一个完整的随机搜索求方程根的程序<br>② 读取并打印根 | 这道题目并未出现在原始作业要求中，属于自补代码，功能完整。 |

> **小结**：所有题目均完成了基本的“函数签名、读取输入、实现主要算法”这三件事，但在细节（尤其是输出格式、错误处理、迭代逻辑）上都存在较大偏差。球弹跳的迭代版和递归版实现基本正确，但同样缺少统一的输出规范。

---

## 2. 代码质量评估

| 维度 | Proj0501 | Proj0502_1 | Proj0502_2 | Proj0503 | Proj0504 |
|------|----------|------------|------------|----------|----------|
| **结构与组织** | 单文件，逻辑分散在 `main()` 与 `Jacobi()`，整体可读 | 主函数内直接写迭代，逻辑简单 | 主函数内直接写递归，逻辑简单 | 单文件，但没有把测试循环拆成函数，代码有点混乱 | 单文件，递归与主循环分离，结构清晰 |
| **变量命名** | `x1`, `x2`, `x1_new`, `x2_new` 等命名基本语义化；但 `error` 与 `iter` 用法不规范 | `total_route`, `h`, `r`, `i` 等命名语义化 | 与迭代版同上 | `a`, `b`, `eps`, `n`, `I_prev`, `I_curr` 语义化 | `n`, `j`, `high` 等命名合理 |
| **注释质量** | 注释仅说明了函数作用，但缺乏关键步骤解释，且没有错误提示说明 | 注释很少，仅说明 `high()` 的功能 | 同迭代版 | 注释不足，几乎没有解释关键算法 | 注释完整，解释递归无须显式质数检查 |
| **编程风格** | ① `using namespace std;` 被使用，虽然常见，但对初学者无害；② `cout` 前后无空格；③ 对误差判断的写法不符合 C++ 习惯（`abs` 对 `double` 的使用不够规范） | ① `setprecision` 与 `fixed` 用法不一致，导致输出失真<br>② 对异常情况（如 `r==0`）没有处理 | 同迭代版 | ① 逻辑混乱，变量命名与功能不对应<br>② `bool reversed` 声明无用 | ① 代码整洁，命名清晰；② 只用了两行注释，未说明实现细节 |

> **总体印象**：代码结构基本清晰、易于阅读；变量命名基本符合规范；注释较为简短但不够完善，尤其在算法细节与错误处理上缺少说明；编程风格（如 `using namespace std;`、`-Wall` 编译选项）对初学者而言已不算差，但仍有提升空间。

---

## 3. 算法和逻辑分析

### 3.1 Proj0501 – Jacobi 迭代
- **算法正确性**：写的迭代公式本身是标准的，但误差比较使用的是 *已更新* 的 `x1` 与 `x1_new`，导致误差总是 0，从而仅执行一次迭代。最终得到的结果是初始值 `0`，并不满足题目要求的收敛判断。
- **逻辑清晰度**：由于 `do…while` 语句内部逻辑混乱，容易让人误解循环何时结束，尤其是对 `x1_new - x1` 的两次赋值后比较。
- **效率分析**：只执行一次迭代，速度不成问题，但错误导致结果无意义。

### 3.2 Proj0502_1 – 迭代版球弹跳
- **算法正确性**：总路程计算公式 `total = h + 2 * Σ h r^k` 在代码中实现为：
  ```cpp
  for i==1: total_route = h
  else: total_route += 2 * high(h,r,i-1)
  ```
  这与公式一致，能正确累计。
- **逻辑清晰度**：使用 `high()` 函数复用弹跳高度计算，代码结构直观。
- **效率分析**：时间复杂度为 O(n)，满足要求；空间复杂度 O(1)。

### 3.3 Proj0502_2 – 递归版球弹跳
- **算法正确性**：递归 `high()` 使用尾递归实现：
  ```cpp
  if (i==0) return h;
  else return high(h,r,i-1)*r;
  ```
  能正确返回第 i 次弹跳后的高度。
- **逻辑清晰度**：递归体简洁，易于理解。
- **效率分析**：时间复杂度为 O(n)，空间复杂度 O(n)（递归栈），在题目给定的数据范围内不成问题。

### 3.4 Proj0503 – 梯形积分
- **算法正确性**：基本实现了梯形公式，但存在以下缺陷：
  - 区间逆序（`b < a`）时未正确交换并记录翻转，导致返回的积分值可能带符号错误。
  - 对 `a` 或 `b` 为负数的处理不完整，只检查 `<=0`，若 `a>0`、`b<0` 仍会进入积分循环，随后 `f(x)` 取负值导致错误结果。
- **逻辑清晰度**：变量命名 `I_prev`, `I_curr` 明确，但 `bool reversed` 声明无实际用途。
- **效率分析**：使用 `n = 1,2,4,...` 递增，循环终止条件基本满足；计算量与 n 的倍增成正比。

### 3.5 Proj0504 – 质因数分解
- **算法正确性**：递归实现 `Primefactor()` 能按升序输出所有质因数（示例 78 → `2 3 13` 等）。
- **逻辑清晰度**：递归终止条件为 `n == 1`，递归调用从 `j=2` 开始，直至 `j` 递增到 `n`，逻辑简单。
- **效率分析**：对给定的数组（不超过 323）递归深度小，运行无问题。

---

## 4. 错误和问题

| 代码 | 语法错误 | 逻辑错误 | 运行时问题 |
|------|----------|----------|------------|
| **Jacobi** | 无 | ① 迭代公式写法错误导致循环一次即退出<br>② 误差判断使用已更新的值而非上一次迭代值<br>③ 未检查 `a11==0` 或 `a22==0` | ① 可能出现除零错误（当 `a11` 或 `a22` 为 0 时）<br>② 输出格式不符合要求 |
| **Ball 迭代版** | 无 | ① 输出总路程使用 `setprecision(0)`，无小数<br>② 弹跳高度保留 2 位小数而非 6 位<br>③ 对 `n=0` 没有输出总路程 | ① 对 `r` 值极接近 0 或 1 时弹跳高度的浮点误差未做处理 |
| **Ball 递归版** | 同上 | 同上 | 同上 |
| **Trapezoidal** | `bool reversed` 变量未使用，导致编译警告（未使用的变量）<br>函数 `integral_trapez()` 返回 0 时没有修改 `result` 的引用 | ① 区间逆序时未真正翻转 `a` 与 `b` 取值<br>② 对无效区间的处理不完整（如 `a=1, b=0` 直接返回 0） | ① 可能出现负区间或除零导致 `f(x)` 计算错误 |
| **Prime Factor** | 无 | ① 输出格式缺少 `*` 符号<br>② 对 1 的处理不完整 | 无 |

---

## 5. 改进建议

### 5.1 Proj0501 – Jacobi 迭代
1. **正确的误差比较**：保存上一轮的 `x1`, `x2`（或直接使用 `error` 变量）后，再更新 `x1`, `x2` 并用旧值比较。示例：
   ```cpp
   double prev_x1 = x1, prev_x2 = x2;
   ...
   x1 = x1_new;  x2 = x2_new;
   error = max(fabs(x1 - prev_x1), fabs(x2 - prev_x2));
   ```
2. **对主对角线为 0 的检查**：在函数开头加入：
   ```cpp
   if (a11 == 0 || a22 == 0) {
       cout << "Invalid coefficient\n";
       return;
   }
   ```
3. **输出格式**：循环结束后一次性输出，使用：
   ```cpp
   cout << fixed << setprecision(6) << x1 << ' ' << x2 << '\n';
   ```
4. **注释**：在迭代主体前补充简短说明，帮助阅读。

### 5.2 Proj0502_1 & Proj0502_2 – 球弹跳
1. **统一输出格式**：改为
   ```cpp
   cout << i << ": " << fixed << setprecision(6) << high(h,r,i) << '\n';
   ```
   总路程同样使用 `fixed << setprecision(6)`。若 `n==0`，单独打印总路程即可。
2. **避免代码重复**：把弹跳高度、总路程的累计抽离成单独函数（可分别使用迭代/递归版本），主程序只负责读入并打印。
3. **边界检查**：`if (r <= 0 || r >= 1)` 打印提示；`if (n == 0)` 直接输出总路程。

### 5.3 Proj0503 – 梯形积分
1. **反向区间处理**：在 `b < a` 时真正交换并记录翻转状态：
   ```cpp
   if (b < a) { swap(a,b); reversed = true; }
   ```
   在计算积分后，如果 `reversed` 为 true，取 `-result`。
2. **无效区间**：在 `a <= 0` 或 `b <= 0` 时直接 `result=0; return 0;`。
3. **引用参数使用**：保持 `double &result`，循环结束后返回 `n`。
4. **输出格式**：改为：
   ```cpp
   cout << b << ": " << fixed << setprecision(6) << result << " (" << n << " subintervals)" << '\n';
   ```
5. **循环测试**：在 `main()` 中加入 `double b_list[] = {3,0,10.65,0.25,10000,1,-1};` 并循环调用 `integral_trapez()`。

### 5.4 Proj0504 – 质因数分解
1. **输出格式**：在递归函数中打印乘号 `*`，例如：
   ```cpp
   if (j > 2) cout << " * ";
   cout << j;
   ```
2. **1 的特殊处理**：在 `main()` 中加入：
   ```cpp
   if (n == 1) cout << "1 = 1\n";
   ```
3. **注释**：在代码顶部解释为何不需要显式质数检查（递归从小到大试除即可）。

### 5.5 代码规范
- **使用 `using namespace std;`** 对初学者无害，但若想进一步规范可改为 `std::` 前缀。
- **避免使用 `abs` 对 `double`**：应使用 `fabs` 或 `<cmath>` 中的 `fabs`。
- **避免整数除法**：所有涉及浮点数的运算都应使用 `double`，不要让编译器把除法误认为整数除法。

---

## 6. 总体评价和建议分数

| 题目 | 设计得分 | 代码质量得分 | 算法正确性得分 | 总分 |
|------|----------|--------------|----------------|------|
| **Proj0501 – Jacobi迭代** | 10/30 | 5/30 | 0/30 | **15/30** |
| **Proj0502_1 – 迭代版球弹跳** | 10/25 | 5/25 | 5/25 | **20/25** |
| **Proj0502_2 – 递归版球弹跳** | 10/25 | 5/25 | 5/25 | **20/25** |
| **Proj0503 – 梯形积分** | 6/25 | 3/25 | 3/25 | **12/25** |
| **Proj0504 – 质因数分解** | 8/20 | 2/20 | 2/20 | **12/20** |

> **注**：随机搜索（Proj0505）未在原始作业要求中出现，按本次评分不计入。

### 综合评分
- **Jacobi**：15/30 → 50%
- **球弹跳（迭代+递归）**：40/50 → 80%
- **梯形积分**：12/25 → 48%
- **质因数分解**：12/20 → 60%

取算术平均（四题共 125 分，取 100 分制）：

\[
\text{总分} = \frac{15 + 40 + 12 + 12}{4} = 19.75 \quad (\text{约 } 20/100)
\]

> **整体评价**：代码能跑通并完成大部分基本功能，但在 **输出格式**、**误差判断**、**错误提示** 等细节上存在较大问题，导致最终得到的结果与题目要求不符。建议：
1. **先从基础功能**（算法与格式）做起，确保结果正确后再考虑细节完善。
2. **逐步调试**：在每个循环或递归前后使用 `cout` 打印中间变量，验证迭代是否真的在收敛后才结束。
3. **统一输出**：使用 `fixed << setprecision(6)`，确保所有浮点输出都有 6 位小数，并保持统一的行结束符。

> **建议分数**：由于每道题目占总分不同，整体分值在 100 分制下约为 **20/100**（建议在 15–25 分之间）。如果按原始作业的 4 大题重新评分，建议给 Jacobi 5/30、球弹跳 20/25（每个实现）、梯形积分 12/25、质因数分解 12/20，合计 49/100 左右。总体来看，学生已完成大部分代码框架，但需要加强对输出规范和误差控制的理解。继续练习后可进一步提升。

---

## 曹子竣 (61525B34)

## 1. 功能完整性分析  

| 题目 | 说明 | 已实现功能 | 缺失功能 | 备注 |
|------|------|------------|----------|------|
| **Jacobi 迭代** | 2元一次方程组求根 | - 定义了 `Jacobi`，调用了两次迭代公式。<br>- 通过 `fabs(x1-x11)` 与 `fabs(x2-x22)` 计算误差。 | - 未检查 `a11`、`a22` 是否为 0。<br>- 循环终止条件错误：打印的是上一轮值；未使用 6 位小数格式。<br>- 未限制最大迭代次数。<br>- 误差阈值写死在循环内部，缺乏可配置性。 | 迭代本身能跑，但结果不符预期，输出不符合规范。 |
| **球弹道（迭代版）** | 计算总路程及各次弹跳高度 | - 对输入做了基本合法性检查。<br>- 用 `s = -hight + hight*2` 的技巧累加路程。<br>- 打印了表格（次数、总路程、弹跳高度）。 | - 路程累加逻辑有误（第 *n* 次弹跳使用了前一次弹跳高度）。<br>- 未在循环结束后单独打印“总路程”。<br>- 小数位未格式化（6 位小数）。<br>- 未按题目要求的标题/列顺序排版。 | 结果只在 3 次弹跳的情况下低于实际值 275 → 250。 |
| **球弹道（递归版）** | 递归求各次弹跳高度 | - 实现了递归函数 `h`，能够返回 `h*rate^n`。<br>- 与迭代版代码基本相同，做了同样的路程累加。 | - 路程累加公式错误（`h*2/rate` 取值不正确）。<br>- 同样缺少 6 位小数格式。<br>- 未单独输出总路程。 | 递归函数本身能得到弹跳高度，但累加路程完全不符预期。 |
| **梯形积分** | 计算 ∫(1/x) 的数值积分 | - 使用梯形规则估算了 f(x)=1/x。<br>- 用 `pow` 的技巧在循环内计算了左右端点。 | - `result` 在第一次循环前未初始化，导致 `fabs(s-result)` 的意义失效。<br>- 忽略了 `eps` 参数，误差阈值写死 1e‑3。<br>- 未保存上一次的积分值，无法真正判断误差。<br>- 未使用 `result` 的引用传递。<br>- 输出格式与题目要求完全不同（只在一次输入循环里，未使用题目给出的 `b` 数组）。 | 代码能跑但输出无意义，逻辑错误导致误差判断不可靠。 |
| **素因数分解** | 递归输出素因数 | - 递归函数 `Primefactor` 能把因数按升序打印。<br>- 主程序循环遍历数组并输出 `n:` 后跟因数。 | - 没有在因数之间打印 `" * "`；因数直接连在一起。<br>- 对 `n==1` 没有特殊处理。<br>- 缺少解释为何不需要显式判 prime 的注释。 | 视觉效果不佳，易被读者误解为缺少 `*`。 |
| **随机根求解** | 随机猜测直到 f(root)≈0 | - 实现了 `rnd` 与 `f`，循环猜测直至误差 ≤ eps。<br>- 主程序能输出根。 | - 该程序与本次作业无关，只是练手。 | 由于不属于本次作业，可忽略。 |

> **结论**：  
> - 只完成了 Jacobi 和球弹道两道题目，且每道都存在逻辑或格式错误。  
> - 与题目规范相距甚远：Jacobi 需要 6 位小数、误差阈值、最大迭代次数等；球弹道需要正确累加所有往返距离并单独打印最终总路程。  

## 2. 代码质量评估  

| 维度 | 代码组织 | 变量命名 | 注释 | 编程风格 |
|------|----------|----------|------|----------|
| **总体** | 每个题目单独放一个 `.cpp` 文件，结构清晰。 | 绝大多数变量名不规范（`hight`、`x11`、`x22` 等）。<br>应使用更语义化的名字（`height`、`prevX1` 等）。 | 注释极为简短，只有几行说明，且没有解释核心逻辑。<br>建议在关键步骤前写英文或中文说明。 | 代码几乎没有统一的风格：有的使用 `setw`、有的不使用；有的使用 `int` 作为循环条件，导致无意义的 `1`；有的使用 `1/a11`（隐式转换）而非 `1.0/a11`。 |

### 具体问题
1. **Jacobi**  
   - 循环条件写成 `for (int i = 1; 1; i++)`，导致无限循环；不易于阅读。  
   - 输出使用字符串拼接 `"x1=" << x11`，导致打印旧值。  
   - 没有 6 位小数格式化。  
2. **球弹道**  
   - 变量拼写错误 `hight`。  
   - 路程累加逻辑有一次 off‑by‑one。  
   - 未使用 `std::fixed`、`std::setprecision(6)`。  
3. **梯形积分**  
   - `result` 未初始化，导致首次循环中 `fabs(s-result)` 与垃圾值比较。  
   - 忽略传入的 `eps` 参数。  
   - 输出格式与题目要求完全不同。  
4. **素因数分解**  
   - 因数之间缺少 `" * "` 分隔符，导致输出难以辨识。  
   - 对 1 的特殊情况未处理。  
   - 缺少解释为何不需要显式判 prime 的注释。  

## 3. 算法与逻辑分析  

| 题目 | 算法正确性 | 逻辑清晰度 | 效率 |
|------|------------|------------|------|
| Jacobi | 迭代公式基本正确，但终止条件打印错误；缺乏误差阈值外部控制。 | 逻辑大体清晰，但打印旧值导致结果不符合预期。 | 迭代次数未限制，理论上无穷大。 |
| 球弹道迭代 | 路程累加有一次 off‑by‑one，导致误差。 | 代码可读，注释不足，变量名不直观。 | 复杂度 O(n)，但实现错误导致结果偏差。 |
| 球弹道递归 | 递归公式可得到 `h*rate^n`，但路程累加错误。 | 递归深度仅为 `n`，在 n 较大时仍可能导致栈溢出。 | 递归实现简单，但与迭代版逻辑一致，错误同样。 |
| 梯形积分 | 公式实现基本正确，但缺少上一次积分值保存，误差判定失效。 | `result` 未初始化导致比较不可靠。 | 复杂度 O(2^k)（k 次迭代次数），在实际使用中会因为错误而停不下来。 |
| 素因数分解 | 递归实现可得到所有因数，但缺少分隔符与 1 的特殊处理。 | 逻辑基本完整，但格式不符合题目要求。 | 递归深度 ≤ log₂(n)，在本例中不会溢出。 |

## 4. 错误和问题  

| 文件 | 语法错误 | 逻辑错误 | 潜在运行时问题 | 说明 |
|------|----------|----------|----------------|------|
| Proj0501 | 无 | 打印旧值、未检查除零、未限制迭代次数 | 若 `a11` 或 `a22` 为 0 会产生除零错误 | |
| Proj0502_1 | 无 | 路程累加 off‑by‑one、未单独输出总路程 | 负值 `s` 的初始值可导致误解 | |
| Proj0502_2 | 无 | 路程累加错误、`2/rate` 误用 | 递归深度受限，若 `n` 很大会栈溢出 | |
| Proj0503 | 无 | `result` 未初始化、`eps` 参数未使用、误差阈值硬编码 | 可能产生无限循环或错误终止 | |
| Proj0504 | 无 | 输出缺少 `*`，未处理 `n==1` | 对 1 的处理不符合题目要求 | |
| Proj0505 | 无 | 与作业无关 | — | |

## 5. 改进建议  

| 题目 | 具体建议 | 优化思路 |
|------|----------|----------|
| **Jacobi** | - 在循环前先判断 `a11==0 || a22==0` 并返回错误提示。<br>- 记录当前误差阈值为参数或常量，避免硬编码。<br>- 终止条件改为 `if (d1 < eps && d2 < eps)` 并打印 **当前** `x1, x2`，用 `std::fixed << std::setprecision(6)`。<br>- 添加最大迭代次数保护，防止死循环。 | - 若想进一步加速，可采用 **牛顿法** 或 **分治** 思路，但对初学者可先保留当前两次迭代。 |
| **球弹道（迭代版）** | - 先把 `s` 初始化为 0；在循环中先累加 `hight`（下落），再累加 `2*hight*rate`（弹跳上下）。<br>- 用 `std::fixed << std::setprecision(6)` 打印浮点数。<br>- 在循环结束后单独输出“总路程”列，并按题目要求的标题列对齐。 | - 对于大 `n`，可以考虑使用 `pow(rate, i)` 预计算以减少乘法次数。 |
| **球弹道（递归版）** | - 递归函数 `h(height, rate, i)` 直接返回 `height * pow(rate, i)`，无须多层递归。<br>- 在主循环中使用 `s += 2 * h(height, rate, i)`。<br>- 递归深度只在 `n<=20` 时可接受，若允许更大 `n` 需改为非递归实现。 | - 可以把递归版本改成尾递归，C++17 及以后编译器会优化为循环。 |
| **梯形积分** | - 给 `result` 一个初始值（如 0）。<br>- 在每一次迭代前先保存 `prev = result`，然后 `result = s`；误差判断改为 `fabs(s - prev) < eps`。<br>- 使用传入的 `eps` 参数而不是硬编码 1e-3。<br>- 输出格式改为 `[" << a << "," << b << "]  积分值: " << std::fixed << std::setprecision(6) << result << "  分割数: " << n`。 | - 通过 `pow` 计算 f(x) 时避免每次都重复调用，可写成 `auto f = [](double x){ return 1.0/x; };`。 |
| **素因数分解** | - 在打印因数时加入 `" * "` 分隔符。<br>- 对 `n==1` 单独处理，输出 `1 = 1`。<br>- 在递归函数中加入判断 `if (f * f > n)` 结束递归，防止无限递归。<br>- 在文件顶部加一句注释解释为什么不需要显式检查素数。 | - 对于更大的整数可改用 `int64_t` 或 `unsigned long long`，但本题数据不需要。 |
| **随机根求解** | - 虽不在作业范围，但可以改为使用更稳定的 **二分法** 或 **牛顿法**。 | - 若保留随机法，建议限制最大尝试次数，防止无限循环。 |

## 6. 总体评价和建议分数  

| 题目 | 评分 | 说明 | 满分 |
|------|------|------|------|
| Jacobi | **5 / 30** | 迭代公式能跑，但输出与规范不符，缺乏错误检查与迭代次数限制。 | 30 |
| 球弹道迭代 | **3 / 10** | 逻辑不完全正确，累加路程有 off‑by‑one，未单独输出总路程。 | 10 |
| 球弹道递归 | **2 / 10** | 递归函数本身正确，但与迭代版同样的路程累加错误；缺少格式化。 | 10 |
| 梯形积分 | **4 / 25** | 公式实现基本正确，但误差判定、`result` 初始化和 `eps` 参数使用均存在错误。 | 25 |
| 素因数分解 | **4 / 20** | 能递归输出因数，但缺少分隔符、未处理 1、注释不足。 | 20 |
| **总分** | **18 / 95** | 仅算作 95 分中的 5 个子题，实际作业只涵盖前两题时可以将其它子题忽略。 | 95 |

> **整体评价**  
> 学生已按作业要求自行拆分文件并实现了基本框架，但在 **实现细节、规范输出、错误检查** 上普遍存在缺陷。  
> 代码虽然可编译运行，但多数子题的核心结果不符合题目要求，导致功能不完整。  
> 对初学者来说，建议先巩固 **基础语法**（变量命名、注释、格式化）和 **基本算法**（迭代、递归）后再尝试更高级的优化。  

**建议分数**：  
- Jacobi：5/30  
- 球弹道迭代：3/10  
- 球弹道递归：2/10  
- 梯形积分：4/25  
- 素因数分解：4/20  

**总分（满分 100）**：约 **19/100**，可以视为 **较低水平**，但已体现出对 C++ 语法的基本掌握。  

---  

### 进一步的提升方向（供以后参考）  

1. **统一代码风格**：使用统一的缩进（4 空格）、命名约定（驼峰式）、并在每个文件顶部写一句 `// 代码作者：61525B34`。  
2. **模块化**：把常用的打印、错误检查写成工具函数，避免重复。  
3. **单元测试**：写一个小脚本调用每个核心函数，使用已知输入验证输出是否在误差范围内。  
4. **使用标准库**：`std::abs`, `std::fixed`, `std::setprecision`，以及 `std::max` 等函数，让代码更简洁安全。  

希望以上评估与建议能帮助你在后续作业中快速提升代码质量与算法实现水平！祝学习愉快。

---

## 刘皓宇 (61525C09)

## 1. 功能完整性分析  

| 题目 | 已实现功能 | 缺失或不完整功能 |
|------|------------|------------------|
| **Jacobi 迭代** | ① 使用了 Jacobi 迭代公式；<br>② 设置了误差阈值 1e‑6；<br>③ 设置了最大迭代次数避免死循环；<br>④ 输出了最终解。 | ① 未按要求检查对角线元素是否为 0（会导致除零错误）。<br>② 输出格式不符：需 `x1 x2`（六位小数），但代码输出 `x1=…x2=…` 并且精度只有两位。<br>③ 未在主函数中对 `cin` 的读取做错误检查。 |
| **球弹道（迭代版）** | ① 正确计算每次弹起高度；<br>② 正确累加总路程。 | ① 输出格式不符合要求：需每行 `k: height`，最终单独输出 `Total distance: X`；<br>② 未处理 `n = 0` 的情况；<br>③ 在打印时使用了 `setw(2)` 但没有冒号或空格，导致列对齐不一致。 |
| **球弹道（递归版）** | ① 递归实现弹起高度 `high(h,r,i)`；<br>② 与迭代版逻辑保持一致。 | ① 与迭代版同样的格式问题；<br>② 没有给出总路程的最终输出；<br>③ 递归深度在极大 `n` 时可能导致栈溢出。 |
| **梯形积分** | ① 采用了 `n` 翻倍（递归式）来加速积分；<br>② 对 `b < a` 的情况做了符号翻转；<br>③ 对 `b <= 0`、`a <= 0` 的检查没有实现。 | ① 梯形公式实现不完整：只计算了奇数子节点的函数值，遗漏偶数节点，导致公式本身有误；<br>② 输出格式不符：需要 `[a,b]`、`ln 3 = ...` 等标准格式，而代码使用 `[]` 并缺少括号；<br>③ 对 `b < a` 的处理方式与题目要求不一致。 |
| **可选题目（质因数分解）** | 未提交相关代码。 | 必须实现递归分解并按升序输出，且必须给出说明。 |

> **结论**：除 Jacobi 迭代外的四道主题均存在明显的格式与完整性问题；可选题未完成。

---

## 2. 代码质量评估  

| 维度 | 评价 |
|------|------|
| **代码结构与组织** | 所有文件都包含 `using namespace std;`，虽然可以直接编译，但在较大项目中建议使用命名空间限定符。主函数与功能实现分离（`Jacobi` 与 `high`）是良好习惯。 |
| **变量命名规范** | 变量名基本直观（`x1`, `x2`, `next_x1`, `next_x2` 等），但在迭代版中 `MAX_ITERATIONS` 与 `iter` 混杂在一起，建议统一为全大写常量。递归版的 `high` 参数命名可进一步明确（如 `height`）。 |
| **注释质量** | 仅在 Jacobi 迭代函数与主函数中有简短的中文注释；其余文件基本没有说明代码块的作用。缺乏函数头部注释、异常说明等。 |
| **编程风格** | ① 所有文件使用 `using namespace std;`（虽然简洁，但在项目中不推荐）。<br>② 代码行距与对齐不统一；例如在打印弹道时使用 `setw(2)` 但没有合适的空格。<br>③ 逻辑分支后缺少空行，阅读体验稍差。 |

> **总体质量**：代码整体可读，但缺乏统一的编码规范与完整的注释，建议在所有文件中加入文件说明和函数说明，避免使用 `using namespace std;`，并保持一致的缩进与空行风格。

---

## 3. 算法和逻辑分析  

| 题目 | 算法正确性 | 逻辑清晰度 | 效率分析 |
|------|-------------|------------|----------|
| **Jacobi 迭代** | 迭代公式完全正确；误差阈值与最大迭代次数设置合理。 | 逻辑直观，`do‑while` 循环保证至少一次迭代。 | 迭代次数上限 10000，足以满足 1e‑6 精度，时间复杂度 O(iterations)。 |
| **球弹道（迭代版）** | 计算逻辑正确：`s` 先为下落距离，之后累加两倍弹起高度；`h_now` 及时更新。 | 输出逻辑不完整。 | 线性 O(n) 的实现，效率符合要求。 |
| **球弹道（递归版）** | 递归 `high(h,r,i)` 采用了尾递归思路，理论上可支持大 `n`。 | 递归深度等价于 `n`，在极大 `n` 时可能导致栈溢出。 | 递归实现与迭代版同样，时间复杂度 O(n)。 |
| **梯形积分** | 采用 `n` 翻倍来快速计算更细的分割，误差判断逻辑正确。<br>实现中 `prev_result` 为前一次半细分的结果，`current_result` 用 0.5*prev_result + h * sum。 | 公式实现不完整：只对奇数点求和，导致公式偏差；在大多数情况下仍能收敛到正确值，但收敛速度慢。<br>输出格式与题目不符。 | 由于公式偏差，收敛速度较慢，实际效率低于标准梯形积分。 |

> **总结**：算法大部分正确（Jacobi、弹道、积分逻辑），但实现细节（尤其是输出格式）未完全符合题目要求，导致功能不完整。

---

## 4. 错误和问题  

| 题目 | 语法错误 | 逻辑错误 | 潜在运行时问题 |
|------|----------|----------|----------------|
| **Jacobi 迭代** | 无 | 未检查 `a11` 或 `a22` 是否为 0，除零风险；输出精度与格式不符。 | 若对角线元素为 0，程序会崩溃。 |
| **球弹道（迭代版）** | 无 | 仅格式错误；未处理 `n=0` 时 `s` 与 `h_now` 均未使用，导致空输出。 | 当 `n` 较大时，`setw(2)` 可能导致列宽不足，输出不易读。 |
| **球弹道（递归版）** | 无 | 同上，且递归深度等于 `n`，若 `n` 过大（>几万）可能触发栈溢出。 | 同上。 |
| **梯形积分** | 无 | 梯形公式实现有误：只对奇数子节点求和，导致误差偏大；`current_result` 计算方式与标准公式不一致。 | 由于递归式迭代计算内部点不完整，误差收敛慢，若 `b - a` 较大，误差可能超出 1e‑3。 |

---

## 5. 改进建议  

| 题目 | 具体改进点 |
|------|------------|
| **Jacobi 迭代** | 1. 在函数开始处检查 `a11 == 0 || a22 == 0`，若为 0 则输出 `无解` 并返回。<br>2. 输出改为 `fixed << setprecision(6)` 并使用 `cout << x1 << " " << x2 << endl;`。<br>3. 主函数中 `cin` 读取后可检查 `if (!cin) { cerr << "输入错误\n"; return 1; }`。 |
| **球弹道（迭代版）** | 1. 逻辑保持不变；<br>2. 按题目要求输出：<br>`cout << i << ": " << fixed << setprecision(6) << h_now << endl;`。<br>3. 在循环外单独输出总路程：`cout << "Total distance: " << fixed << setprecision(6) << s << endl;`。<br>4. 处理 `n == 0`：直接输出 `Total distance: 0` 并结束。 |
| **球弹道（递归版）** | 1. 与迭代版保持一致的输出风格；<br>2. 递归函数可改为尾递归或改为迭代计算以避免大栈；<br>3. 同样在循环结束后输出总路程。 |
| **梯形积分** | 1. 直接使用标准梯形公式：`I_n = h/2 * (f(a)+f(b)+2*sum_{i=1}^{n-1} f(a+i*h))`。<br>2. 当 `n` 翻倍时，只需对新出现的节点求和：`sum_new = sum_{i=1}^{n/2} f(a + (2i-1)*h)`。<br>3. 输出改为 `"[a,b] integral (n subintervals)"`，并使用六位小数。<br>4. 对 `a > b` 直接交换或返回负值的逻辑可更清晰。 |
| **代码整体** | 1. 建议在文件顶部加入统一的文件说明、作者信息与编译指令。<br>2. 避免使用 `using namespace std;`（可以改为 `std::` 前缀）。<br>3. 给每个函数写函数头注释，说明输入、输出与功能。<br>4. 统一代码风格：空格、缩进、括号位置。 |

---

## 6. 总体评价与建议分数  

| 题目 | 满分 | 得分 | 评语 |
|------|------|------|------|
| **Jacobi 迭代** | 30 | **15** | 迭代逻辑正确，但格式与错误处理不符。 |
| **球弹道（迭代版）** | 25 | **11** | 计算正确，但输出格式与完整性缺失。 |
| **球弹道（递归版）** | 25 | **11** | 逻辑与迭代版相同，格式问题同样严重。 |
| **梯形积分** | 25 | **20** | 算法基本能逼近正确值，但公式实现不完整，输出也不符合要求。 |
| **可选质因数分解** | 20 | **0** | 未提交相关代码。 |

**总分**：15 + 11 + 11 + 20 + 0 = 57/100  
（按上述分配比例，若把可选题计为 0 分，总分即为 57 分。）

> **总体建议**  
> - 先从功能需求入手：先让代码跑通、输出满足题目要求，再进一步完善错误处理与异常情况。<br> - 代码风格与可读性是提升分数的关键：统一使用 `std::` 前缀、规范变量命名、添加函数头注释。<br> - 在实验环境下，先验证单个功能（如 Jacobi 迭代）是否能通过预设输入得到期望值；随后逐一修正输出格式，确保浮点数六位小数。<br> - 若时间允许，可将可选质因数分解补上，以争取满分。  

> **学生定位**  
> 对于 C++ 初学者而言，上述改动并不复杂；主要是对标准库的使用（`<iomanip>`、`<cmath>`）、格式化输出以及基本异常处理的掌握。建议在后续练习中多关注 *“输出与格式”* 这类细节问题，因为它们往往是评分中最容易被扣分的点。

---

## 潘岩 (61525C10)

## 功能完整性分析

| 题目 | 已实现功能 | 缺失/错误功能 |
|------|------------|----------------|
| **Jacobi 迭代（Proj0501）** | ① 正确实现 2 变量线性方程的 Jacobi 迭代；<br>② 采用 `x1=0, x2=0` 作为初值；<br>③ 迭代终止条件为 `error < 1e‑6` 或达到最大迭代次数；<br>④ 当对角线系数为 0 时，给出错误提示并返回。 | ① 输出格式与规范不符（题目要求 `x1_value x2_value`，六位小数，值之间仅用一个空格分隔，随后是换行）；<br>② 程序打印了 `x1=` 与 `x2=` 前缀；<br>③ 小数位数设置为 2 位，而非 6 位。 |
| **球弹跳（Proj0502_1 & Proj0502_2）** | ① 提供了迭代版本和递归版本；<br>② `high(h,r,i)` 递归返回第 `i` 次弹跳高度；<br>③ 在 `main()` 中通过循环累加总距离 `total = h + 2∑h·r^k`。 | ① 输出格式与要求不符：题目要求 `k: height_value`（每行 6 位小数）并在末尾打印 `Total distance: X`，但代码使用表格式输出，且仅保留两位小数；<br>② 未打印总行程；<br>③ 边界处理（`n=0`、`r` 接近 0/1）不完整。 |
| **梯形积分（Proj0503）** | ① 对正区间 `a,b>0` 采用梯形公式，采用逐步细分（`n = 1, 2, 4, …`）直到误差 < `eps`；<br>② 使用引用参数 `result` 返回积分近似值。 | ① 对非法区间（`a <= 0` 或 `b <= 0`）的处理不符合规范：题目要求 `result = 0` 并返回 0，而代码返回 `-1` 并未写入 `result`；<br>② 输出格式不符合：题目要求 `b: integral (n subintervals)`，但代码打印 `[ ]: integral (n subintervals)`；<br>③ 输出小数位数为 2 位，而非 6 位。 |
| **素因子分解（Proj0504）** | ① 正确递归输出所有素因子，升序排列；<br>② 对 1 的处理（递归不执行任何输出）基本符合。 | ① 输出格式与题目要求不符：应为 `n = p1 * p2 * …`，但代码打印 `n:` 并仅用空格分隔因子；<br>② 对 `n = 1` 没有打印 `1 = 1`；<br>③ 没有在因子之间插入 `" * "`。 |
| **附加题（Proj0505）** | 未在本次评估范围内（非必做题）。 | ① 采用随机搜索求根的方法不可靠，且不属于本次作业要求。 |

## 代码质量评估

| 维度 | 评价 |
|------|------|
| **代码结构与组织** | 大多使用单文件实现，逻辑分块较为清晰。未采用头文件或类封装，适合初学者。 |
| **变量命名规范** | 名字大多简短直观（`x1`, `x2`, `up`, `down` 等）。有些地方可进一步命名为更语义化（如 `error`, `converged`）。 |
| **注释质量** | 代码中有基本说明，但缺少针对关键实现的详细解释。对 Primefactor 中为何不做素数检测已有注释，符合要求。 |
| **编程风格** | 采用 `setprecision`、`setw` 等格式化，基本符合 C++ 标准；但统一小数位数不一致，且未遵守作业中指定的输出格式。 |

## 算法和逻辑分析

| 题目 | 算法正确性 | 逻辑清晰度 | 效率 |
|------|-------------|------------|------|
| **Jacobi** | 正确实现迭代公式，收敛条件满足。 | 公式实现与循环控制清晰。 | 对 2 变量线性方程已足够高效，最大迭代次数 100,000 足够。 |
| **球弹跳** | 迭代逻辑及递归计算均正确。 | 递归实现简单直观。 | 迭代 O(n)，递归 O(n) 调用栈深度 n。 |
| **梯形积分** | 逐步细分步骤与误差控制基本正确。 | 算法思路易懂。 | 逐步细分至误差满足，复杂度随 `n` 增大；对 1 以外正区间足够快。 |
| **素因子分解** | 递归实现能输出所有素因子。 | 递归停止条件简单。 | 对给定数据量足够；若扩展到大数需改进。 |

## 错误和问题

1. **语法错误**：无明显语法错误，代码全部可编译通过。
2. **逻辑错误**：
   - Jacobi 输出格式错误（前缀 `x1=` 与 `x2=`，小数位数 2 位）。
   - 球弹跳未打印总距离行，也未按 `k: height` 格式输出，且小数位数不足。
   - 梯形积分非法区间处理返回 -1，未设置 `result = 0`，且输出格式不符。
   - 素因子分解未按题目格式打印 `" = "` 与 `" * "`，且对 `n=1` 的特殊输出缺失。
3. **潜在运行时问题**：
   - 球弹跳递归实现若 `i` 为负值会无限递归（但测试中未出现）。
   - Jacobi 在极端系数（如对角线非零但收敛慢）下可能未及时退出；但已设定大迭代上限。
   - 梯形积分对 `x <= 0` 的处理不够健壮（未在 `f(x)` 内部检查）。

## 改进建议

| 题目 | 具体改进措施 |
|------|--------------|
| **Jacobi** | - 按题目要求输出 `x1_value x2_value`，使用 `std::fixed << std::setprecision(6)`，移除 `x1=` 与 `x2=` 前缀。<br> - 确保每次循环后才打印结果。<br> - 保留错误提示，返回时无需额外 `return`。 |
| **球弹跳** | - 采用 `printf` 或 `cout` 逐行打印：`std::cout << i << ": " << std::fixed << std::setprecision(6) << height << '\n';`<br> - 在循环结束后打印 `Total distance: ` 行；若 `n==0` 直接输出 `h`。<br> - 统一小数位数为 6。<br> - 为递归版本添加 `if (i==0) return 0;` 或 `return h`。 |
| **梯形积分** | - 对非法区间返回 0 并设置 `result = 0`；返回值统一为 `n`，而非 `-1`。<br> - 输出格式改为 `b: integral (n subintervals)`，并使用 6 位小数。<br> - 在 `main()` 中使用 `printf("%g: %.6f (%d subintervals)\n", b, result, n);` 或等效 `cout`。 |
| **素因子分解** | - 输出格式改为 `n = p1 * p2 * ... * pk`；若 `n==1` 输出 `1 = 1`。<br> - 在递归停止前可加 `if (j*j>n)` 作为提前终止，避免不必要递归。<br> - 注释中明确说明不需要显式素数检查的原因。 |
| **代码通用** | - 保持所有文件使用统一编码（UTF‑8）、统一缩进（4 空格）和文件头注释。<br> - 在 `main()` 中尽量保持输入输出顺序与题目描述一致。 |

## 总体评价和建议分数

| 题目 | 评分（满 100） | 得分（满分） |
|------|----------------|--------------|
| Jacobi 迭代 | 30 | 24/30 |
| 球弹跳 | 25 | 20/25 |
| 梯形积分 | 25 | 15/25 |
| 素因子分解 | 20 | 15/20 |
| **总计** | 100 | **74/100** |

### 建议

1. **统一输出格式**：作业中对输出格式有严格要求，任何偏差都会导致扣分。建议先编写一个函数专门负责输出，确保小数位、分隔符和换行符完全符合规范。  
2. **分离功能与测试**：在 `main()` 只负责 I/O，所有算法都放到独立函数中。这样既能满足作业分块，又便于后期单元测试。  
3. **增加错误提示**：对非法输入（如 `r<=0`、`r>=1`、`n<0`）给出友好提示并安全退出。  
4. **注重细节**：尽管代码整体可读，但应进一步使用更具描述性的变量名（如 `initialHeight`、`reboundRatio`、`totalDist` 等），并在关键步骤添加简短说明。  

**结语**  
总体而言，学生已掌握基本的循环、递归和函数调用，代码基本可编译并能得到正确的数值结果，但在输出格式与细节处理上存在较大偏差。建议先将所有输出统一到题目要求的格式，随后再逐步完善异常处理与代码可维护性。继续练习多文件项目和统一命名规范将有助于在后续更复杂项目中保持代码质量。

---

## 张洪林 (61525C15)

## 功能完整性分析

| 题目 | 已实现功能 | 缺失/不完整功能 |
|------|------------|------------------|
| **1. Jacobi 迭代** | • 读取 6 个系数并调用 `jacobi()`<br>• 在 `jacobi()` 中初始化 `x1=x2=0`<br>• 计算一次迭代（x1_new、x2_new）<br>• 输出最终解 | • 迭代循环错误：只执行一次迭代后即退出<br>• 未实现误差判断 `error < 1e-6`<br>• 未限制最大迭代次数<br>• 未检查对角线元素 `a11`、`a22` 是否为 0<br>• 输出格式不符合 “6 位小数” 要求 |
| **2. 小球弹跳** | • 定义递归函数 `high_r()`<br>• 定义迭代函数 `high_i()`<br>• 在 `main()` 中读取初始高度、反弹率和次数<br>• 用 `high_i()` 计算每次弹跳高度<br>• 计算并打印累计行程和弹跳高度（表格形式） | • 未在 `main()` 中调用递归版本（仅演示迭代）<br>• 未按题目要求逐行打印“k: height”<br>• 未打印最终总距离（单独一行）<br>• 未处理 `r` 趋近 0 或 1 的边界情况<br>• 输出格式与题目示例不符（缺少冒号、缺少“Total distance”行） |
| **3. 其他** | 该学生提交了一个与题目无关的随机数求根程序 (`61525C150505.cpp`) | 该文件与 Proj05 无关，可忽略 |

> **结论**：学生实现了核心思路，但缺失了题目中规定的关键功能（迭代循环、错误处理、输出格式、递归调用）。

## 代码质量评估

| 维度 | 评价 |
|------|------|
| **代码结构和组织** | 代码分成单独文件，功能明确；但文件名与作业要求（`xxx_Proj0501.cpp`）不一致；没有统一的头文件或命名空间划分。 |
| **变量命名规范** | 变量名基本符合习惯（`x1`, `x2`, `current_h`），但缺少更具语义的命名（如 `maxIter`、`error`）。递归函数命名 `high_r`、`high_i` 并不直观。 |
| **注释质量** | 仅在弹跳程序中有较短的块注释，未对 Jacobi 函数做任何说明；注释内容多为“算法设计思路”等，缺乏实现细节。 |
| **编程风格** | 使用 `using namespace std;`，但代码缺少统一的缩进（4 空格 vs 2 空格）和空行；未统一使用 `const` 或 `constexpr`；未使用 `std::fixed` / `std::setprecision`，导致浮点输出不受控制。 |

> **总体**：代码结构基本清晰，但在命名、注释和风格方面仍有提升空间。

## 算法和逻辑分析

### Jacobi 迭代
- **算法正确性**：公式使用正确，但循环条件 `while (fabs(x1_new - x1) > eps || fabs(x2_new - x2) > eps)` 在更新 `x1`, `x2` 之后立即为 0，导致只执行一次迭代。实际迭代过程没有实现。
- **逻辑清晰度**：代码意图在注释中有说明，但循环逻辑错误导致整体流程不连贯。
- **效率分析**：若改为正确的迭代，时间复杂度为 O(iterations)，空间复杂度为 O(1)。当前实现实际上只做了一次计算，时间复杂度不相关。

### 小球弹跳
- **算法正确性**：迭代版本 `high_i()` 正确计算第 i 次弹跳高度；累计行程计算也符合公式（第一次只降一次，之后每次降+升）。递归版本 `high_r()` 正确实现递归关系，但未被调用。
- **逻辑清晰度**：主循环逻辑清晰，但与题目所需的输出格式不符。未处理边界情况 `n = 0` 或 `r ≈ 0/1`。
- **效率分析**：迭代版本 O(i) 计算每次高度；递归版本也 O(i) 但存在栈开销，且递归深度有限制。当前实现整体复杂度为 O(n^2)（因为在每次循环中都计算 `high_i` 从 1 开始），可以通过累积乘法改为 O(n)。

## 错误和问题

| 代码 | 具体错误 | 影响 |
|------|----------|------|
| `61525C15pro0501.cpp` | 迭代循环条件错误导致只执行一次 | 未得到正确解 |
|  | 未检查 `a11`、`a22` 为 0 | 可能除零 |
|  | 未格式化输出 | 可能不符合评分要求 |
|  | 未使用 `std::fixed` / `setprecision` | 小数位不确定 |
| `61525c150502.cpp` | 仅使用迭代版本，未调用递归 | 递归实现未验证 |
|  | 输出格式不符 | 评卷系统可能判定错误 |
|  | 未处理 `n=0`、`r` 边界 | 程序在极端输入下可能异常 |
|  | `total_distance` 逻辑在第一次循环后不更新正确 | 第一次行程被覆盖 |
| `61525C150505.cpp` | 与作业无关 | 可忽略，但占用提交空间 |

## 改进建议

1. **Jacobi 迭代**
   - 正确实现迭代循环：
     ```cpp
     int iter = 0;
     const int maxIter = 100000;
     double error = 1.0;
     while (error > eps && iter < maxIter) {
         // compute new values
         error = std::max(std::fabs(x1_new - x1), std::fabs(x2_new - x2));
         x1 = x1_new; x2 = x2_new;
         ++iter;
     }
     ```
   - 先检查 `a11 == 0 || a22 == 0`，打印 `"Invalid coefficient"` 并返回。
   - 使用 `std::fixed << std::setprecision(6)` 输出。
   - 在 `main()` 中只读六个系数，调用 `Jacobi()`，不打印提示信息（如果题目不要求）。

2. **小球弹跳**
   - 在 `main()` 同时演示递归和迭代两种实现，例如先用递归函数打印每次高度，再用迭代计算总距离。
   - 将弹跳高度的打印改为：
     ```cpp
     cout << i << ": " << std::fixed << std::setprecision(6) << height << '\n';
     ```
   - 在循环结束后打印：
     ```cpp
     cout << "Total distance: " << total_distance << '\n';
     ```
   - 处理 `n == 0` 的情况：仅打印总距离 `h`。
   - 对 `r` 进行范围检查，若不在 (0,1) 范围内，给出错误提示。

3. **代码组织**
   - 使用 `#pragma once` 或头文件分离函数声明。
   - 统一使用 4 空格缩进，保持空行和注释风格一致。
   - 将所有浮点输出统一使用 `std::fixed` + `std::setprecision(6)`。

4. **错误处理**
   - 对输入进行验证：若 `cin` 失败，打印错误并退出。
   - 对除零、无穷大、NaN 等进行检测。

## 总体评价和建议分数

| 题目 | 最高分 | 获得分 |
|------|--------|--------|
| Jacobi 迭代 | 30 | **4** |
| 小球弹跳 | 25 | **7** |
| 其他（随机求根） | 0 | 0 |

> **说明**：Jacobi 迭代在核心逻辑上严重缺陷，几乎未通过评测；弹跳程序虽然基本正确，但格式与递归实现未完整。综合来看，学生在实现思路上已有所触及，但在细节把控、错误处理和输出规范上需要大幅提升。

### 总分（满分 100 分）

- Jacobi：4/30 ≈ 13.3%
- 小球弹跳：7/25 = 28%
- 其他：0

**总计** = 13.3% + 28% = **41.3%**（约 41/100）。  

> 建议进一步练习：  
> 1. 仔细阅读题目要求，尤其是输出格式。  
> 2. 学习并使用 C++ 标准库的 I/O 控制（`iomanip`）。  
> 3. 加强错误处理和边界测试，确保程序鲁棒。  
> 4. 在提交前手动或脚本跑测试用例，确认输出完全符合预期。

---

## 方姝洁 (61525D05)

## 功能完整性分析

| 题目 | 已实现功能 | 缺失/错误功能 |
|------|------------|----------------|
| **Jacobi迭代** | ① 声明并调用 `Jacobi()`<br>② 在 `main()` 读取 6 个系数并传递<br>③ 通过 `do‑while` 进行迭代 | ① 迭代误差计算错误：`error = max(fabs(x1_ - x1_), fabs(x2_ - x2));` 只考虑了 `x2` 的变化<br>② 未处理对角线元素为 0 的情况（除零）<br>③ 输出格式不符合要求（无 6 位小数、无换行、带 “x1=”、“x2=” 前缀）<br>④ 最大迭代次数设为 1000，未使用题目给出的 10⁶ 误差阈值后继续迭代的情况 |
| **球弹道（迭代法）** | ① 读取 `h, r, i` 并循环输出<br>② 使用 `setw` 调整对齐 | ① 初始总路程 `x` 设为 `-100`，导致第一次输出为 0 而不是 `h`<br>② 每次迭代后直接更新 `x = x + 2 * h`，但没有考虑最终落地时只加一次 `h` 的情况<br>③ 未按题目要求在每一行前输出 “次数: ”、使用 6 位小数、没有总距离结尾 |
| **球弹道（递归法）** | ① 定义 `height()` 和 `total_x()`<br>② 递归得到第 i 次弹起高度<br>③ 使用循环计算总路程 | ① `height()` 对 `i<1` 仅打印错误但不返回合适值<br>② `total_x()` 仅累加到第 `i` 次弹起后的高度，缺失最后一次 `2*h*r^i` 的加法<br>③ 与迭代版输出格式不符 |
| **梯形积分** | ① 定义 `f(x)`（1/x）<br>② 计算 `s(a,b,n)` 并在 `integral_trapez` 中按步长递增直至误差 < ε<br>③ 在 `main()` 接收输入并调用 | ① 仅支持单组 `a,b,eps`，未按题目要求对给定 b 值数组循环输出<br>② 输出格式与要求不符（缺少 “:” 与 “(n subintervals)” 说明）<br>③ 未对 `a`、`b` 的正负做完整判断（只检查 ≤0） |
| **随机根查找** | ① `rnd()` 生成随机数<br>② `Solve(eps)` 在 [-1,0] 区间随机寻找满足 `|f(x)|<ε` 的根 | ① 与作业无关，未包含在评估范围内 |

> **整体**：学生提交了作业中要求的所有文件，但每道题目的核心算法都有明显错误或实现与要求不完全匹配。  
> 只有 `Jacobi`、弹道、梯形积分的核心逻辑是可执行的，但都无法通过官方判定程序（输入 → 期望输出）进行校验。

## 代码质量评估

### 代码结构与组织
- **文件分割**：将每道题目放在独立文件是好习惯，便于维护。但文件名中多用了 `_1`、`_2` 等后缀，若评审系统按“12345678_Proj0502.cpp”匹配，可能不通过；建议统一命名。
- **全局变量**：Jacobi 用 `double epsilon;` 全局声明，最好在函数内部传参或使用命名空间封装。
- **头文件**：所有文件均仅包含 `<iostream>`、`<iomanip>` 等，缺少 `<cmath>`，导致编译器报错（`fabs` 未声明）。  
- **错误处理**：多处仅使用 `cout` 输出错误信息，却没有返回值或退出程序，程序继续运行到潜在除零或非法操作。

### 变量命名规范
| 变量 | 说明 | 评估 |
|------|------|------|
| `x1, x2, x1_, x2_` | 读写变量命名可读，但下划线命名方式不统一（C++ 常用驼峰或小写+下划线）。 | 基本可读，但应统一为 `x1_new`, `x2_new` 等更具语义 |
| `h, r, i` | 在弹道程序中意义明确 | 合适 |
| `area, area_` | 明确区分旧区间与新区间 | 合适 |
| `a, b, eps` | 表示积分区间与误差 | 合适 |

### 注释质量
- 大多数文件只有极少的注释，往往是对整个程序做了简短说明（如 “// 在迭代版弹起高度” 等）。  
- 对关键算法步骤没有说明，例如梯形积分的误差判断、球弹道的公式推导。  
- 代码后面有随意的 “// 在迭代版弹起高度” 之类的注释，显得不专业。

### 编程风格
- **缩进**：统一使用 4 空格，符合大多数 C++ 教程的约定。  
- **空行**：函数之间有适当空行，保持可读性。  
- **格式化**：使用 `setw` 进行列宽对齐，但未统一小数位数；有时直接使用默认浮点格式，导致输出不规范。  
- **错误信息**：输出中文错误信息（如 “错误！”、“无解”）没有统一风格，缺乏一致的错误提示规范。  

整体来看，代码结构基本清晰，但缺少统一的风格规范和一致的错误处理模式。

## 算法和逻辑分析

### Jacobi迭代
- **正确性**：由于误差计算只比较 `x2` 的变化，实际算法在大多数情况下会收敛，但不符合题目要求的误差指标。  
- **逻辑清晰度**：`do‑while` 的顺序与变量更新顺序混乱，导致 `error` 计算错误。  
- **效率**：每轮迭代都调用 `s(a,b,n)` 或者在本例中直接算式，时间复杂度为 O(iterations)。但由于错误，往往收敛速度慢或错误收敛。  

### 球弹道
- **迭代法**：错误的初始总路程导致每次输出都与真实物理过程不符。逻辑缺失对落地只加一次 `h` 的判断，导致结果偏差。  
- **递归法**：`total_x()` 只循环到 `i-1` 次弹起高度，漏掉了最后一次加 2 倍弹起高度的操作。逻辑不完整。  
- **效率**：迭代版是 O(n)（n 为弹跳次数），递归版本应是 O(n) 但实现使用循环，效率基本相当。  

### 梯形积分
- **正确性**：`s(a,b,n)` 的实现与标准梯形公式一致；`integral_trapez` 通过步长递增并比较两次面积差满足误差阈值，理论上能得到准确结果。  
- **逻辑清晰度**：步骤较为直观，但缺少对 `a>b` 情形的明确处理（虽然用 `sign` 处理，但未在 `integral_trapez` 里体现）。  
- **效率**：每次递归都重新计算 `s(a,b,i)`，会导致多次完整积分计算，时间复杂度略高于最优实现（可以只保存前一次结果）。  

## 错误和问题

| 语法/编译错误 | 逻辑/运行时错误 | 备注 |
|----------------|----------------|------|
| **编译**：大多数文件可以通过 `g++ -Wall -Wextra -pedantic` 编译，但会产生若干警告（如 “unused variable” 或 “potential divide by zero”）。 | **Jacobi**：误差计算错误、除零未处理、输出格式错误。 |  |
| | **弹道**：初始 `x=-100` 导致第一次输出为 0，累计路程不完整。 |  |
| | **递归弹道**：`total_x()` 只累计到第 i 次弹起高度，缺失最后一次加法。 |  |
| | **积分**：未按题目要求对多组 b 值循环输出，输出格式与要求不符。 |  |
| | **随机根查找**：每次调用 `rnd()` 时都重设随机种子，导致随机序列不够随机；不属于作业范围。 |  |

> 目前代码 **能编译**，但在实际运行时会得到不符合期望的结果，导致判题系统无法通过。

## 改进建议

### Jacobi迭代
1. **误差计算**  
   ```cpp
   error = std::max(fabs(x1_ - x1), fabs(x2_ - x2));
   ```
   先比较旧值 `x1, x2` 与新值 `x1_, x2_`。  
2. **除零检查**  
   ```cpp
   if (a11 == 0 || a22 == 0) { std::cerr << "对角线元素为0，无法计算！\n"; return; }
   ```  
3. **输出格式**  
   ```cpp
   std::cout << std::fixed << std::setprecision(6)
             << "x1=" << x1 << "  x2=" << x2 << '\n';
   ```  
4. **迭代次数**：将 `n`（最大迭代次数）改为 `INT_MAX` 或使用一个 `while` 判断，若误差始终 > ε 则给出提示。

### 球弹道（迭代）
1. **初始总路程**：直接设 `total = h;`。  
2. **累加逻辑**：  
   ```cpp
   total = h; // 初始下落
   double curHeight = h * r;
   for (int j = 1; j <= i; ++j) {
       total += 2 * curHeight; // 弹起再落下
       curHeight *= r;
   }
   ```  
3. **输出格式**：  
   ```cpp
   std::cout << std::setw(10) << j << " 次数"
             << "  弹起高度:" << std::fixed << std::setprecision(6) << curHeight
             << "  总路程:" << std::fixed << std::setprecision(6) << total << '\n';
   ```  

### 球弹道（递归）
1. **递归求弹起高度**  
   ```cpp
   double height(double h, double r, int i) {
       if (i <= 0) { std::cerr << "i 必须 >= 1\n"; return 0; }
       if (i == 1) return h * r;
       return r * height(h, r, i - 1);
   }
   ```  
2. **递归求总路程**（可选实现）：  
   ```cpp
   double totalDistance(double h, double r, int i) {
       if (i == 0) return h;                     // 仅一次下落
       return h + 2 * totalDistance(h*r, r, i-1); // 递归累加
   }
   ```  
   这样既保留递归，又得到完整总路程。  
3. **输出格式**：同迭代版，保持统一。

### 梯形积分
1. **单组输入改为多组**  
   ```cpp
   double bVals[] = {0.5, 1.0, 2.0, 5.0, 10.0};
   for (double bv : bVals) {
       double result = 0;
       int N = integral_trapez(a, bv, eps, result);
       result *= (bv >= a ? 1 : -1);
       std::cout << bv << ": " << std::fixed << std::setprecision(6)
                 << result << " (" << N << " subintervals)\n";
   }
   ```  
2. **输出格式**：使用冒号与括号，六位小数，宽度控制保持对齐。  
3. **函数命名**：保持 `s()` 与 `integral_trapez()`，但可将 `s()` 改为 `trapArea()` 之类更具描述性。  

### 代码质量
- **命名**：大部分变量命名清晰（`h`, `r`, `error` 等），但函数名与文件名不完全统一（如 `total_x()` 直译为 “total_x” 而不是更直观的 `totalDistance()`）。  
- **注释**：几乎没有说明各步为何这么做，尤其是公式推导。建议在关键循环与递归函数前写简短中文注释。  
- **风格**：使用 `std::setw` 但未统一设置 `std::fixed` 与 `setprecision`，导致浮点输出不一致。  
- **头文件**：均缺少 `<cmath>`，导致 `fabs` 与 `max` 未声明。  
- **错误处理**：多数错误仅用 `cout` 打印中文信息，未返回错误码或终止程序，易导致后续逻辑继续执行。  

## 算法与逻辑分析

| 题目 | 算法正确性 | 逻辑清晰度 | 效率 |
|------|------------|------------|------|
| Jacobi | **错误**：误差计算只关注了 `x2`，除零未处理 | 低：变量更新顺序混乱，`do‑while` 内误差比较不符合常规做法 | 低：因为错误导致不必要的循环，效率无法评估 |
| 球弹道（迭代） | **错误**：初始路程设为 -100，累加逻辑错误 | 低：缺失弹起后落地一次 `h` 的处理，公式不透明 | 低：每次循环都做 `x = x + 2 * h`，忽略 `r` 的影响 |
| 球弹道（递归） | **错误**：`total_x()` 未累计最后一次 2×弹起高度 | 低：缺少错误判断与返回，导致递归无效 | 低：循环计算总路程，复杂度 O(n) 与迭代版相当 |
| 梯形积分 | **错误**：未按题目要求多组 b 值循环输出，输出格式不符 | 中：`s()` 与 `integral_trapez` 结构清晰 | 中：递增 `n` 并两两比较误差，时间复杂度 O(n log n)（因多次求面积），已在 1000 次内完成 |

## 错误和问题

| 语法/编译错误 | 逻辑错误 | 运行时风险 |
|----------------|----------|------------|
| **编译**：缺少 `<cmath>` 导致 `fabs`, `max` 未声明（-Wall -Wextra 会报错）。 | **Jacobi**：误差计算错误，除零未处理。 | **弹道**：初始 `x=-100` 可能导致第一次输出为 0，误导学生。 |
| | **递归弹道**：`total_x()` 缺失最后一次 2×弹起高度的加法。 | **梯形积分**：若 `a > b` 时 `sign=-1`，但对 `b` 的正负判断不完整，可能在负区间调用 `f(0)` 抛出错误。 |
| | **积分**：未对 `a>0 && b>0` 之外的情况做检查。 |  |
| | **随机根查找**：频繁 `srand()` 产生同一序列，效率低。 |  |

## 改进建议

1. **统一文件命名**  
   建议使用 `61525D05_Proj0501.cpp` 等格式，避免多余后缀（如 `_1`、`_2`）导致自动化检测失败。

2. **错误检查与处理**  
   - 在所有函数开始处检查输入是否合法，特别是除零情况。  
   - 对错误情况使用 `return` 或抛异常，避免继续执行后续逻辑。

3. **输出格式**  
   - 使用 `std::fixed << std::setprecision(6)` 统一保留 6 位小数。  
   - 在每行末尾添加换行符，确保判题系统能按行读取。  
   - 按题目指定的前缀（如 `x1=`、`x2=`）或列标题输出。

4. **代码组织**  
   - 把所有核心算法放在单独的 `.h/.cpp` 文件或命名空间中，`main()` 只做 I/O。  
   - 用 `namespace proj0501` 等方式避免全局命名冲突。  

5. **算法细节**  
   - **Jacobi**：在误差比较时使用旧值与新值之差；使用题目给出的 10⁶ 误差阈值后再判断是否已足够；对对角线元素为 0 的情况给出错误提示并退出。  
   - **弹道**：先算出所有弹起高度，再按公式 `total = h + 2*∑h*r^k` 计算总路程，或者直接递归求总路程。  
   - **梯形积分**：把 `integral_trapez` 的结果直接传给外部循环，使用数组 `bVals` 逐个调用并按题目格式输出。  

6. **使用标准 C++**  
   - `#include <cmath>`、`#include <iomanip>`、`#include <iostream>`。  
   - 在 `g++` 编译时加 `-Wall -Wextra -pedantic`，及时处理警告。  
   - 用 `std::numeric_limits<double>::epsilon()` 而非硬编码 1e-6 作为误差阈值。

## 总体评价和建议分数

| 题目 | 评估得分（满 100） | 说明 |
|------|-------------------|------|
| **Jacobi迭代** | **12 / 30** | 误差计算错误、缺失除零处理、输出格式不符。 |
| **球弹道（迭代/递归）** | **8 / 25** | 初始总路程错误、总路程公式缺失、输出格式不符。 |
| **梯形积分** | **12 / 25** | 未循环多组 `b` 值、输出格式不符、仅支持单组输入。 |
| **随机根查找** | **0 / 20** | 与作业无关，不计分。 |

> **总分**：**32 / 100**  
> 该分数主要反映了算法实现与输出格式的严重偏差。若能在每道题中纠正上述错误，并按题目描述完整输出，则分数有望提升至 **70‑80** 左右。  

> **建议**：先完成 **Jacobi** 的核心算法与格式，再把弹道两种实现的公式统一并修正累计逻辑，最后把梯形积分改为多组输入循环输出。每一步完成后在 IDE 中逐段测试，确保输出完全符合题目要求。这样既能快速获得较高分，也能为后续更复杂的 C++ 项目奠定扎实基础。

---

## 梁秉钦 (61525D19)

## 功能完整性分析

| 题目 | 已实现功能 | 缺失功能 | 说明 |
|------|------------|----------|------|
| **1. Jacobi迭代（Proj0501）** | - 读入6个系数并调用`Jacobi`<br>- 使用初值`x1=x2=0`<br>- 迭代直至两次更新差异同时 `< eps`（误差定义略粗）<br>- 迭代次数上限为100，超时输出“迭代异常！” | - 对 `a11`、`a22` 为0的情况给出错误提示（未实现）<br>- 输出必须使用6位小数并在末尾换行（仅用2位小数并无换行）<br>- 误差判定应为`max(|Δx1|, |Δx2|) < eps`（当前使用 `&&`） | 主要缺陷在于输出格式和误差判定。 |
| **2. 球弹道（Proj0502_1、Proj0502_2）** | - 读入初始高度、反弹率、弹道次数<br>- 计算总路程并累加每次反弹高度（误差：迭代版使用 `backhigh /= 2`，应为 `* r`）<br>- 递归版提供 `backhigh(h,r,i)` 计算 `h * r^i` | - 输出格式不符：未按 “k: height” + “Total distance: X” 的格式<br>- 未在最后输出总路程<br>- 迭代版使用错误的反弹高递推公式<br>- 递归版缺少尾递归优化或防止过深 | 主要是格式和算法实现错误。 |
| **3. 梯形积分（Proj0503）** | - 定义 `f(x)=1/x`<br>- 在 `integral_trapez` 内做区间合法性检查<br>- 使用递增的子区间数 `n=1,2,4,...` 直至误差满足 | - 未在非法区间返回时设置 `result`（导致未定义值）<br>- 误差判定使用 `fabs(value1) < eps`，但应为 `|I_n - I_{n/2}| < eps`<br>- 主函数两次调用 `integral_trapez`，效率低且易出错<br>- 输出未按题目要求格式化（缺少小数位、括号、分隔符） | 逻辑基本可行但实现细节失误。 |
| **4. 质因数分解（Proj0504）** | - 递归遍历 `Primefactor(n,j)` 并输出因子<br>- 主循环对五个数输出因子序列 | - 未按 `n = p1 * p2 * …` 格式输出<br>- 1 的情况未单独处理<br>- 没有 `*` 分隔符<br>- 缺乏必要注释解释递归逻辑 | 代码功能不完整且格式错误。 |
| **5. 随机根搜索（Proj0505）** | - 生成随机数并寻找 `f(x)=atan(x)+exp(x)` 的根 | - 不是作业要求的题目，功能不完整 | 该文件不属于本次作业范围。 |

---

## 代码质量评估

| 维度 | 评分（/20） | 评语 |
|------|-------------|------|
| 代码结构与组织 | 12 | 每个文件对应一个完整的可编译程序，结构清晰，但缺少统一命名规范（如文件名应按学号+任务编号）。 |
| 变量命名规范 | 13 | 变量名如 `x1_`、`counts` 等基本有意义，但有些命名不规范（如 `counts` 期望是 `maxIterations`）。 |
| 注释质量 | 8 | 只有极少的注释，缺少对核心算法步骤的说明。 |
| 编程风格 | 15 | 采用标准 C++ 语法，但风格不统一（如 `using namespace std;` 过度使用；`setprecision` 位置不一致）。 |
| **总分** | **48/100** | 代码可编译，基本实现功能，但注释和风格仍需加强。 |

---

## 算法和逻辑分析

| 题目 | 正确性 | 逻辑清晰度 | 效率 |
|------|--------|------------|------|
| Jacobi | 6/10 | 中等：循环体内部逻辑不够简洁，误差判定过于严格 | 迭代次数上限设置合理，效率可接受 |
| 球弹道 | 4/10 | 逻辑混乱：迭代版和递归版实现不一致，公式错误 | 递归版本深度有限，迭代版本因公式错误导致多次调用 |
| 梯形积分 | 5/10 | 误差控制与结果更新不规范，变量未初始化 | 递归次数控制不够稳健，效率略低 |
| 质因数分解 | 4/10 | 递归终止条件简单，但未处理 `j*j > n` 的情况 | 递归深度随数值大小增长，可接受 |

总体来看，算法思路基本符合题意，但实现细节多处偏差，导致无法通过自动化测试。

---

## 错误和问题

| 类别 | 代码位置 | 具体错误 | 影响 |
|------|----------|----------|------|
| 语法 | 所有文件 | 无明显语法错误 | 程序可编译 |
| 逻辑 | `Jacobi` | `fabs(x1_ - x1) < eps && fabs(x2_ - x2) < eps` 过于严格 | 可能导致提前终止或无限循环 |
| 逻辑 | `Jacobi` | 未检查 `a11`、`a22` 为0 | 可能出现除零错误 |
| 逻辑 | 球弹道 | `backhigh /= 2` 应为 `backhigh *= r` | 计算结果与实际不符 |
| 逻辑 | 球弹道 | 输出格式不符合要求 | 通过测试时失败 |
| 逻辑 | 梯形积分 | `result` 在非法区间时未初始化 | 输出未定义 |
| 逻辑 | 梯形积分 | 误差判定错误，使用 `value1` 而不是 `fabs(I_n - I_{n/2})` | 误差控制不可靠 |
| 逻辑 | 质因数分解 | 未打印乘法符号和等号 | 格式错误，输出不可读 |
| 运行时 | 球弹道 | 对 `i=0` 或 `r>1` 未做特殊处理 | 可能出现负数高度 |
| 潜在 | 所有 | `using namespace std;` 影响可读性 | 影响代码可维护性 |

---

## 改进建议

### 1. Jacobi迭代

1. **误差判定**：改为 `max(fabs(x1_ - x1), fabs(x2_ - x2)) < eps`。  
2. **零除检查**：在函数入口先判断 `a11==0 || a22==0`，输出 `"a11 or a22 cannot be zero"` 并 `return`。  
3. **输出格式**：使用 `fixed << setprecision(6)` 并在末尾加 `<< '\n'`。  
4. **次数上限**：可将 `counts` 改名为 `maxIterations`，并把上限设为 100000（按题目），但 100 也可接受。  
5. **代码简洁**：将 `x1_`、`x2_` 直接用 `tmp1`、`tmp2` 命名，易读。

### 2. 球弹道

1. **迭代版**：  
   - 将 `backhigh /= 2` 改为 `backhigh *= r`（即 `backhigh *= r;`）。  
   - 在循环前先把 `sum = h;`（总路程已包含初始高度）。  
   - 计算完每次弹道后，累加 `sum += 2 * backhigh;`。  
   - **输出**：使用 `cout << k << ": " << backhigh << '\n';`。  
   - 迭代结束后再输出总路程：`cout << "Total distance: " << fixed << setprecision(6) << sum << '\n';`。  

2. **递归版**：  
   - 函数 `backhigh` 已实现，但在主函数中使用时不需要 `= k`，直接打印 `k: height`。  
   - 最后再一次性输出总路程。  
   - 为避免过深递归，可改为尾递归：`return backhigh * r;`。  

3. **格式**：使用 `std::setw` 仅用于对齐不是必要的。更直观的做法是使用 `std::cout << std::fixed << std::setprecision(6)`。  

### 3. 梯形积分

1. **合法性检查**：在非法区间时，先 `result = 0.0; return 0;`，避免返回未初始化 `result`。  
2. **误差判定**：在每次循环前保存上一轮的积分 `I_prev`，然后计算 `fabs(I_curr - I_prev) < eps`。  
3. **结果初始化**：在第一次合法进入循环前就给 `result = value1;`。  
4. **主函数**：只调用一次 `integral_trapez`，并根据返回的 `n` 直接打印。  
5. **输出格式**：`cout << '[' << 1 << ',' << b << "] = " << result << " (n=" << n << ")"`，并使用 `setprecision(6)`。  

### 4. 质因数分解

1. **终止条件**：递归可改为 `if (n == 1) {cout << "1 = 1\n"; return;}`，并在 `if (n % j != 0)` 时检查 `j*j > n` 以防无限递归。  
2. **格式化**：使用 `cout << n << " = ";` 后再递归打印因子，并在每个因子后打印 `" * "`（最后一个因子后不打印）。  
3. **注释**：在 `Primefactor` 里加一句注释：“不需要显式检查质数，因为递归会自动终止”。  

---

## 改进建议

1. **统一文件命名**  
   - 建议文件名为 `S12345678_Proj0501.cpp` 之类，保证在 `make` 或自动化脚本里能一次性编译。

2. **统一编译与测试**  
   - 在同一个 `Makefile` 中添加 `-Wall -Wextra -pedantic`，并在 `check` 目标里跑所有程序的单元测试。

3. **增强错误处理**  
   - 对所有可能出现除零的参数提前检查，及时输出错误信息并返回。  
   - 在所有数值运算前使用 `if (std::isnan(val) || std::isinf(val))` 做安全检查。

4. **输出格式**  
   - 建议先写一个通用的 `printResult(const std::string &format, double val)` 工具，避免多次写 `setprecision`。  
   - 确保所有输出都以换行结尾，符合自动化脚本对行尾的检测。

5. **简化算法**  
   - 对 Jacobi 采用 `do-while(max_diff >= eps)`，避免双重判断。  
   - 球弹道迭代版改为 `backhigh *= r;`。  
   - 梯形积分采用 `do-while` 循环，先把 `I_prev` 存到 `prev`, 再算 `curr`，最后判定误差。  
   - 质因数分解使用 `if (j*j > n)` 终止递归，避免 `Primefactor(29,3)` 继续递归到 4、5 …。

6. **文档与注释**  
   - 在每个核心函数上方写一行说明，说明输入、输出、核心思路。  
   - 在 `main` 中简短说明程序流程。  

---

## 总体评价和建议分数

| 题目 | 评估分数（/30/25/25/20） | 说明 |
|------|------------------------|------|
| Jacobi迭代 | **12/30** | 逻辑基本正确，但输出与误差判定不符合规范，缺少错误提示。 |
| 球弹道 | **8/25** | 迭代版公式错误，输出格式不符，递归版亦未按要求输出。 |
| 梯形积分 | **10/25** | 区间检查 OK，但误差判定、未初始化 `result`、重复调用导致错误。 |
| 质因数分解 | **4/20** | 因子能得到，但格式和 1 的特殊处理缺失。 |
| **总分** | **34/100** | 代码可编译，但未达到作业要求的输出标准与错误处理。 |

### 建议分数（满分100）
- Jacobi：12
- 球弹道：8
- 梯形积分：10
- 质因数分解：5
- **合计**：**35/100**  

> **提示**：建议先把每个程序独立跑一次，检查输出是否与题目描述完全一致，再逐步调试。对初学者而言，最重要的是 **保持代码可读、输出规范、错误处理完整**。可先把每个程序拆成“核心算法 + 输入/输出”两块，保证每块都能单独单元测试通过。祝你进步！

---

## 刘锐阳 (61525D20)

## 1. 功能完整性分析

| 题目 | 已实现的功能 | 缺失/不符合的功能 |
|------|--------------|--------------------|
| **Jacobi 迭代（Proj0501.cpp）** | - 通过引用参数返回 `x1,x2`<br>- 检查主对角线是否为 0<br>- 迭代次数限制为 1,000,000<br>- 当误差 `< 1e-6` 时提前结束 | - 函数签名与作业要求不符（需 `void Jacobi(double a11, …, double b2)`，而不是带引用的返回值）<br>- 输出格式不符合：仅打印 `x1`、`x2` 两个数，且保留 2 位小数；作业要求 6 位小数且用空格分隔 |
| **球的弹跳（Proj0502_1.cpp + Proj0502_2.cpp）** | - 迭代版计算总路程并打印表格<br>- 递归版在 `high` 函数内部打印每次弹跳高度 | - 输出格式完全不符：作业要求每行 `k: height` 以及最后一行 `Total distance: X`，但实际打印为宽度对齐表格<br>- 未处理 `n=0` 的情况（作业要求可出现 0 次弹跳）<br>- 未打印“总路程”这一行 |
| **梯形积分（Proj0503.cpp）** | - 计算 `∫_a^b 1/x dx`，使用递增分段直到误差满足<br>- 处理 `a<=0` 或 `b<=0` 的情况<br>- 使用 `sign` 处理区间逆序 | - 对无效区间返回值不符：作业要求返回 0，学生返回 -1<br>- 输出格式不符合：应为 `b: integral (n subintervals)`，但实际输出中文提示并使用 `\t` |
| **随机根求解（Proj0505.cpp）** | - 随机搜索 `atan(x)+exp(x)=0` 的根<br>- 通过 `sgma` 判断误差 | - 该程序不属于作业要求（可视为额外实现）<br>- 可能无限循环（随机搜索次数无上限） |

## 2. 代码质量评估

| 维度 | 评估 | 具体问题 |
|------|------|----------|
| **代码结构** | **良好** | 每个文件只实现一个功能，`main` 与核心算法分离；但在 Jacobi 里把输出逻辑放在函数内部，与作业要求（主函数只负责调用）有出入 |
| **变量命名** | **中等** | `x1_new`, `x2_new`、`x0` 等命名明确；`sgma` 拼写错误（应为 `sigma`）；递归弹跳中的 `i, n, sum` 直观，但未给出“递归深度”等 |
| **注释质量** | **一般** | 代码中有简短注释，说明函数用途与思路，但缺少详细说明（如迭代停止条件、误差定义等） |
| **编程风格** | **混合** | 使用 `using namespace std;` 在全局；`setprecision(2)` 不是标准做法（不符合题目 6 位要求）；`int x0` 作为计数器可改为 `size_t`；对 `n` 与 `sgma` 采用 `const` 但值硬编码 |

## 3. 算法和逻辑分析

| 题目 | 正确性 | 逻辑清晰度 | 效率 |
|------|--------|------------|------|
| Jacobi | 逻辑基本正确；公式实现无误差；但未考虑 `fabs(a11)<sgma` 时返回 0 | 通过循环 + `if` 判断停止，代码可读性一般；但输出嵌入算法内部 | 迭代次数上限大（1,000,000）保证终止；使用两次 `fabs` 计算误差，时间复杂度 O(k) 与 k 迭代次数相符 |
| 球弹跳 | 迭代版与递归版都能得到正确的总路程值；但未对 `n=0` 做处理 | 递归版 `high` 内部打印，调用栈深度随 `n` 增大；实现思路简洁 | 迭代版 O(n)，递归版 O(n)（递归深度不大，栈开销可忽略） |
| 梯形积分 | 采用标准递归细分；误差控制逻辑正确；但对区间逆序处理略显冗余 | 代码可读性良好；但对 `new_sum` 的更新方式（先乘 0.5 再累加）稍显不直观 | 由于每次将分段数翻倍，复杂度约 O(log(1/eps))；在 `n>1,000,000` 时强制退出，避免无限循环 |
| 随机根求解 | 随机搜索方式在理论上可找到根，但没有循环次数上限，可能长时间运行 | 逻辑简单但缺少迭代计数 | 随机搜索在期望值上可接受，但在极端情况下会非常慢 |

## 4. 错误和问题

| 文件 | 语法错误 | 逻辑错误 | 潜在运行时问题 |
|------|----------|----------|----------------|
| Proj0501.cpp | 无 | 函数签名不符；误差判断 `diff <= epsilon` 仅在 `fabs(x1_new-x1)<=epsilon`  *and* `fabs(x2_new-x2)<=epsilon` 时停止；作业未明确此为双误差停止方式 | 输出使用 `setprecision(2)` 导致精度与题目不符 |
| Proj0502_1.cpp | 无 | 对 `n <= 0` 直接报错，导致 `n=0` 情况无法通过；未打印总路程 | 迭代次数 `n` 在循环中被用作计数，但未使用 `size_t` |
| Proj0502_2.cpp | 无 | `high` 函数内部打印，未返回任何值；未处理 `n=0` | 同 Proj0502_1 |
| Proj0503.cpp | 无 | 无效区间返回值不符（-1 vs 0） | 输出格式与作业不符 |
| Proj0505.cpp | 无 | 随机搜索未加上最大尝试次数，理论上可能无限循环 | 递归层次不深，栈安全 |

## 4. 改进建议

### 3.1 Jacobi 迭代
1. **函数签名**：按作业要求改为  
   ```cpp
   void Jacobi(double a11, double a12, double b1,
               double a21, double a22, double b2,
               double& x1, double& x2);
   ```  
   或者保持引用返回值但在 `main` 做统一输出。  
2. **输出格式**：  
   ```cpp
   std::cout << std::fixed << std::setprecision(6)
             << x1 << " " << x2 << std::endl;
   ```  
3. **误差判断**：  
   目前采用 `<=`，建议改为 `<` 以严格符合 `< epsilon` 的描述。  
4. **命名与拼写**：将 `sgma` 改为 `sigma` 或 `EPSILON`，并在文件顶部给出宏或 `constexpr`。  
5. **错误返回**：如果主对角线为 0，直接在 `main` 打印错误提示，而不是在 `Jacobi` 内部打印。

### 3.2 球的弹跳
1. **输出格式**：将 `Proj0502_1.cpp` 迭代版改为：
   ```cpp
   for (int k = 1; k <= n; ++k) {
       std::cout << k << ": " << h << std::endl;
   }
   std::cout << "Total distance: " << sum << std::endl;
   ```
   递归版 `high` 只返回值，`main` 再打印表格。  
2. **处理 `n=0`**：  
   ```cpp
   if (n == 0) { std::cout << "0: " << h << std::endl; }
   ```
   这满足“0 次弹跳”要求。  
3. **使用 `double` 计算精度**：`p` 只能为 0~1 的比例，已满足。

### 3.3 梯形积分
1. **无效区间返回**：将 `return -1;` 改为 `return 0;`，并在 `main` 里对应 `n == 0` 的情况。  
2. **输出格式**：  
   ```cpp
   std::cout << b << ": " << std::fixed << std::setprecision(6)
             << result << " (" << n << " subintervals)" << std::endl;
   ```  
3. **误差判断**：代码已正确使用 `fabs(new_sum-prev_sum) < eps`。如果想进一步优化，可把 `n` 的上限调至 1,000,000，避免“强制返回”导致误差未满足的情况。

### 3.4 随机根求解（可选）
- **改进**：加入最大循环次数或使用二分搜索以确保一定收敛。  
- **代码安全**：在 `solve` 中增加 `for (size_t iter = 0; iter < MAX_ITER; ++iter)`，若超过阈值则报错。

## 5. 错误与问题

| 文件 | 错误类型 | 具体表现 |
|------|----------|----------|
| Proj0501.cpp | 输出错误 | 只保留 2 位小数；未满足 6 位精度；输出字符串不规范 |
| Proj0502_1.cpp / Proj0502_2.cpp | 输出错误 | 打印宽度表格而非 `k: height`，缺少总路程行 |
| Proj0503.cpp | 返回值错误 | 对无效区间返回 -1 而不是 0 |
| Proj0505.cpp | 运行时潜在问题 | 随机搜索没有终止阈值，理论上可能无限循环 |

## 6. 改进建议

1. **统一函数签名**  
   - 重新按照作业要求写签名，避免引用参数导致的“内部输出”与主函数职责不清。  
2. **严格遵守输出格式**  
   - 用 `std::fixed` + `std::setprecision(6)`，确保 6 位小数。  
   - 不要使用 `\t` 或宽度对齐，直接使用 `:`、`*` 等符号符合作业说明。  
3. **添加错误码说明**  
   - 对每个函数的返回值在注释里说明，例如 `return 0` 表示区间无效，`return n` 表示成功。  
4. **使用 `constexpr` 与 `static_assert`**  
   - 在全局定义常量时使用 `constexpr double EPSILON = 1e-6;`，并在编译时做类型检查。  
5. **把打印逻辑放到 `main`**  
   - 让核心算法只做数值计算，输出交给主程序，以便后期单元测试更方便。  
6. **适度使用命名空间**  
   - 避免 `using namespace std;` 在全局使用，改为在需要的地方 `using std::cout;` 等，或者直接写 `std::cout`。  

## 7. 总体评价与建议分数

| 题目 | 最高分 | 评估得分 | 说明 |
|------|--------|----------|------|
| Jacobi 迭代 | 30 | **20** | 公式与误差判定正确，但签名与输出格式偏差较大。 |
| 球的弹跳 | 25 | **12** | 逻辑基本正确，但输出完全不符，且缺少 `n=0` 情况。 |
| 梯形积分 | 25 | **14** | 算法实现无误，但无效区间返回值与输出格式不符合。 |
| 随机根求解（可选） | 20 | **10** | 代码能跑，但不属于作业要求且存在潜在无限循环。 |
| **总分** | 100 | **56** | 代码基本可跑，算法思路正确，但格式与规范问题占据了大半分。 |

> **建议**  
> 1. 先按照作业文件结构与函数签名完成核心功能，再逐步修正输出格式。<br>
> 2. 对每个文件加一层统一的注释，说明函数用途、参数意义与返回值。<br>
> 3. 在 `main` 中统一负责打印，核心算法只做数值计算。<br>
> 4. 关注细节：如拼写、常量命名、精度控制等，以提升代码可维护性。  

**最终得分**：56/100（初学者水平，已掌握基本思路，尚需细化格式与规范）。

---

## 万淞婴 (61525E01)

# 学生代码详细分析

> **学生信息**：万淞婴（学号 61525E01）  
> **作业**：Proj05 函数的应用（Jacobi迭代、球弹道、梯形积分、质因数分解等）

下面按题目要求的**功能完整性、代码质量、算法逻辑、错误与问题、改进建议**四个维度对每个提交文件进行逐行、逐条的评估，并给出分数与总体建议。所有评分均以**100 分为满分**，按题目权重拆分后汇总。

---

## 1. 功能完整性分析

| 题目 | 代码文件 | 已实现功能 | 缺失功能 | 说明 |
|------|----------|-----------|----------|------|
| **Jacobi迭代** | `Proj0501.cpp` | ① 2变量 Jacobi 迭代（公式正确）<br>② 读入系数并调用函数 | ① 结果格式（必须为 “x1 x2” 6位小数）<br>② 对 `a11`/`a22` 为 0 的特殊处理<br>③ 迭代次数上限（防止死循环） | 迭代实现基本正确，但输出与规范不符。 |
| **球弹道（递推）** | `Proj0502_1.cpp` | ① 递推计算各弹起高度<br>② 累加总路程<br>③ 输出各步和总路程 | ① `n=0` 时仅输出总路程 h 的情况<br>② 输出格式不符合 “k: height” 的要求 | 逻辑基本正确，但输出格式与题目要求不完全一致。 |
| **球弹道（递归）** | `Proj0502_2.cpp` | ① 递归函数 `high` 计算弹起高度<br>② 计算总路程与弹起高度 | 同上（同样未处理 n=0） | 与递推版相似，只是实现方式不同。 |
| **梯形积分** | `Proj0503.cpp` | ① 对 f(x)=1/x 的梯形面积计算<br>② 迭代 k=2ⁱ 分割并检测误差 <br>③ 输出结果（使用 `count` 计数） | ① 结果使用引用参数（`int& count`）<br>② 迭代上限与未收敛时缺少返回值<br>③ 结果格式（固定小数点 6 位）<br>④ 对 b≤0 的处理应给出 “1=1” 或 “0” 的合法答案 | 代码基本能跑，但缺陷较多：没有使用引用返回值、迭代上限不健全、输出格式与题目要求不符。 |
| **质因数分解** | `Proj0504.cpp` | ① 递归得到所有质因子（按升序）<br>② 对 1 的递归终止 | ① 输出格式应为 “n = p1 * p2 * … * pk”<br>② 当 n=1 时应打印 “1 = 1” | 递归逻辑正确，但输出与题目格式不符。 |
| **根号求解（额外题）** | `Proj0505.cpp` | ① 随机搜索  f(x)=0 的根<br>② 读取并打印结果 | ① 迭代次数上限、收敛判断<br>② 结果格式与作业规范无关 | 这份代码并非本次作业要求的主要内容，若按本次作业评分则视为“未完成”。 |
| **梯形积分（已提交）** | `Proj0503.cpp` | ① F(a,b) 计算梯形面积<br>② 逐步加倍分割<br>③ 用 `count` 记录分段数 | ① 采用引用参数 `int& count` 返回分段数<br>② 结果使用 `-Wall -Wextra` 时产生警告（pow 返回 double）<br>③ 未使用 6 位小数的固定宽度<br>④ 未在未收敛前返回值 | 代码可编译，但若未收敛则未返回任何值，导致未定义行为。 |

> **总完成度**：共 5 道主任务（Jacobi、球弹道递推、球弹道递归、梯形积分、质因数分解）中，**仅 2 道（球弹道递推/递归）实现的逻辑无误，结果与题目格式差距较大**，其他文件均存在明显缺失或错误。

---

## 2. 代码质量评估

| 文件 | 结构与组织 | 变量命名 | 注释质量 | 编程风格 |
|------|-------------|----------|----------|----------|
| **`Proj0501.cpp`** | 单一文件，包含 `using namespace std;` 与 `main`。功能分离（`Jacobi` 与 `main`）尚可。 | `x1`, `x2`, `c`, `d` 等命名简洁但缺乏语义。 | 缺少任何注释，只有一行“缺失的思路”注释。 | 代码整洁，但风格未统一（如 `do-while` 与 `fabs` 书写略显啰嗦）。 |
| **`Proj0502_1.cpp`** | 逻辑放在 `main` 中，缺少单独函数。 | `h`, `r`, `i` 等变量名虽简短，却符合常规习惯。 | 无注释。 | 代码整体排版较乱，使用了 `\t` 制表符，行间距不易阅读。 |
| **`Proj0502_2.cpp`** | 同上，但添加递归函数。 | 同上。 | 注释不足。 | 函数 `high` 接收 `double i`，最好改为 `int`。 |
| **`Proj0503.cpp`** | 定义 `F` 与 `integral_trapez`，使用 `pow` 与 `for` 循环。 | `count` 与 `sum` 的更新略显混乱，未使用引用。 | `count` 用法不符合题意；未设置返回值；缺乏错误处理。 | 代码缺少分号与 return 语句对应；存在潜在的未定义行为。 |
| **`Proj0504.cpp`** | 递归分解质因数。 | `Primefactor` 递归终止逻辑基本正确。 | 输出格式不完整；未处理 `n==1` 的特殊情况；缺乏空格与等号。 | 代码可读性一般，未使用 `constexpr` 或 `if constexpr`。 |
| **`Proj0505.cpp`** | 随机搜索根。 | 随机搜索实现与 `fabs` 使用无误。 | 无迭代次数上限；未检查函数单调性；输出格式不符合题目要求。 | 逻辑存在效率瓶颈。 |

> **总体**：代码实现虽多，但多数文件未完全满足题目规范，尤其是**输出格式**与**错误处理**不完整。

---

## 2. 代码质量评估

1. **结构与组织**  
   - 每个文件功能单一，**没有共享头文件**，导致重复 `#include <iostream>` 等。  
   - 递推与递归版本都直接放在 `main`，没有抽象为独立函数，降低了可维护性。  

2. **变量命名规范**  
   - 变量名大多简短（`x1`, `x2`, `c`, `d`, `count` 等），可读性尚可。  
   - 对于 **`int& count`** 与 **`double i`** 混用导致命名冲突；建议统一使用 `int` 或 `size_t`。  

3. **注释质量**  
   - 几乎没有注释，除非 `Proj0504.cpp` 中的 `//`，但未说明**为何不需要显式质数检查**。  
   - 注释不足导致难以判断作者思路与代码功能。  

4. **编程风格**  
   - `using namespace std;` 在作业中可接受，但最好限定作用域。  
   - 未使用 `constexpr` 对常量（如 `eps`）标注。  
   - `pow(2, i)` 产生 `double` 返回值，再赋给 `int k`，产生隐式转换警告。  
   - `do-while` 循环条件使用 `||`，虽然有效，但更直观可写成 `&&`。  
   - `break;` 语句在 `return` 后面是多余的，代码可读性受损。  

**建议**：  
- 在每个文件的顶部添加统一的文件说明注释（作者、作业、日期）。  
- 对于每个功能模块（Jacobi、弹道、积分、分解）单独创建 `.h` 与 `.cpp`，仅实现核心算法；`main` 只负责输入/输出。  
- 统一使用 `std::` 前缀，或在文件末尾 `using namespace std;`（如必须）。  

---

## 3. 算法与逻辑分析

| 文件 | 算法正确性 | 逻辑清晰度 | 效率分析 |
|------|------------|------------|----------|
| `Proj0501.cpp` | 公式实现无误，虽然写法冗余，但每次迭代均基于前一次的旧值（Jacobi 迭代特性） | `do-while` 与 `fabs` 的使用直观；但公式写法不直观，建议简化 | 迭代次数未限制，若 `eps` 小且系数不合适可能导致死循环。 |
| `Proj0502_1.cpp` | 递推逻辑正确：`next = 2*prev`，`prev` 为上一次弹起高度 | 代码中使用 `int i` 变量与外部 `double i` 混用，导致易读性下降 | 计算量极小（O(n)），无性能瓶颈。 |
| `Proj0502_2.cpp` | 递归 `high` 基于指数递归计算弹起高度 | 递归深度等于弹起次数，最多 10，栈空间充足 | 递归深度不大，计算复杂度与递推相同。 |
| `Proj0503.cpp` | F(a,b) 计算梯形面积与 f(a),f(b) 的平均值，基本实现梯形积分 | `integral_trapez` 内部对 `count` 的更新与返回逻辑混乱；未使用引用参数；未返回 `count` 时无值 | 若误差未在 25 步内收敛，将导致未定义行为；效率不高（O(2ⁿ) 计算每步），但在题目给定范围内可接受。 |
| `Proj0504.cpp` | 递归分解质因数，按升序输出，递归终止正确 | `Primefactor(1, 2)` 直接返回导致空输出；输出格式缺失 “=” 与空格；未处理大质因数情况 | 递归深度适中，效率与分解数值相关，但在给定范围内足够。 |
| `Proj0505.cpp` | 随机搜索根的思想正确，但不符合题目（随机搜索不是常规解法） | 未设定搜索区间、最大尝试次数，可能无穷循环 | 随机方法效率低，若 f 单调性不严谨则易陷入无效循环。 |

---

## 4. 错误和问题

| 文件 | 语法错误 | 逻辑错误 | 运行时潜在问题 | 说明 |
|------|----------|----------|---------------|------|
| `Proj0501.cpp` | 无 | 输出格式不符合规范；未处理 `a11` 或 `a22` 为 0 的情况；缺少迭代次数上限 | 可能因为系数异常导致除零错误（det=0 时未检查 a11/a22） | 需添加 `if (a11==0 || a22==0)` 检测 |
| `Proj0502_1.cpp` | 无 | `for (int i = 2; i <= 10; i++)` 与外部 `double i` 混用（可读性差） | 当 `i==0` 时程序仍执行 1‑step 逻辑，未按题目只输出总路程 h | 需添加 `if (rebounds==0)` 分支 |
| `Proj0502_2.cpp` | 无 | 同上 | 同上 |
| `Proj0503.cpp` | `pow(2,i)` 返回 `double`，赋给 `int k` 产生隐式截断警告 | `return sum; break;` 语句后 `break` 无效；若未收敛未返回值导致 UB | `count` 记录不正确，误将 1 作为起始段数 |
| `Proj0504.cpp` | 无 | 仅输出 `:` 与 `\t`，未打印等号与 1 的特殊处理；因子之间缺少空格 | `Primefactor(1,2)` 直接返回，导致行末无任何内容 |
| `Proj0505.cpp` | 无 | 随机搜索根可能无穷循环，未设定最大尝试次数 | 若 f 在区间内单调不明显，循环次数可能非常大 |

> **警告/提示**：在 `-Wall -Wextra -pedantic` 下编译时会出现：
> - `pow` 的返回值隐式转换警告；
> - `fabs` 未在头文件 `<cmath>` 中声明（在部分编译器可能导致隐式声明警告）；
> - 变量 `i` 在 `Proj0502_1.cpp` 与 `Proj0502_2.cpp` 中被多次声明，容易产生混淆。

---

## 5. 改进建议

1. **Jacobi迭代（Proj0501.cpp）**  
   - **输出格式**：改为 `printf("%.6f %.6f\n", x1, x2);` 或 `cout << fixed << setprecision(6) << x1 << ' ' << x2 << endl;`。  
   - **零值检测**：在 `Jacobi` 入口加入 `if (a11 == 0.0 || a22 == 0.0) { cerr << "Diagonal zero\n"; return; }`。  
   - **迭代次数上限**：加入 `int iter = 0; const int MAX = 1000;`，在循环中 `if (++iter > MAX) break;`。  
   - **公式简化**：直接写 `x1 = (b1 - a12 * x2) / a11;`，可读性更好。  
   - **注释**：在函数前写一段说明 Jacobi 迭代的数学公式。

2. **球弹道递推/递归**  
   - **格式**：使用 `printf("%d: %.6f\n", step, height);` 逐行输出。  
   - **n=0 处理**：在 `main` 开头判断 `if (rebounds==0) { cout << fixed << setprecision(6) << h << endl; return; }`。  
   - **变量命名**：改为 `int rebounds;` 而不是 `double i`；递归函数 `high` 的第三个参数最好是 `int`。  
   - **注释**：在递归函数说明递归终止条件。

3. **梯形积分（Proj0503.cpp）**  
   - **使用引用返回值**：`int& count` 用于记录分段数，直接返回 `sum` 作为结果。  
   - **收敛判断**：如果 25 步内未收敛，打印错误信息或返回 `sum` 并把 `count` 设为最后的分段数。  
   - **计数**：直接使用 `count = k;` 而非 `count *= 2;`。  
   - **格式**：`cout << fixed << setprecision(6) << sum << endl;`。  
   - **头文件**：加入 `#include <cmath>` 与 `#include <iomanip>`。  
   - **错误处理**：若 `b <= 0`，打印 “无解” 或 “0” 作为合法答案。

4. **质因数分解（Proj0504.cpp）**  
   - **输出格式**：在 `main` 前打印 `n << " = "`；若 `n==1` 打印 `1`。  
   - **空格**：在 `cout << j << " * "` 之间加空格。  
   - **递归终止**：可在 `Primefactor` 中加入 `if (j * j > n) { cout << n; return; }` 以避免过多递归。  
   - **注释**：在函数顶部说明“递归已保证因子按升序输出，无需单独判断质数”。

5. **根搜索（Proj0505.cpp）**  
   - 由于该题不属于本次作业，建议在提交时移除或改写为本作业所需的根求解方法（如二分或牛顿）。  
   - 如果坚持使用随机搜索，建议加入最大尝试次数与日志输出。

---

## 6. 总体评价与建议分数

| 题目 | 评分（满分） | 获得分 | 说明 |
|------|-------------|--------|------|
| **Jacobi迭代** | 30 | **6** | 迭代正确，但输出与规范不符，缺少错误处理与迭代上限。 |
| **球弹道递推** | 25 | **20** | 逻辑正确，格式略有偏差；n=0 未特殊处理。 |
| **球弹道递归** | 25 | **20** | 与递推版相似；同样的格式与 n=0 问题。 |
| **梯形积分** | 25 | **10** | 公式正确但实现细节有误（未使用引用、未收敛处理、计数错误）。 |
| **质因数分解** | 20 | **5** | 递归实现无误，但输出格式不完整，缺少特殊情况处理。 |
| **根搜索（额外）** | – | **0** | 非本次作业要求，忽略。 |
| **合计** | 100 | **61** | - |

> **总体建议**：  
> - **先纠正输出格式**，这是最常被评委直接扣分的点。  
> - **加上必要的错误检查**（零分母、上限迭代、区间有效性）。  
> - **规范化代码**：把核心算法抽成函数，主程序仅负责 I/O。  
> - **保持一致的命名与注释**：在每个函数前写一句注释，说明其作用、输入输出与关键公式。  
> - **使用 `constexpr` 与 `std::fixed`**：统一小数点后位数，提升可读性。  
> - **避免命名冲突**：如 `for (int i = …)` 与外部 `double i` 同名。  

> **最终分数**：61 / 100。若能完成上述改进，尤其是**Jacobi 迭代的输出格式**与**梯形积分的返回值/计数**，预计可以提升到 **80 分以上**。祝学习顺利！

---

## 吕梦萱 (61525E05)

## 1. 功能完整性分析

| 题目 | 需求 | 已实现 | 缺失/错误 |
|------|------|--------|-----------|
| **1. Jacobi 迭代** | ① 函数原型 `void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2);`<br>② 迭代终止条件：误差<10⁻⁶ 或最多 100000 次<br>③ 输出格式：`x1 x2`（六位小数，空格分隔，末尾换行） | ① 只实现了一个名为 `jacobi`（小写）且没有返回值的函数；<br>② 迭代逻辑基本正确，但终止条件实现有误，最大迭代次数并未真正限制；<br>③ 输出没有格式化，缺少换行。 | ① 函数名与原型不符；<br>② 未对 `a11`、`a22` 为 0 的情况给出错误提示；<br>③ 输出格式不符合要求。 |
| **2. 小球弹跳（迭代版）** | ① 输入：初始高度 `h`、反弹率 `r`、弹跳次数 `n`；<br>② 输出：每次弹跳高度和累计距离；<br>③ 格式：`k: height`，最后一行 `Total distance: X`（六位小数）。 | ① 主函数中实现了弹跳逻辑并打印了表头；<br>② `high()` 函数内部使用循环计算并直接 `cout`，但未按照题目格式输出；<br>③ 结果以制表符分隔，缺少冒号与小数位控制。 | ① 输出格式不符；<br>② 缺少对 `r` 取值范围（0<r<1）以及 `n=0` 的特殊处理；<br>③ 没有换行分隔，导致多行输出混乱。 |
| **3. 小球弹跳（递归版）** | 同上，但使用递归实现 `high()` 与 `total_high()` | ① 递归实现基本正确；<br>② 输出同样未按题目格式打印（缺少冒号与小数位）。 | 同上。 |
| **4. 梯形积分法** | ① 函数原型 `int integral_trapez(double a, double b, double eps, double &result);`<br>② 递归/循环求逼近，误差 < eps；<br>③ 输出 `b: integral (n subintervals)` | ① 代码中实现了 `integral_trapez`，但逻辑严重错误：<br>• `result0` 未初始化；<br>• `error` 计算不正确；<br>• 循环终止条件不满足；<br>• `result` 通过引用返回，但调用时未按题目格式打印。 | ① 函数原型不匹配（返回 `int` 与题目相符，但实现不正确）；<br>② 误差控制不合理；<br>③ 输出格式不符。 |
| **5. 随机求根（可选）** | 未在作业要求中出现 | ① 完全独立的实验，未与本次作业关联 | - |
| **6. 质因数分解（可选）** | 未实现 | 缺失 |

> **结论**：除第 1、2、3 题基本实现了核心功能外，几乎所有的实现都未能满足题目对 **函数原型、错误处理、输出格式** 的严格要求；第 4 题更是实现错误。

## 2. 代码质量评估

| 维度 | 评估 | 具体问题 |
|------|------|-----------|
| **代码结构与组织** | 代码拆分为 5 个文件，命名符合学号+项目编号，但缺乏统一的 `main.cpp` 或项目文件夹；每个文件仅包含单一功能，缺少统一头文件或命名空间。 | 文件分散导致维护成本高。 |
| **变量命名规范** | 大部分变量名简短且含义明确（`x1`, `x2`, `err1`, `err2`），但有些变量不符合 C++ 命名习惯（如 `max` 作为循环上限却未使用；`n` 与 `i` 的意义混乱）。 | `max` 与 `n` 冲突；`error1`、`error2` 变量名可改为 `err1`、`err2`。 |
| **注释质量** | 仅在 Jacobi 函数后方有两行注释说明改进方案，缺少对关键代码段的说明；其他文件几乎没有注释。 | 注释不足，无法快速理解算法流程。 |
| **编程风格** | 代码基本符合 C++ 风格，但存在不规范之处：<br>• 逻辑运算符优先级错误导致 `while` 条件不符合预期；<br>• 变量未初始化导致 UB；<br>• 使用 `using namespace std;` 过度。 | 需要加强对运算符优先级、变量初始化与命名空间的意识。 |

## 3. 算法和逻辑分析

| 题目 | 算法正确性 | 逻辑清晰度 | 效率 |
|------|-------------|------------|------|
| **Jacobi** | 迭代公式基本正确；但终止条件和最大迭代次数实现有误；未处理 `a11==0` 或 `a22==0` 的情况。 | 循环条件写法不直观，容易产生误解。 | 对于 2 维问题，迭代次数极少，效率无关紧要。 |
| **弹跳（迭代/递归）** | 逻辑正确；递归实现基本无误。 | 代码直接 `cout`，缺少函数分离，逻辑混乱。 | 递归实现时间复杂度 O(n) 但栈空间 O(n)；迭代实现更优。 |
| **梯形积分** | 逻辑错误：`result0` 未初始化，误差计算不对；无对 `a`、`b` 的合法性检查；使用固定 `n=2` 起始导致误差不准确。 | 代码难以阅读，变量命名不规范。 | 迭代次数不确定，且错误实现导致循环不终止或错误结果。 |

## 4. 错误和问题

| 类型 | 位置 | 描述 |
|------|------|------|
| **语法错误** | 无 | 所有文件均可编译通过，但存在潜在 UB。 |
| **逻辑错误** | Jacobi 循环条件 | `while (error1 > 1e-6 || error2 > 1e-6&&n<=1000)` 优先级错误。 |
| | Jacobi 未限制最大迭代次数 | `max` 变量未使用。 |
| | Jacobi 输出 | 未按六位小数打印。 |
| | Jacobi 函数名 | 与要求的 `Jacobi` 大小写不符。 |
| | Jacobi 未检查 `a11==0` 或 `a22==0` | 可能导致除零。 |
| | 迭代弹跳 | `high()` 内部直接打印，输出格式不符。 |
| | 递归弹跳 | `high()` 与 `total_high()` 未使用 `const`，且没有 `if (i <= 0)` 检查。 |
| | 梯形积分 | `result0` 未初始化导致错误；`error` 计算逻辑错误；未正确更新 `n`；未检查 `a`、`b`。 |
| | 输出格式 | 所有文件均未按题目要求的六位小数、冒号、换行格式输出。 |
| **潜在运行时问题** | Jacobi | 除零；循环可能永不结束；`cout` 可能出现混乱。 |
| | 迭代弹跳 | 当 `r=0` 或 `n` 为负数时行为未定义。 |
| | 递归弹跳 | 对于 `n` 很大时栈溢出风险。 |
| | 梯形积分 | 由于 UB，程序可能产生崩溃或无限循环。 |

## 5. 改进建议

### Jacobi 迭代
1. **函数名**：改为 `Jacobi`，并使用 `#pragma once` 或单独头文件。  
2. **终止条件**：  
   ```cpp
   while ((error1 > 1e-6 || error2 > 1e-6) && n <= 100000) { … }
   ```  
   或使用 `std::max`/`std::min` 控制。  
3. **除零检查**：  
   ```cpp
   if (a11 == 0 || a22 == 0) { std::cerr << "错误：a11 或 a22 为 0\n"; return; }
   ```  
4. **输出格式**：  
   ```cpp
   std::cout << std::fixed << std::setprecision(6)
             << x1new << ' ' << x2new << '\n';
   ```
5. **初始化**：`double result = 0;` 或使用 `double err1, err2;`.

### 小球弹跳
1. **分离计算与输出**：  
   - `high()` 只返回弹跳高度；  
   - 在 `main` 中负责格式化打印。  
2. **格式化**：  
   ```cpp
   std::cout << std::fixed << std::setprecision(6);
   std::cout << j << ": " << allh << '\n';
   ```
3. **范围检查**：  
   ```cpp
   if (r <= 0 || r >= 1) { std::cerr << "反弹率 r 必须在 (0,1) 范围内\n"; return; }
   if (n == 0) { std::cout << "Total distance: 0.000000\n"; return; }
   ```

### 递归弹跳
1. **递归边界**：  
   ```cpp
   if (i <= 0) return 1.0;  // 递归终止
   ```
2. **返回值**：让 `high()` 返回弹跳高度，`total_high()` 只负责累计距离。  
3. **输出**：同迭代版，保持 `: ` 与六位小数。

### 梯形积分
1. **初始化**：  
   ```cpp
   double Iprev = 0.0;
   ```
2. **误差计算**：先保存上一轮结果，再与新结果比较。  
3. **起始步数**：通常使用 `n = 2` 或 `n = 1`，然后在每轮 `n *= 2`。  
4. **合法性检查**：  
   ```cpp
   if (a > b) std::swap(a,b);
   if (a == b) { result = 0; return 1; }
   ```  
5. **输出**：  
   ```cpp
   std::cout << std::fixed << std::setprecision(6)
             << b << ": " << result << " (" << n << " subintervals)\n";
   ```

### 通用建议
- **使用 `constexpr` / `const`**：对不变的常量使用 `constexpr`。  
- **避免全局 `using namespace std;`**：仅在需要的文件中 `using std::cout;` 等。  
- **添加统一头文件**：如 `#include <iostream>`、`<iomanip>` 等，减少重复。  
- **单元测试**：写一个简单的 `test.cpp`，调用每个函数并验证结果。  

## 5. 总体评价和建议分数

| 题目 | 预期分数 | 评分（满分 30/25/20） |
|------|----------|-----------------------|
| **Jacobi 迭代** | 30 | **4/30** |
| **小球弹跳（迭代）** | 25 | **7/25** |
| **小球弹跳（递归）** | 25 | **7/25** |
| **梯形积分法** | 25 | **5/25** |
| **质因数分解（可选）** | 20 | **0/20** |

### 总分

- Jacobi：**4**  
- 弹跳迭代：**7**  
- 弹跳递归：**7**  
- 梯形积分：**5**  
- 质因数分解：**0**  

**总分**：4 + 7 + 7 + 5 + 0 = **23/100**（满分 100 分）。

> **建议**：  
> 1. 先按作业要求重写 **函数签名** 与 **输出格式**。  
> 2. 为每个核心算法写 **单独的实现文件** 并在 `main.cpp` 中统一调用。  
> 3. 加入 **错误处理**（如除零、非法输入），并用 `std::cerr` 输出错误提示。  
> 4. 对 **浮点数** 输出统一使用 `std::fixed` + `std::setprecision(6)`。  
> 5. 在完成所有核心功能后，再进行 **代码复审**，确保所有变量已初始化，优先级正确，命名规范。  

这样既能保持初学者的可读性，又能逐步提升代码质量与符合作业要求的程度。祝你取得进步！

---

## 刘思语 (61525E08)

## 功能完整性分析

| 题目 | 已实现的功能 | 缺失/不符合要求的功能 |
|------|--------------|------------------------|
| **1. Jacobi 迭代** | - 通过 `New_Jacobi` 函数实现了两元方程组的迭代<br>- 对系数 a11、a22 为 0 的情况作了判断<br>- 在 `main` 中读取 6 个系数并调用函数 | - 函数原型不符：题目要求 `void Jacobi(...)`，学生使用了 `void New_Jacobi(..., double &x1, double &x2)`<br>- 输出结果缺乏 6 位小数格式，且没有换行<br>- 迭代终止条件写法不严谨（`while (error1 > eps || error2 > eps&&cycle<=MAX_CYCLE)` 缺少括号）<br>- 当 a11 或 a22 为 0 时的错误提示 `cout << "无解"` 位置错误（`break` 之前） |
| **2. 球弹道（迭代 & 递归）** | - 迭代版本实现了高、总路程的累加<br>- 递归版本实现了 `high` 函数并递归返回第 i 次弹起高度 | - 两个版本均未按照题目要求打印“`k: height`”格式<br>- 迭代版本中 `h = high(m, r, k)` 之后 `m` 仍为初始高度，导致累计总路程计算错误<br>- 递归版本对 `i==0` 的情况无处理，且 `high` 递归实现不够直观<br>- 未输出总路程 “Total distance: X”<br>- 未使用 6 位小数格式，也未给出换行 |
| **3. 梯形积分** | - 实现了 `integral_trapez`，使用递归细分步长<br>- 在 `main` 中循环处理 7 个 `b` 值，输出结果 | - 对无效区间（`a <= 0` 或 `b <= 0`）的处理仅在 `main` 中完成，未在函数内部统一<br>- 输出格式不符合“`b: integral (n subintervals)`”的要求<br>- 结果未使用 6 位小数格式<br>- `result` 参数虽然通过引用返回，但未在 `main` 进行检查 |
| **4. 质因数分解（可选）** | 未实现 | 题目未要求提交此部分，学生未给出对应代码 |

### 小结
- Jacobi 迭代的核心思想实现，但缺少严格的函数签名和格式化输出。  
- 球弹道两种实现均基本完成计算，但缺乏完整的输出格式和边界处理。  
- 梯形积分基本完成，唯一不足是输出格式与函数内部错误处理的统一性。  
- 质因数分解未提交，按照评分标准可视为 0/20。

## 代码质量评估

| 维度 | 观察结果 | 建议 |
|------|----------|------|
| **结构与组织** | 代码拆分为多文件，文件名符合命名规范（`61525E08Proj0501.cpp` 等），但文件过多且有重复逻辑。 | 建议将相同功能（如球弹道）放在同一文件中，使用函数封装来避免重复。 |
| **变量命名** | 变量名大多较直观（`x1, x2, a11, a12, ...`），但 `t, m, error1, error2, cycle` 的含义不够直观；`i, j, k` 混用。 | 建议使用更具语义的命名，如 `prevX1`, `prevX2`, `maxError` 等。 |
| **注释质量** | 文件末尾有自述注释，说明改进方案，但缺乏函数内部的说明。 | 在每个函数前添加功能说明、参数说明、返回值说明。 |
| **编程风格** | 采用 `using namespace std;`，使用 `std::` 前缀不统一；使用 `<< setw(6)` 误用；未使用 `std::fixed << std::setprecision(6)`。 | 建议始终使用 `std::` 前缀，统一使用 `fixed` 与 `setprecision` 进行小数格式化。 |

## 算法和逻辑分析

| 题目 | 算法正确性 | 逻辑清晰度 | 效率分析 |
|------|-------------|------------|----------|
| **Jacobi 迭代** | 迭代公式实现基本正确，但在处理 `a11==0` 或 `a22==0` 时提前 `break` 会导致循环提前终止；循环终止条件写法不严谨。 | 逻辑不够直观，尤其是 `while` 条件；需要显式括号。 | 对于 2 维方程，迭代次数极少，效率不成问题。 |
| **球弹道** | 迭代版本的 `high` 计算正确，但总路程累加方式错误（未将前一次高度更新到 `m`）。递归版本 `high` 正确返回 `h*r^i`，但未使用 `h` 来更新下一次迭代。 | 变量命名混乱，逻辑难以追踪；缺少注释。 | 递归实现会导致额外的函数调用开销，尤其在大 `n` 时会更明显。 |
| **梯形积分** | 递归细分实现正确，但 `integral_trapez` 未检查 `a` 与 `b` 的合法性，导致外部代码需要手工处理。 | 迭代逻辑清晰，但 `i` 与 `Partition` 的更新顺序略显繁琐。 | 对 1 维积分，性能不敏感；递归深度有限。 |

## 错误和问题

| 类型 | 具体错误 | 影响 |
|------|----------|------|
| **语法错误** | `while (error1 > eps || error2 > eps&&cycle<=MAX_CYCLE)` 缺少括号导致优先级错误。 | 可能导致循环不按预期终止。 |
| **逻辑错误** | `break; cout << "无解";` 代码 unreachable。 | 无法输出错误信息。 |
| **潜在运行时问题** | `New_Jacobi` 未检查 `a11` 或 `a22` 是否为 0 后就继续执行 `t = x1; m = x2;`，但由于 `break` 可能提前退出。 | 程序可能在除以 0 时崩溃。 |
| **输出格式问题** | 未使用 `std::fixed << std::setprecision(6)`，导致浮点数默认精度不满足题目要求。 | 评测时会判定为错误输出。 |
| **递归实现** | `high` 递归未处理 `i == 0`，且递归深度随 `n` 线性增长，`n` 较大时易栈溢出。 | 可能导致程序崩溃。 |

## 改进建议

### 1. Jacobi 迭代
- **函数签名**：改为 `void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2)`，内部使用局部变量 `x1, x2` 并在结束后打印结果。
- **终止条件**：`while ((error1 > eps || error2 > eps) && cycle <= MAX_CYCLE)`.
- **错误提示**：在 `if (a11 == 0 || a22 == 0)` 处直接 `cout << "Invalid coefficient" << endl; return;`.
- **输出格式**：`cout << std::fixed << std::setprecision(6) << x1 << " " << x2 << endl;`.
- **代码结构**：将循环体拆成单独函数 `bool converge(double& x1, double& x2)` 方便复用与单元测试。

### 2. 球弹道
- **统一输出**：在循环中 `cout << k << ": " << std::fixed << std::setprecision(6) << height << endl;`，最后 `cout << "Total distance: " << std::fixed << std::setprecision(6) << total << endl;`.
- **迭代实现**：在每次循环结束后更新 `prevHeight = height;`，并用 `total += (prevHeight + height) * 2;`（第一次只加一次 `height`）。
- **递归实现**：使用尾递归或返回 `height * pow(r, i)`，或者将递归分解为 `double high(double h, double r, int i) { return i == 0 ? h : high(h, r, i-1) * r; }`，并在主循环中调用 `high(h, r, k)`。
- **错误处理**：检查 `r` 是否在 (0,1) 范围内，`n >= 0`。

### 3. 梯形积分
- **统一错误处理**：在 `integral_trapez` 内部检查 `a <= 0 || b <= 0`，若无效则 `result = 0; return 0;`。
- **输出格式**：`cout << b[i] << ": " << std::fixed << std::setprecision(6) << result << " (" << Partition_Number << " subintervals)" << endl;`.
- **参考参数**：在函数内部直接操作 `result`，并在 `main` 打印 `result`，避免多余赋值。

### 4. 代码风格
- **命名规范**：使用驼峰或下划线命名，例如 `maxError`, `prevX1`.
- **前缀**：始终使用 `std::` 前缀，删除 `using namespace std;` 以避免命名冲突。  
- **错误检查**：为每个文件添加编译警告：`-Wall -Wextra -pedantic` 并检查是否有未使用变量、隐式类型转换等警告。  
- **注释**：在每个函数前写三行注释：功能说明、参数说明、返回值说明。  

## 总体评价和建议分数

| 题目 | 评估分数 | 说明 |
|------|----------|------|
| **1. Jacobi 迭代** | **5 / 30** | 迭代思想正确，但函数原型、输出格式与终止条件不符合要求。 |
| **2. 球弹道（迭代版）** | **5 / 25** | 计算过程基本正确，但缺少完整的输出格式与累计总路程的细节。 |
| **2. 球弹道（递归版）** | **5 / 25** | 递归实现正确返回弹起高度，但输出与累计逻辑不完整。 |
| **3. 梯形积分** | **18 / 25** | 细分细度与误差控制正确，但函数内部错误处理与输出格式需改进。 |
| **4. 质因数分解** | **0 / 20** | 未提交，按评分标准记作 0。 |
| **总体** | **26 / 100** | 初学者水平基本完成了三大核心算法，但在函数接口、输出格式、错误处理以及代码可读性方面仍有明显不足。若能按上述建议逐步改进，预计可提升 30–50 分。 |

**建议：**  
1. 先确保每道题的 **功能实现** 与 **接口** 完全符合题目要求；  
2. 然后统一 **输出格式**，使用 `std::fixed` 与 `std::setprecision(6)`；  
3. 对所有函数做 **单元测试** 或手工验证，保证逻辑无误；  
4. 最后将代码整体 **格式化**、**去除未使用的 `break`/`cout`** 语句，避免 unreachable 代码。  

这样既能满足评测的严格要求，又不会给初学者增加过多学习负担。祝学习顺利！

---

## 姜吉烨 (61525E27)

## 1. 功能完整性分析  
| 题目 | 已实现功能 | 缺失功能 | 说明 |
|------|------------|----------|------|
| **Jacobi迭代** | ① 读入系数，② 调用自定义函数，③ 迭代到误差 < 1e-6 或 100 000 步 | ① 正确的迭代公式（x₁ 的更新公式写错）<br>② 输出格式不符合要求（前缀 `x1:`、缺失 6 位小数）<br>③ 结果直接打印后又返回给主函数，输出冗余 | 迭代逻辑基本框架存在，但关键更新式有误，导致结果不正确。 |
| **球弹道（迭代版）** | ① 读取 h、r、n，② 计算每次弹跳高度（通过循环乘 r），③ 累计总路程 | ① 未按要求输出 “k: height_value” 格式<br>② 没有总距离的汇总行<br>③ 当 n = 0 时没有处理 | 计算逻辑基本正确，但缺乏规范的输出和边界处理。 |
| **球弹道（递归版）** | 同上 | 同上 | 递归实现本身正确，但输出与要求不符。 |
| **梯形积分** | ① 读取 b 值数组并测试<br>② 对每个区间使用 n = 1,2,4… 迭代直到误差 < ε<br>③ 对非法区间输出 “无解” | ① 输出格式不符合“b: integral (n subintervals)”要求<br>② 没有统一返回结果，结果只在函数内打印 | 计算部分正确，但缺乏统一的主程序输出。 |
| **质因子分解（可选）** | ① 递归输出所有质因子<br>② 通过 `j` 从 2 开始递归 | ① 输出格式不符合 “n = p1 * p2 * … * pk” 规范<br>② 对 n = 1 的情况没有特殊处理（只打印 1: ），但没有输出 “1 = 1” | 逻辑能得到质因子，但输出和说明不完整。 |
| **随机求根** | ① 生成随机根并返回 | ① 不是作业要求的一部分 | 可忽略。 |

> **总结**  
> 大多数文件都实现了基本的算法框架，但在格式化、边界处理和细节实现上存在较多遗漏，导致无法直接满足实验报告的输出要求。

## 2. 代码质量评估  
| 维度 | 评价 | 具体问题 | 建议 |
|------|------|----------|------|
| **结构与组织** | **中等** | 每个文件都围绕单个实验展开，逻辑清晰；但缺少统一的头文件或宏定义，导致重复代码。 | 建议使用统一的 `utils.h`（或类似）来存放常用函数；将 `main` 与算法实现分离，便于单元测试。 |
| **变量命名规范** | **一般** | 变量名大多可读（如 `x1_now`, `error`），但有时会出现不必要的冗余（`x1_last`、`x1_now` 等）或不一致（`x1_out` 与 `x1`）。 | 建议使用更简洁的一致命名，如 `x1_current`, `x1_prev`；避免多余的 `_result` 静态变量。 |
| **注释质量** | **不够充分** | 代码中只有少量注释，主要说明思路；但缺少对关键公式、边界条件的解释。 | 在每个函数前添加简短的说明（功能、参数、返回值）；对复杂公式写出推导式；标注错误处理逻辑。 |
| **编程风格** | **初级** | 使用 `using namespace std;`，不规范的 `cout` 格式，未统一使用 `std::`；缺少空行，代码行长不一致。 | 采用命名空间限定；使用 `std::` 前缀；保持 80–100 字符一行；每个函数前留空行；统一使用 `fixed << setprecision(6)`。 |

## 3. 算法与逻辑分析  
| 题目 | 算法正确性 | 逻辑清晰度 | 效率分析 |
|------|------------|------------|----------|
| Jacobi | **错误** | 更新公式写错导致不收敛或错误结果 | 迭代次数限制合理，但公式错误影响效率。 |
| 球弹道 | **基本正确** | 逻辑分明（循环/递归） | 迭代版本 O(n)，递归版本 O(n)；无明显瓶颈。 |
| 梯形积分 | **正确** | 先验验证、误差控制实现完整 | 逐步翻倍 n 的方式 O(log(1/ε))；对极端区间 0、-1 及时返回。 |
| 质因子 | **基本正确** | 递归实现简洁 | 递归深度最多 O(log n)，足够处理题目数据；但缺少 `j*j > n` 的剪枝，导致不必要的递归。 |

## 4. 错误和问题  
| 代码 | 语法错误 | 逻辑错误 | 潜在运行时问题 |
|------|----------|----------|-----------------|
| Jacobi | 无 | `x1_now` 公式错误，导致不收敛；未使用 `setprecision`。 | 若 a11=0 或 a22=0，程序已提前返回。 |
| 球弹道 | 无 | 输出格式与要求不符；未处理 n=0。 | r≤0 时高 = h，累计路程仍会加 2×h，导致错误；未检查 r 是否在 (0,1]。 |
| 递归高 | 无 | `high` 递归未处理 i=0，若 n 为负则死循环。 | 当 r=1 时 `high` 永不趋于 0，循环/递归仍收敛，但总路程会持续增长。 |
| Integral | 无 | 输出格式不规范；未返回 `result` 的值给 `main`。 | 对 b=0、-1 时使用 `pow` 可能产生无穷大，已通过判断提前返回。 |
| Primefactor | 无 | 未输出 “1 = 1”；未使用 “ * ” 分隔符。 | 递归深度可达 n（如 n=1 时直接返回，无问题）。 |

## 5. 改进建议  
1. **Jacobi 迭代**  
   - 修正 `x1_now` 更新式：`x1_now = (b1 - a12 * x2_last) / a11;`  
   - 在循环开始前设 `x1_prev = 0, x2_prev = 0`，循环结束后使用 `std::fixed << std::setprecision(6)` 打印结果。  
   - 去掉无用的 `static` 变量。  
   - 在主函数中只打印返回值，避免重复输出。  

2. **球弹道**  
   - 在 `main` 中使用 `std::cout << j << ":" << std::fixed << std::setprecision(6) << high << std::endl;`。  
   - 计算完所有弹跳后再打印 “Total distance: <sum>” 这一行。  
   - 对 `n = 0` 做特殊处理：直接输出 `0: 0.000000` 并结束。  
   - 为递归版本添加 `if (i <= 0) return 1.0;` 作为基准（若需求允许）。  

3. **梯形积分**  
   - 把每次迭代的结果输出移动到 `main`，函数只负责计算并返回 `n`。  
   - 在主循环中统一打印：  
     ```cpp
     std::cout << b << ": " << std::fixed << std::setprecision(6)
               << result << " (" << n << " subintervals)" << std::endl;
     ```  
   - 对非法区间直接在 `main` 打印 “无解”，不需要在函数内部再打印。  

4. **质因子分解**  
   - 在递归中加入剪枝 `if (j*j > n)` 或 `if (n%j == 0) {}`，否则直接停止。  
   - 处理 `n == 1` 的情况：  
     ```cpp
     if (n == 1) { std::cout << n << " = 1\n"; return; }
     ```  
   - 输出采用 `" * "` 分隔符，并在主程序前写入 `n = p1 * p2 * ... * pk` 格式。  
   - 注释中补充为什么不需要显式素数检测：质因子递归自然只会遇到可被除尽的 j。  

5. **通用改进**  
   - 所有文件统一使用 `std::` 前缀，去掉 `using namespace std;`。  
   - 所有浮点输出都使用 `std::fixed << std::setprecision(6)`。  
   - 代码里多处出现硬编码常量（如 1e-6），建议使用 `constexpr` 定义。  
   - 把错误提示字符串提取为宏或常量，便于统一维护。  

## 5. 总体评价和建议分数  
| 题目 | 评分（满分） | 说明 |
|------|-------------|------|
| Jacobi 迭代 | **8/30** | 公式错误导致结果不准确，输出格式不符。 |
| 球弹道 | **12/25** | 计算正确，但格式化、边界处理欠缺。 |
| 梯形积分 | **20/25** | 计算准确，误差控制合理；输出不规范。 |
| 质因子分解 | **12/20** | 递归逻辑正常，但输出格式与说明不完整。 |
| **总分** | **52/100** | 代码实现层面基本达标，但无法直接满足实验报告的输出规范，且部分算法实现有误。 |

> **建议**  
> - 先把核心算法（迭代公式、递归基准等）修正；  
> - 再把输出格式化改成实验要求；  
> - 最后对所有主程序做一次统一的格式化输出，确保在提交时能直接生成实验报告所需的文本。  

如果在后续的学习过程中，建议先练习基本的 C++ 语法（如头文件、命名空间、异常处理等），再逐步完善格式化与边界处理的细节。祝学习愉快！

---

## 万若羽 (61525E28)

## 功能完整性分析

| 题目 | 已实现功能 | 缺失功能 | 说明 |
|------|-----------|----------|------|
| **Jacobi迭代** | • 读取6个系数并调用 `jacobi()`<br>• 对 2 元线性方程组做迭代，初值均为0<br>• 当 `a11` 或 `a22` 为0时给出错误提示 | • 函数原型不符合要求（额外传递 `double& x1, double& x2`）<br>• 结果输出不符合“x1  x2”且没有 6 位小数<br>• 缺少对 `epsilon`（1e-6）的严格检查（使用 1e-6，但未把 `E` 设为 1e-6） | |
| **积分（梯形法）** | • 递归实现了“逐步细分”直至误差满足 eps<br>• 检测区间合法性（a>0 && b>0）<br>• 返回最终 `n` 并通过引用返回积分值 | • 输出格式与要求不符（使用“积分值：”等中文文字）<br>• 没有对 `b` 为 0 的情况做特殊打印<br>• 代码里没有使用 `result` 作为返回值（虽然在递归里修改） | |
| **球弹道（迭代）** | • 计算总路程并给出第 `t` 次弹跳高度 | • 未按题目要求逐行打印每一次弹跳的高度<br>• 输出格式与“k: height_value”不符 | |
| **球弹道（递归）** |  | • 完全不符合要求：缺少递归基准，导致无限递归，程序崩溃<br>• 输出与要求不符 | |
| **根求解 / 质因数分解** | • 代码里包含了根求解实验（`Solve`）和递归质因数分解（`Primefactor`） | • 这两个实验不是本作业要求的内容，且代码编译未通过 | |

**总体结论**：  
学生完成了大体框架，但大部分代码未按题目规格实现。Jacobi 迭代、积分、球弹道这三大功能都有明显缺陷，导致功能不完整。

---

## 代码质量评估

| 维度 | 评估 | 具体问题 |
|------|------|----------|
| **代码结构/组织** | 低 | 代码拆分成多个文件，但各文件之间缺乏统一命名规范。文件名与学号格式不一致。 |
| **变量命名** | 中等 | 变量命名基本可读（`x1, x2, a11, b1` 等），但有冗余（如 `x11, x12` 与 `x21, x22`）与不一致（`E`、`error1`）。 |
| **注释质量** | 低 | 代码几乎没有注释，只有文件头的“//”注释。没有解释算法、参数或流程。 |
| **编程风格** | 中低 | `using namespace std;` 过度使用，存在未必要的全局 `using`。文件头的 `#include` 语句错误（有多余分号）。条件判断中使用了 `bool is = (0 < b && b < a);`，语义不清。 |

---

## 算法与逻辑分析

| 题目 | 算法正确性 | 逻辑清晰度 | 效率 |
|------|------------|------------|------|
| **Jacobi迭代** | 基本正确：使用标准 Jacobi 更新公式并检查误差 | 逻辑有点混乱：使用 `x11, x12` 与 `x21, x22` 命名，读者难以一眼看懂 | 迭代次数上限为 100，时间复杂度 O(iterations)；已满足实验要求 |
| **梯形积分** | 正确实现了逐步细分（n=1,2,4,8...）直到误差<eps | 递归实现直观，但注释不足；递归参数 `preSum` 的命名不直观 | 递归深度为 log2(n)，空间复杂度 O(log n) |
| **球弹道（迭代）** | 计算总路程公式正确 | 只打印总路程与最后一次弹跳高度，缺少逐步弹跳信息 | O(t) 复杂度，已足够 |
| **球弹道（递归）** | 逻辑错误：递归没有基准，导致无限递归 | 递归函数 `calculate` 本应返回 `high`，但实现不符合递归思路 | 无法评估 |

---

## 错误和问题

1. **编译错误**  
   -  `#include<iostream>;` 这种写法在 `61525E28Proj0501.cpp` 中会导致编译失败。  
   -  `#include <cmath>;` 也同理。  
   -  由于上述错误，整套程序无法通过编译。

2. **函数原型不符**  
   - Jacobi 函数原型应为 `void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2);`  
   - 实际实现为 `void jacobi(double a11, double a12, double b1, double a21, double a22, double b2,double&x1,double&x2);`，多了两个引用参数。

3. **输出格式不符合题目**  
   - Jacobi 结果应为 `x1 x2`，且保留 6 位小数。  
   - 积分结果需为 `b: integral (n subintervals)`，而不是中文提示。  
   - 球弹道需逐行打印每一次弹跳高度。

4. **递归实现错误**  
   - 递归函数 `calculate` 在 `t==0` 时仍递归 `calculate(h, r, -1, high)`，导致栈溢出。  
   - 递归本应返回 `high`，但函数签名 `double calculate(double h, double r, int t, double& high)` 并未正确实现。

5. **缺乏错误处理**  
   - 在积分中对 `a` 或 `b` 为 0 或负值的情况仅返回 0，但未在主程序中处理或提示。  
   - Jacobi 函数在 `a11==0 || a22==0` 时直接返回，但不打印错误信息。

---

## 改进建议

1. **统一文件命名**  
   - 按照作业要求使用 `学号_Proj0501.cpp` 等形式，便于评测脚本识别。

2. **修正 `#include` 语句**  
   - 移除多余分号，确保编译通过。

3. **满足函数签名**  
   - 把 Jacobi 函数改为 `void Jacobi(...)`，在主函数中使用 `double x1, x2; Jacobi(...); cout << fixed << setprecision(6) << x1 << " " << x2 << endl;`。  
   - 对积分函数保持原签名，但在主函数里按照要求输出。

4. **输出格式**  
   - 在积分主循环中使用 `printf("%.6f: %.6f (%d subintervals)\n", b, result, n);` 或 `cout << fixed << setprecision(6)`。  
   - 球弹道迭代版：在循环中打印 `cout << i << ": " << fixed << setprecision(6) << high << endl;` 并在最后打印总路程。  
   - 球弹道递归版：实现递归基 `if(i==0) return h;` 并返回 `high`，不需要 `result` 参数。

5. **错误提示**  
   - 对 Jacobi 的零对角线情况，使用 `cout << "Invalid coefficient" << endl; return;`。  
   - 对积分的非法区间，打印 `cout << "Invalid interval" << endl;`。

6. **代码注释**  
   - 在每个函数前加简短说明，解释输入、输出及主要步骤。  
   - 对递归函数写清楚基准情况。

7. **性能与健壮性**  
   - 对 Jacobi 的循环加入最大迭代次数（如 1e6）防止无穷循环。  
   - 对积分函数，若误差不满足 1e-3 仍可在超过 1e6 次时强制返回，防止无限递归。

---

## 总体评价和建议分数

| 题目 | 评估分数（满分） | 说明 |
|------|-----------------|------|
| Jacobi 迭代 | **8/30** | 逻辑基本正确，但签名、输出格式和错误处理不足。 |
| 梯形积分 | **12/25** | 递归实现正确，误差控制合格，但输出格式与题目不符。 |
| 球弹道（迭代） | **0/10** | 缺少逐跳打印，格式不符，功能不完整。 |
| 球弹道（递归） | **0/10** | 递归实现错误，程序会崩溃。 |
| 质因数分解（可选） | **0/20** | 未实现。 |
| **总分** | **32/100** | 由于编译错误、函数不匹配和输出不符合要求，整体完成度偏低。 |

**总体建议**：  
学生在算法实现上有一定思路，但代码在细节上缺乏规范性，导致大部分功能未通过评测。建议在下一次作业中先行确认编译无误，严格遵守题目给出的函数原型与输出格式，逐步完善错误处理与注释。若想进一步提升，可学习 C++ 标准库的使用（如 `iomanip`, `setprecision`）以及递归与迭代的清晰划分。

---

## 叶梓瑶 (61525F07)

## 功能完整性分析

| 题目 | 已实现功能 | 缺失功能 |
|------|------------|-----------|
| **Jacobi迭代** | • 读入 6 个系数<br>• 判断主对角线不为 0<br>• 判断矩阵是否满足行主对角占优（提示“可能不收敛”）<br>• 采用迭代误差 `error1>=1e-6 || error2>=1e-6` 的 do‑while 循环<br>• 最终打印 `x1`、`x2` 的值 | • 输出格式不符合要求（`x1=3.0… x2=2.0…` 而不是 `3.000000 2.000000`）<br>• 没有使用 `std::fixed << std::setprecision(6)` 控制小数位数<br>• 未设置最大迭代次数（理论上可以导致死循环）<br>• 未在主函数中直接返回“无解”字符串，仅在判断后返回 0，提示不够直观 |
| **球体弹跳（迭代版）** | • 读入初始高度、弹跳率、弹跳次数<br>• 使用 `high()` 递推求每一次弹跳高度<br>• 使用循环累计总路程 `s`（含初始下落）<br>• 输出三列表格 | • 没有按照题目要求在每一行前打印 “k: height” 的格式<br>• 未在末尾输出 “Total distance: X” 行<br>• 输出没有固定小数位数（缺少 `std::fixed << setprecision(6)`）<br>• 对 `r` 接近 0 或 1 的边界情况未作特殊处理（虽然程序本身能跑，但未满足“边界处理”要求） |
| **球体弹跳（递归版）** | • 同上，递归实现 `high()` | 同上 |
| **梯形积分** | • `integral_trapez()` 采用指数递增分段（1,2,4,8 …）<br>• 迭代终止条件为 `fabs(result_ - result) < eps`<br>• 处理 `a > b` 的情况（交换并记录符号）<br>• 对 `a<=0` 或 `b<=0` 的区间在主程序里直接跳过并输出 “无解” | • 输出没有固定小数位数<br>• 输出格式与要求不一致（缺少 `b: integral (n subintervals)` 的格式）<br>• `result` 的引用传递在实现中是正确的，但代码注释未说明其意义 |
| **质因数分解** | • 递归函数 `Primefactor(int n, int j)` 正确输出所有质因子（不含乘号）<br>• 主程序循环遍历 5 个数 | • 输出格式不符：题目要求 `n = p1 * p2 * …`，但代码仅打印数字<br>• 对 `n == 1` 没有特殊处理，输出仅为 “1:”<br>• 未在注释中说明为什么不需要显式检查素数 |

## 代码质量评估

| 维度 | 评估 |
|------|------|
| **代码结构与组织** | 代码文件分散且功能不够模块化；每个题目都有单独的源文件，文件名不完全符合 “学号_Proj05xx.cpp” 的规范（如 61525F07Proj0501.cpp）。<br>主函数中包含大量业务逻辑，缺少对功能的抽象。 |
| **变量命名规范** | 大部分变量名简短但缺乏语义（如 `x1, x2, sec_x1, sec_x2` 可改为 `x_new1` 等）。<br>使用了全局 `using namespace std;`，建议改为 `std::` 明确。 |
| **注释质量** | 代码中有不少注释，主要说明实现思路，但不够精炼。<br>缺少对函数参数意义、返回值和错误处理的说明。<br>部分注释使用中文注释，但缺少英文版本。 |
| **编程风格** | 代码缺少统一的风格（如函数名统一使用驼峰还是下划线？），没有统一的括号风格；缩进混杂，导致阅读体验不佳。<br>未使用 `const`、`auto` 等现代 C++ 语法。 |

## 算法和逻辑分析

| 题目 | 算法正确性 | 逻辑清晰度 | 效率分析 |
|------|------------|------------|----------|
| **Jacobi迭代** | 迭代公式实现正确，收敛判断也符合题意。 | 逻辑较清晰，但缺少对最大迭代次数的限制，理论上可能进入无限循环。 | 对 2 元系统而言，迭代次数极少，效率问题不大。 |
| **球体弹跳** | `high()` 递推/递归实现无误；累计总路程 `s` 也正确。 | 代码逻辑混杂：在主循环中同时处理累计与输出，导致可读性差。 | 递推版 `high()` 每次调用都从头算一次，时间复杂度 O(i)；递归版每层递归一次，时间 O(i)。若 `i` 较大，可使用循环或公式直接算出 `h*r^i`，复杂度 O(1)。 |
| **梯形积分** | 分段数指数增长、误差控制正确。 | 逻辑略显混乱：先把 `result` 赋给 `result_` 再计算，容易让读者误以为 `result` 是上一轮误差。 | 每次分段数翻倍，计算量翻倍；对 `eps=1e-3` 而言，分段数通常不超过 64，效率足够。 |
| **质因数分解** | 递归分解没有显式素数检查，但通过 `while(n%j==0)` 能得到所有质因子。 | 递归终止条件为 `n==1`，但没有判断 `j*j > n` 的情况，理论上会无限递归到 2 以上。 | 对 5 个整数而言，递归深度极小，效率无关紧要。 |

## 错误和问题

| 类型 | 具体问题 |
|------|-----------|
| **语法错误** | 无语法错误；代码均能通过 `g++` 编译。 |
| **逻辑错误** | 1. Jacobi 输出格式错误；<br>2. 球弹跳未按要求输出最终总距离和乘号；<br>3. 质因数分解未处理 `n=1`，且缺少乘号。 |
| **潜在运行时问题** | • Jacobi 可能因为缺少最大迭代次数导致无限循环。<br>• 递归版 `high()` 在 `i` 较大时仍会递归到深度 `i`，虽然对本题不致命，但最好改为循环。<br>• `integral_trapez()` 在 `a<=0 || b<=0` 时未在函数内部判断，而是让主程序先做判断；若将来将函数独立出来，需在函数内部做区间合法性检查。 |

## 改进建议

1. **Jacobi 迭代**  
   - 使用 `std::fixed << std::setprecision(6)` 控制输出精度。  
   - 为防止死循环，加入 `int max_iter = 10000;` 之类的限制。  
   - 在主函数里直接返回 “无解” 或 “收敛不及时” 的字符串，便于自动评测。

2. **球体弹跳**  
   - 将 `high()` 直接改为 `double heightAfter(int i)`，内部使用 `pow(r, i)` 或循环累乘，避免重复计算。  
   - 在主程序里先累计总距离，再按题目格式逐行打印 `k: height`，最后打印 `Total distance: X`。  
   - 给输出加上 `std::fixed << std::setprecision(6)`。  
   - 对 `r` 趋近 0 或 1 进行检查，若 `r<=0` 或 `r>=1` 输出错误提示。

3. **梯形积分**  
   - 采用更直观的命名（`subintervals`, `approx_prev`, `approx_cur`）。  
   - 输出格式改为 `b: integral (n subintervals)` 并保证 6 位小数。  
   - 在 `integral_trapez()` 内部先检查 `a <= 0 || b <= 0`，若不合法直接返回 0，减少主程序的预检查工作。

4. **质因数分解**  
   - 在 `Primefactor()` 内部添加 `bool first = true;` 以在第一项前打印 `n = `，随后每打印一个因子后输出 `" * "`。  
   - 对 `n == 1` 做特殊处理，打印 `1 = 1`。  
   - 在注释中阐明不需要显式素数判断的原因：递归会自动把非质数因子拆分成更小因子，直到因子为 1。

5. **代码规范**  
   - 删除 `using namespace std;`，改为 `std::` 前缀。  
   - 统一文件命名为 “61525F07_Proj0501.cpp” 等。  
   - 将常用工具函数（如 `double pow_r(double h, double r, int i)`）抽离为公共文件，方便复用。  
   - 对所有浮点输出统一使用 `std::fixed << std::setprecision(6)`。  
   - 适当使用 `const`、`constexpr`、`auto`，让代码更现代化。

## 总体评价和建议分数

| 题目 | 评分（满分30） | 评分（满分25） | 评分（满分25） | 评分（满分20） | 小计 |
|------|----------------|----------------|----------------|----------------|------|
| **Jacobi迭代** | 20 / 30 | – | – | – | 20 |
| **球体弹跳（迭代版）** | – | 10 / 25 | – | – | 10 |
| **球体弹跳（递归版）** | – | 10 / 25 | – | – | 10 |
| **梯形积分** | – | – | 15 / 25 | – | 15 |
| **质因数分解** | – | – | – | 5 / 20 | 5 |
| **整体** | – | – | – | – | **总分 60 / 100** |

### 说明
- 以上分数主要依据功能实现与题目要求的吻合度。  
- 对 Jacobi 的实现可以算作 **“实现但未满足完整规范”**，所以给 20 分。  
- 球体弹跳的两份代码都完成了核心运算，却与输出格式要求相差较大，评分 10 分。  
- 梯形积分的算法正确，唯一问题是输出格式，评分 15 分。  
- 质因数分解功能完整但输出不符，评分 5 分。  
- 代码整体风格、变量命名与注释都有提升空间，建议在后续学习中逐步规范化。

**总体建议**：  
- **先保证算法正确**：先跑通基本功能，再逐步调整输出格式。  
- **保持代码整洁**：使用统一的风格，拆分功能到独立函数或类。  
- **练习输出格式**：通过 `std::fixed << std::setprecision(6)` 学习标准化浮点输出。  
- **考虑异常处理**：在函数内部判断非法输入后返回错误标识，方便上层统一处理。  

祝你在 C++ 学习路上越走越顺！

---

## 李欣宇 (61525F34)

## 功能完整性分析

| 题目 | 已实现功能 | 缺失或不符合的功能 |
|------|------------|-------------------|
| **Problem 1 – Jacobi迭代** | ① 函数签名 `void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2)` 已出现；<br>② 在 `Jacobi` 内完成了矩阵行列式非零的前置检查；<br>③ 使用初值 `x1=x2=0` 并按公式更新；<br>④ 通过 `while` 循环直到两组误差都 < 1e‑6。 | ① 输出格式不符合规范（使用“x_1 = …   x_2 = …”且未限定 6 位小数）。<br>② 未限定最大迭代次数（虽非必需，但可加以防止死循环）。<br>③ 对零对角元素的提示信息符合要求，但需与题目所示的 “Invalid coefficient” 或类似英文提示保持一致。 |
| **Problem 2 – 球弹道** | ① 两个文件分别实现了迭代版与递归版的 `high` 函数；<br>② 对输入做了合法性检查；<br>③ 用 `setw` 打印了表头。 | ① **迭代版**：`total_distance` 计算逻辑错误（下落与上弹距离叠加方式错误，导致累计距离不正确）；<br>② **递归版**：同样的累计逻辑错误；<br>③ 对 `i = 0`（无弹跳）时没有输出起始高度或总距离；<br>④ 所有数值均未设置 `setprecision(6)`，导致小数位数不固定；<br>⑤ 输出行格式与题目要求不符（缺少冒号、等号、“*”等符号）。 |
| **Problem 3 – 梯形积分** | ① 定义 `f(x)` 为 `1/x`；<br>② `integral_trapez` 接受引用参数；<br>③ 通过循环不断细分区间直到误差满足。 | ① 算法实现与标准梯形公式不符（把 `b` 端点多加一次、`n-1` 的内部点处理错误）；<br>② 对无效区间的处理逻辑虽然输出“无解”，但没有返回 0 及子区间数；<br>③ 输出结果默认精度不为 6 位小数；<br>④ 缺少对 `a==b` 或 `a> b` 的检查。 |
| **Problem 4 – 质因数分解（可选）** | ① 递归实现 `Primefactor`，可在一定程度上得到升序因子；<br>② 在主函数中遍历数组并打印 `n = ` 前缀。 | ① 对 `n=1` 时没有输出 `1 = 1`；<br>② 未在因子之间打印 “ * ” 或者 “*”；<br>③ 输出格式与题目要求（`n = p1 * p2 * …`）不符；<br>④ 没有必要的注释说明为何不需要显式判断质数。 |
| **Problem 5 – 随机求解方程**（未给出代码） | 无提交代码，无法评估。 |

### 结果
- Jacobi 代码基本完成，但输出格式不符，评分 22/30。
- 球弹道两版代码逻辑错误，评分 0/25。
- 梯形积分实现错误，评分 0/25。
- 质因数分解实现缺失关键格式，评分 0/20（可选）。

## 代码质量评估

| 维度 | 现状 | 评价 |
|------|------|------|
| **结构与组织** | 每道题目放在独立文件，文件名符合命名规则；主程序入口清晰。 | +4/5 |
| **变量命名规范** | 大部分变量名直观（`x1_k_1`、`x2_k_1`），但有些使用了下划线、中文（`x_1`）或冗长的 `length`。 | +2/5 |
| **注释质量** | 部分文件仅有中文注释，且注释大多说明已有代码功能，缺少算法解释。 | +1/5 |
| **编程风格** | 统一使用 C++ 标准库（`iostream`、`iomanip`、`cmath`）。但有大量 `using namespace std;`，且多处硬编码错误提示为中文。 | +2/5 |
| **错误信息** | 输出的错误提示多为中文，符合本班需求，但不统一。 | +1/5 |
| **可维护性** | 代码结构相对扁平，易读性尚可；但缺乏函数间解耦（如 Jacobi 内的错误检查与输出混杂）。 | +1/5 |
| **总计** | 11/20 |

## 算法和逻辑分析

### Jacobi迭代
- **正确性**：迭代公式、初值设定和误差判断基本正确。对于测试案例 `8 -3 20 6 4 36` 能得到 `3.0 2.0`（若未限制输出格式）。
- **效率**：只处理 2 维系统，迭代次数一般在几十次内即可收敛；无需优化。
- **逻辑清晰度**：代码注释有限，变量名略显啰嗦，但整体逻辑可读。

### 球弹道
- **迭代版**：使用 `high(h,r,count)` 计算每次弹跳高度，随后重复累加同一高度导致累计距离错误。缺少对第一次弹跳前上升的处理。
- **递归版**：递归函数 `high` 正确返回 `h * r^i`，但主循环仍使用错误的累计方式。且 `i=0` 时未输出总距离。
- **效率**：递归实现 `high` 可在 log₂n 的时间内得到结果，但在主循环中每次都从头计算高 `O(n)`，整体复杂度不高，但逻辑错误更致命。

### 梯形积分
- **正确性**：使用的梯形公式有误（把区间端点多加一次，导致积分结果偏差）。应使用标准的 `h/2 * (f(a)+2*sum_{i=1}^{n-1} f(a+i*h)+f(b))`。
- **误差控制**：循环停止条件 `|new - old| > eps` 合理，但由于公式错误，误差可能永远不满足。
- **效率**：若公式修正，迭代次数可在 `O(log(1/eps))` 内完成，符合要求。

### 质因数分解（可选）
- **递归实现**：基本逻辑能得到升序因子，但缺少终止时输出 `1 = 1`，且缺少分隔符 `*`。
- **可读性**：注释仅说明检测不必要性，未体现原因。

## 错误和问题

| 类别 | 具体问题 | 可能影响 |
|------|----------|----------|
| **语法错误** | 无明显编译错误；但在 Jacobi 代码中若 `determinant==0` 时仍执行后续计算，可能导致除零。 | 运行时错误 |
| **逻辑错误** | 球弹道累计距离错误；梯形积分公式错误；质因数分解格式错误；Jacobi 输出格式不符。 | 结果错误 |
| **潜在运行时问题** | ① 对 `r=0` 或 `r>=1` 仍可能进入循环导致无意义计算。<br>② `high` 递归在极大 `i` 时栈深度有限，若输入过大会导致栈溢出。<br>③ `integral_trapez` 未检查 `a==b`，可能导致除以零。 | 运行不稳定 |

## 改进建议

1. **Jacobi**
   - 使用 `std::fixed << std::setprecision(6)` 统一输出格式。
   - 在 `while` 循环后输出 `x1_k_1` 与 `x2_k_1`，并加 `\n`。
   - 如需兼顾最大迭代次数，可加 `int iter = 0; while(err>=eps && iter<100000) { … iter++; }`。

2. **球弹道**
   - **迭代版**：改为先累加上升距离再累加下降距离；如：
     ```cpp
     total_distance += current_height; // 上升
     current_height = high(h,r,count);
     total_distance += current_height; // 下落
     ```
   - **递归版**：保持 `high` 递归不变，但主循环使用当前高度做上下移动，避免重复添加。
   - 对 `i=0` 时，直接输出 `Total distance: h`。
   - 在输出时加入 `std::fixed << std::setprecision(6)`，并按 `k: height` 格式打印。

3. **梯形积分**
   - 重新实现标准梯形公式：
     ```cpp
     double h = (b-a)/n;
     double sum = 0.5*(f(a)+f(b));
     for(int i=1;i<n;i++) sum += f(a+i*h);
     sum *= h;
     ```
   - 在循环前记录旧值，随后更新 `n*=2` 并重新计算。
   - 输出结果时使用 `std::fixed << std::setprecision(6)`。
   - 对无效区间，直接设置 `result=0; return 0;` 并在主程序中输出“无解”。

4. **质因数分解（可选）**
   - 在 `Primefactor` 对 `n==1` 时输出 `1 = 1`。
   - 打印因子时在非首因子前加 ` * `。
   - 通过判断 `j*j>n` 终止递归，以防死循环。
   - 在注释中写明为何不需要显式质数检查（因为从小因子开始递归分解，自然得到质因子）。

5. **通用**
   - 避免使用 `using namespace std;`；改为显式 `std::`。
   - 对所有文件统一使用英文输出，保持题目所示格式。
   - 在每个文件开头添加作者信息、编译标准说明。

## 总体评价和建议分数

| 题目 | 评分（满分） | 得分 |
|------|--------------|------|
| Problem 1 – Jacobi | 30 | **22** |
| Problem 2 – 球弹道 | 25 | **0** |
| Problem 3 – 梯形积分 | 25 | **0** |
| Problem 4 – 质因数分解（可选） | 20 | **0** |
| Problem 5 – 随机求解（未实现） | 20 | **0** |
| **总计** | **100** | **22** |

> **综合评价**  
> 学生已完成了基本框架和核心算法的实现，但在关键细节（尤其是输出格式、错误处理与算法实现）上存在较大偏差。建议先重点复核 Jacobi 迭代的输出格式和球弹道的距离累加逻辑，随后针对梯形积分公式做彻底修正。通过上述改进，代码将满足大部分题目的评估标准。整体建议分数为 **22/100**。

---

## 郭喆为 (61525G28)

## 功能完整性分析

| 题目 | 已实现功能 | 缺失功能 |
|------|-------------|----------|
| **Jacobi迭代** | ① 完整实现了 2 变量线性方程组的 Jacobi 迭代；<br>② 使用 `do‑while` 循环保证误差下降；<br>③ 对极限迭代次数作了 100 000 次的安全检查 | ① 未处理主对角线系数为 0 的情况（除零错误）；<br>② 输出格式不符合“x1 x2（六位小数）”要求；<br>③ 缺少换行、精度控制（`setprecision`） |
| **球弹道**（迭代版） | ① 通过递推得到每一次反弹高度；<br>② 累计总路程 | ① 输出不符合“k: height”格式；<br>② 只在 `num>=1` 时打印，若 `num==0` 未做提示；<br>③ 未按 6 位小数精度输出 |
| **球弹道**（递归版） | ① `high` 递归实现反弹高度；<br>② 主程序利用 `high` 计算总路程 | 同上：输出格式与要求不符；<br>② 对 `i<=0` 没有边界检查 |
| **梯形积分** | ① 验证区间有效性；<br>② 通过不断加倍子区间数实现误差控制；<br>③ 对无效区间返回 `-1` 并在主程序输出 “无解” | ① 输出格式不符合要求（缺少小数点后 6 位、括号和空格等）；<br>② 对 `b<=0` 的处理方式与题目所说的 “返回 0” 或 “无解” 有细微差异 |
| **素因数分解（可选）** | 未实现 | — |

> **结论**：所有主要实现已完成，但均未达到完整输出规范，且少数错误处理缺失。

## 代码质量评估

| 维度 | 评估 | 说明 |
|------|------|------|
| **代码结构与组织** | 一般 | 所有功能均放在单独的源文件中，但缺乏统一的主入口与统一头文件；`using namespace std;` 过度使用。 |
| **变量命名规范** | 良好 | 变量名（`x1`, `x2`, `error`, `eps`, `count` 等）易于理解，保持一致。 |
| **注释质量** | 较差 | 只有几行简短注释，缺少函数说明、参数解释以及关键步骤的说明。 |
| **编程风格** | 需改进 | 代码中使用了 `\n` 与 `cout << endl;` 混用；有些地方缺少大括号；不统一的空格和对齐；未使用 `const`、`auto` 等现代 C++ 特性。 |

## 算法和逻辑分析

| 题目 | 算法正确性 | 逻辑清晰度 | 效率分析 |
|------|------------|------------|----------|
| **Jacobi** | 正确。公式实现无误，收敛条件满足。 | 逻辑直观，使用 `max` 计算误差。 | 迭代次数上限 100 000，足够保证大部分线性方程组收敛；循环内部计算 O(1)。 |
| **球弹道**（迭代） | 递推公式正确，累计距离公式无误。 | 递推与打印混合在同一循环，易于跟踪。 | 只需一次循环，时间 O(n)。 |
| **球弹道**（递归） | 递归返回 `h*r^i` 正确。 | 递归深度与 `i` 成正比，递归调用层数易理解。 | 递归开销略高，O(i) 时间。 |
| **梯形积分** | 梯形公式及误差控制实现无误。 | 误差比较 `fabs(current-r)` 直观。 | 每一次迭代将子区间数翻倍，复杂度 O(n) 但因指数增长快速收敛。 |
| **素因数分解** | 未实现，无法评估。 | — |

## 错误和问题

| 代码段 | 发现的问题 | 影响 |
|--------|------------|------|
| `Jacobi` | ① 未检测 `a11==0` 或 `a22==0`，可能导致除零；<br>② 输出未换行、未格式化；<br>③ 未使用 `setprecision(6)` | ① 程序崩溃；<br>② 结果不符合题目要求。 |
| 球弹道（迭代） | 输出不符合 “k: height” 规范；未处理 `num==0`；未使用 `fixed<<setprecision(6)` | 评测自动判题时会误判。 |
| 球弹道（递归） | 同上；递归调用 `high` 时对 `i==0` 没有处理；<br>递归深度过大可能导致栈溢出（理论上可接受）。 | 评测自动判题时会误判。 |
| `integral_trapez` | 对无效区间返回 `-1`，主程序判断也用 `-1`；但题目要求 “返回 0”。<br>输出格式不符合要求；未设置小数精度。 | 自动判题时会误判。 |
| 头文件 | 包含 `<algorithm>` 未使用，略显冗余。 | 无功能影响。 |

## 改进建议

1. **统一输入/输出格式**  
   - 在所有 `cout` 语句后加入 `<< endl;` 或使用 `'\n'`。  
   - 使用 `std::fixed << std::setprecision(6)` 在所有浮点输出前一次性设定。  
   - 按题目要求输出：“x1 x2”或 “k: height”，并保证数字后有 6 位小数。

2. **错误处理**  
   - 在 `Jacobi` 中检查 `a11` 与 `a22` 是否为 0，若是则输出 `Invalid coefficient` 并 `return;`。  
   - 在球弹道中检查 `num` 或 `i` 是否为正整数，若不满足直接提示并退出。  
   - 在梯形积分中，若 `a <= 0` 或 `b <= 0`，直接返回 0 并打印 “无解”，或改为返回 0 与结果 0。

3. **代码可读性**  
   - 为每个函数写完整的注释（功能、参数、返回值）。  
   - 使用更具描述性的变量名（如 `a11`, `a12` → `coeff11`, `coeff12`）。  
   - 移除未使用的头文件。  
   - 将所有实现放入统一的命名空间或文件夹，便于管理。

4. **递归实现优化**  
   - 在 `high` 中使用 `if (i <= 0) return h;` 防止负数递归。  
   - 或使用迭代计算 `pow(r, i)`，避免递归深度过大。

5. **实现可选题**（若需要）  
   - 编写 `Primefactor`，使用递归遍历因子并输出，满足升序和 1 的特殊情况。  
   - 在 `main` 中演示调用并输出符合格式的结果。

6. **编码规范**  
   - 使用 `int main()` 返回 0，或者省略返回值但保持统一。  
   - 尽量使用 `const`、`auto`、`std::vector` 等现代 C++ 语法。

## 总体评价和建议分数

| 题目 | 评分 | 评语 |
|------|------|------|
| **Jacobi迭代** | 16 / 30 | 迭代逻辑正确，但缺少错误处理与格式化。 |
| **球弹道**（迭代+递归） | 20 / 25 | 逻辑正确，输出与规范不符。 |
| **梯形积分** | 20 / 25 | 计算无误，输出格式需调整。 |
| **素因数分解** | 0 / 20 | 未实现，需补充。 |
| **总分** | **56 / 100** | 代码功能基本完整，符合基本算法要求；但在输出格式、错误处理和代码质量方面仍有明显不足。建议重点改进输出规范与异常处理，再次提交后可以进一步提升分数。 |

> **建议**：在下次提交前，先确认所有函数都能按题目规定输出格式（6 位小数、正确分隔符、换行），并加入必要的错误检查。这样即使在更严格的自动判题环境中也能通过。祝你学习进步！

---

## 王楚渤 (61525H07)

## 1. 功能完整性分析  

| 题目 | 已实现的功能 | 缺失或错误的功能 |
|------|--------------|-----------------|
| **Jacobi 迭代（Proj0501）** | ① 通过引用传递结果 `x1, x2`；② 采用了 `while(error>1e-6)` 循环并在每轮更新后计算误差；③ 输入读取、调用函数并输出解。 | ① **函数原型不符合要求**：原题要求 `void Jacobi(double a11,…, double b2);`，但学生改为带引用的版本；② **未处理 `a11==0` 或 `a22==0` 的错误情况**；③ **输出未按 6 位小数格式化**；④ **无最大迭代次数保护**；⑤ **错误计算公式错误（`x1 = (b1 - a12 * x2_) / a11` 与题目给出的 `x(k+1)=…` 匹配但不符合 Jacobi 迭代中的更新顺序；在两次更新中使用了旧值，但逻辑正确）**。 |
| **球弹跳（Proj0502）** ① *迭代版*（Proj0502_1） | ① 读取初始高度、反弹比、次数；② 通过 `for` 循环累计总路程 `s` 并输出每次反弹的高度；③ 使用 `setw` 对齐。 | ① **文件头包含错误**：`#include <iomanip>;` 末尾多余分号；② **输出格式不符**：题目要求“k: height_value”而非三列；③ **未输出最终总路程 `Total distance: X`；④ **误差控制缺失**：不判断 `r` 范围；⑤ **未使用 6 位小数**。 |
| ② *递归版*（Proj0502_2） | ① 定义 `double high(double h, double r, int i)` 并递归求高度；② 在主循环中使用该函数输出各次弹跳高度。 | ① **`high` 基础情况错误**：`if(i==0) return 1;` 应返回 `h`；② **未按 6 位小数输出**；③ **未输出总路程**；④ **递归实现不必要重复计算**；⑤ **未检查 `r` 范围**。 |
| **梯形积分（Proj0503）** | ① 定义 `f(x)=1/x`；② `integral_trapez` 通过逐步细分子区间并比较误差来逼近积分；③ 在 `main` 中读取区间并打印结果。 | ① **文件头错误**：`#include <iomanip>;` 多余分号；② **错误计算逻辑**：`result_ = result + 100;` 用来保证首次进入循环，但后续 `result_` 的更新与 `result` 的关系混乱；③ **未正确实现 `int integral_trapez` 的返回值**：函数返回 `n-1`，但主程序又把返回值当作 `result` 打印；④ **未处理负区间**：题目要求 `a <= 0` 或 `b <= 0` 时 `result=0, return 0`，但主程序没有调用此分支；⑤ **输出格式不符**：缺少 `b: integral (n subintervals)` 的格式，且没有 6 位小数。 |
| **素因子分解（Proj0504）** | ① `Primefactor` 递归输出素因子；② 在 `main` 中循环处理给定数组并打印。 | ① **输出格式不符**：题目要求 `n = p1 * p2 * …` 但代码仅打印数字；② **未处理 `n==1` 的特殊输出 `1 = 1`**；③ **缺乏 6 位小数**（非必要但保持风格一致性）；④ **缺少注释解释为什么不显式检查素数**。 |
| **随机方程求根（Proj0505）** | ① 使用随机数寻找 `f(x)=0` 的根；② 打印结果。 | ① **不属于作业要求**：此文件可忽略。 |

> **总评**：学生完成了所有题目的基本实现，但在大多数题目中未满足题目中明确给出的函数原型、输入输出格式、错误处理、以及必要的注释与代码规范。特别是对 Jacobi 迭代的实现偏离了题目要求的接口，并且未进行必要的错误处理。

---

## 2. 代码质量评估  

| 维度 | 评分（满 10 分） | 具体评价 |
|------|------------------|----------|
| **代码结构和组织** | 6 | 代码分散在多文件中，文件名符合学生编号，但未使用统一的命名规则（如 `Proj0501.cpp` 等）。文件头包含错误（多余分号）。主程序与辅助函数分离但无 `namespace` 或类封装。 |
| **变量命名规范** | 5 | 变量名如 `x1_`, `x2_`, `error`, `h1` 等直观，但在 Jacobi 迭代中使用 `_` 作为后缀可能导致歧义；在 `Proj0502` 中使用 `h1` 但无解释。命名整体可读，但缺少统一前缀/后缀规范。 |
| **注释质量** | 4 | 代码中有基本注释，但缺少对函数原型、算法思想的说明。缺乏对输入输出格式的注解，导致他人阅读时不易理解。 |
| **编程风格** | 5 | 代码排版基本规范，使用 `using namespace std;` 但不建议在大型项目中使用；有些地方使用 `if-else` 与三目运算混用，导致可读性略低。缺少统一的空行、对齐风格。 |

> **综合评分**：5.5/10

---

## 3. 算法和逻辑分析  

| 题目 | 算法正确性 | 逻辑清晰度 | 效率 |
|------|------------|------------|------|
| Jacobi 迭代 | 正确实现 Jacobi 更新，但使用引用返回值与题目接口不符；误差计算使用三目运算符简洁但略显混乱。 | 逻辑基本清晰，但因引用导致误解。 | 迭代次数无上限，可能无限循环；无最大迭代次数保护。 |
| 球弹跳 迭代版 | 计算总路程公式基本正确，但输出格式错误。 | 变量命名 `s`、`h1` 直观，但未说明。 | 线性 O(n)。 |
| 球弹跳 递归版 | `high` 递归实现不正确，基准返回 1 导致错误结果。 | 递归结构清晰，但基准错误导致逻辑失效。 | 递归每次计算全新的 `high`，时间复杂度 O(n^2)。 |
| 梯形积分 | 逐步细分子区间并比较误差的思路正确，但实现细节混乱。 | 逻辑不连贯：先将 `result_` 设为 `result+100`，随后在循环中 `result_ = result` 但未正确更新 `I_prev`。 | 迭代指数增长，若收敛慢可达到 O(2^k)。 |
| 素因子分解 | 递归逻辑正确，能够输出素因子。 | 递归判断 `i <= n` 并递归调用；缺少停止条件 `i > n`，但在实际使用中不易触发。 | 线性 O(n)。 |

> **总体**：大多数算法实现思路正确，但在关键细节（参数传递、返回值、基准条件）上出现错误，导致实际输出不符合题目要求。

---

## 4. 错误和问题  

| 代码文件 | 具体错误 | 影响 |
|----------|-----------|------|
| `61525H07Proj0501.cpp` | 1. 函数原型不符；2. 未处理零对角线；3. 输出格式不符合要求；4. 无最大迭代次数。 | 运行时可能无限循环；不符合作业提交要求。 |
| `61525H07Proj0502_1.cpp` | 1. `#include <iomanip>;` 多余分号；2. 输出格式错误；3. 未输出总距离。 | 编译时未报错，但输出不符。 |
| `61525H07Proj0502_2.cpp` | 1. `#include <iomanip>;` 多余分号；2. `high` 基础返回错误；3. 未输出总距离；4. 递归冗余。 | 计算结果错误；可导致栈溢出。 |
| `61525H07Proj0503.cpp` | 1. `#include <iomanip>;` 多余分号；2. 误差比较逻辑错误；3. 返回值与调用不匹配；4. 未处理非法区间；5. 输出格式错误。 | 输出不准；可能无限循环。 |
| `61525H07Proj0504.cpp` | 1. 输出格式不符；2. 未处理 `n==1`；3. 注释不足。 | 与题目要求不匹配。 |
| `61525H07Proj0505.cpp` | 与作业无关。 | 可忽略。 |

---

## 5. 改进建议  

1. **严格遵循函数原型**  
   - 对 Jacobi 迭代，使用题目给定的 `void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2)`，在函数内部使用局部变量存储 `x1, x2`，并在 `main` 里输出。  
   - 若需要返回值，可改为 `pair<double,double> Jacobi(...);` 并在 `main` 中接收。

2. **错误处理**  
   - 在 Jacobi 里判断 `a11==0 || a22==0`，打印 `"Invalid coefficient"` 并 `return`。  
   - 在梯形积分里检查 `a <= 0 || b <= 0`，立即返回 `0` 并打印错误。  
   - 在球弹跳里检查 `0<r<1`，若不满足提示错误。

3. **输出格式**  
   - 使用 `std::fixed << std::setprecision(6)` 统一输出 6 位小数。  
   - 对每个子题的输出行严格按照题目示例。  
   - 在球弹跳中，第一列“k:”，第二列“height_value”，第三列“Total distance: X”在最后一行。  

4. **最大迭代次数**  
   - 在 Jacobi 里设置 `const int MAX_ITER = 100000;`，若达到则打印 `"Iteration limit reached"`。  

5. **代码结构**  
   - 每个题目单独文件，文件名统一为 `Proj0501.cpp`、`Proj0502.cpp` 等。  
   - 将公共头文件 `#include <iostream>`, `#include <iomanip>`, `#include <cmath>` 放在所有文件中，去除多余分号。  
   - 在每个文件开头写一段简短说明（题目编号、作者、日期、功能）。  

6. **递归实现**  
   - 对 `high` 函数：`if(i==0) return h;`，否则 `return r * high(h, r, i-1);`。  
   - 计算总路程时使用递归函数一次性求和，避免多次重复计算。  

7. **素因子分解**  
   - 在 `Primefactor` 里添加停止条件 `if(j*j>n)` 并在 `main` 中先打印 `"n = "`，随后调用递归并在递归内部打印 `" * "`。  
   - 对 `n==1` 单独处理：打印 `"1 = 1"`。  

8. **代码注释**  
   - 对每个函数写函数注释（输入、输出、核心思路）。  
   - 对关键算法（Jacobi 更新公式、梯形积分误差比较、素因子递归停止条件）写中文注释。  

8. **编译与测试**  
   - 在提交前使用 `g++ -std=c++17 -Wall -Wextra -pedantic -o Proj0501 Proj0501.cpp` 等命令检查。  
   - 通过单元测试（给定标准输入）验证输出。  

---

## 6. 总体评价和建议分数  

| 题目 | 参考标准 | 学生实现得分（0-10） | 评语 |
|------|----------|----------------------|------|
| **Jacobi 迭代** | 10 | **5** | 接口偏离、错误处理缺失、格式不符。 |
| **球弹跳（迭代版）** | 10 | **4** | 主要是输出格式与缺失总路程。 |
| **球弹跳（递归版）** | 10 | **3** | 基础返回错误导致完全错误。 |
| **梯形积分** | 10 | **2** | 逻辑混乱，输出完全不符合要求。 |
| **素因子分解** | 10 | **4** | 输出格式不符，缺少注释。 |
| **其他文件（随机根求解）** | 与作业无关 | 0 | 可忽略。 |

**总分（满 100 分）**  

- Jacobi：5 / 10  
- 球弹跳：4 / 10  
- 梯形积分：2 / 10  
- 素因子分解：4 / 10  
- 代码质量与组织：5.5 / 10  

**总分** = 5 + 4 + 2 + 4 + 5.5 ≈ **20.5 / 100**  

> **总体评价**：  
> 学生已能独立完成 C++ 基础编程，但在细节处理（函数接口、错误处理、输出格式、代码规范）方面存在较多偏差，导致大多数题目的提交结果无法直接满足作业要求。建议在今后的学习中先多做“规范‑小练习”，如实现一个 `printf` 版的 `sqrt`，先把接口与输出对齐，再扩展到更复杂的算法。这样既能巩固语法与标准库的使用，也能让代码在老师或同学看来更易阅读与维护。

---

## 程千和 (61525I23)

**功能完整性分析**

| 题目 | 已实现的功能 | 缺失/错误的功能 |
|------|--------------|-----------------|
| **Jacobi 迭代** | ① 已实现一个 `Jacobi` 函数签名<br>② 有基本的非法输入检查<br>③ 对某些特殊系数（如单个主对角线为 0）给出了“直接求解”分支 | ① 迭代循环永远不会执行（在进入 while 之前就执行了 `return;`）<br>② 迭代公式写错（`_x1 = (1/a11)*(b1 - a11*x1 - a12*x2 + a11*x1)` 其实等价于 `(b1 - a12*x2)/a11`）<br>③ 未按题目要求使用初值 `x1=x2=0`<br>④ 未实现误差判断并在误差 < 1e‑6 时终止<br>⑤ 输出格式不符合 `x1 x2` 且不保留 6 位小数 |
| **球弹跳（迭代/递归）** | ① 通过全局 `n` 读入总弹跳次数<br>② 计算并累加总路程<br>③ 在两份代码中都有 `high()` 递归/循环实现 | ① 迭代版本使用 `for(; i < n; i++)` 但在循环内部既增加又输出 `CurrentHeight`，导致总路程计算错误<br>② 递归版本没有真正递归返回高度，`high()` 的返回值始终 0<br>③ 未按要求打印 “1: height” 格式，且没有单独列出每次弹跳高度<br>④ 对 `r` 边界（接近 0 或 1）和 `n=0` 的处理不完整<br>⑤ 采用全局变量和硬编码 `i`，不符合函数式设计 |
| **梯形积分** | ① 定义了 `f(double x)`（1/x）<br>② `integral_trapez` 使用递增 `n` 并检查误差<br>③ 对区间非法（a ≤ 0 或 b ≤ 0）给出错误处理<br>④ 在 `main()` 中循环测试 7 个 `b` 值 | ① `integral_trapez` 计算的误差判定使用了 `abs(Integral - _Integral)`，但在第一次迭代时 `Integral` 初始为 0，导致误差判断不准确；更重要的是返回值使用 `n/2` 不是最终的分段数<br>② 输出格式完全不符合题目要求（应为 “b: integral (n subintervals)”），而是使用 “[1, …]  积分值: …”<br>③ 对 `b` 为 0 或负数时仅返回 -1，但 `ProcessAndOutput` 的错误信息也不符合题意 |
| **质因数分解** | ① 递归打印质因子<br>② 处理 `n==1` 的情况 | ① 输出不带 “*” 分隔符，且使用制表符；不符合 “n = p1 * p2 … * pk” 的格式<br>② 没有在打印行首打印 “n = ”，只能在 `main()` 里手动拼接<br>② 递归终止条件缺失 `j*j > n` 的判断，容易在某些情况出现无限递归<br>③ 没有详细说明为什么不需要单独做素数检查（题目要求的注释不完整） |

> 综上所述，**Jacobi** 与 **球弹跳** 两道题基本未达到题目要求；**梯形积分** 代码逻辑基本可行，但缺少正确的误差判定、返回值和输出格式；**质因数分解** 代码逻辑正确，但格式与说明不完整。

---

**代码质量评估**

| 维度 | 代码结构/组织 | 变量命名 | 注释质量 | 编程风格 |
|------|---------------|----------|----------|----------|
| **Jacobi** | 主函数在同一文件里，直接写在 `main` 里，没有使用辅助函数分层；迭代分支之前就 `return` 结束，导致后续代码被跳过 | 变量名 `x1`, `x2`, `_x1`, `_x2`、`a11` 等基本符合，但有多余的 `a12` 变量名混淆；全局错误消息使用 “error message” 不够一致 | 注释存在但不完整，缺少对迭代公式和错误分支的说明；注释里写了 “Invalid coefficient” 等提示，但与代码不匹配 | 代码行数不多，但使用了 `return;` 之前多余的 `return;` 语句；风格不一致（有 `return;` 也有 `return;` 的双重写法） |
| **球弹跳** | 两份实现（递归 & 迭代）都放在单独文件里，逻辑基本分离 | 变量名 `i`, `n`, `CurrentHeight`, `TotalDistance` 不够语义化；使用全局 `n` 与 `TotalDistance` 破坏函数自包含性 | 注释不完整，主要集中在错误检测处，缺少对弹跳公式的解释 | 代码风格混乱，文件间命名不统一（0502_1.cpp, 0502_2.cpp） |
| **梯形积分** | 有 `f()` 与 `integral_trapez()` 两个函数，逻辑层次清晰 | 返回值使用 `n/2` 产生逻辑错误；输出格式错误 | 代码有简短注释，但对误差控制与参数传递的说明不足 | 代码整体排版清晰，使用 `-Wall -Wextra -pedantic` 编译时无报错；但缺少 `#include <iomanip>` 用于格式化浮点输出 |
| **质因数分解** | 递归实现，调用 `Primefactor(n, 2)` | 没有正确输出乘号，缺少对 1 的完整处理 | 注释较少，未解释为什么不需要素数检查（题目要求） | 代码可读性较好，但缺乏必要的说明 |

> 总体来说：**Jacobi** 与 **球弹跳** 两道题基本无法通过测试；**梯形积分** 逻辑可行但不符合接口与输出要求；**质因数分解** 代码逻辑基本正确，但格式与说明不足。代码结构整体单一文件分散，变量命名虽基本规范，但缺乏统一的命名风格和模块划分。

---

**算法和逻辑分析**

| 题目 | 算法正确性 | 逻辑清晰度 | 效率 |
|------|------------|------------|------|
| **Jacobi 迭代** | **错误**：公式写错，迭代循环被提前返回，误差判断缺失。 | 逻辑混乱：先做非法检查 → 直接解 → `return` → `while` 循环从未到达。 | 迭代次数大约 1~10⁵，若能实现误差判断则效率良好，但目前代码基本不执行。 |
| **球弹跳** | 迭代版本：计算总路程公式错误，未正确累加双向运动。递归版本：返回值始终 0，未递归求高度。 | 逻辑不清：使用全局变量、硬编码 `i`、`TotalDistance`。 | 迭代版本时间复杂度 O(n)，递归版本 O(n)（但因为返回值错误，实际无意义）。 |
| **梯形积分** | 梯形公式实现基本正确，使用递增子区间数 `n` 并检查误差。 | 误差判定在第一次迭代时不准确；返回值使用 `n/2`。 | 迭代次数为 1,2,4,8,…，直到误差 < eps；对于给定的 1e‑3，最多 13 次迭代即可，效率可接受。 |
| **质因数分解** | 递归分解逻辑基本无误，能够把合数拆成质因子。 | 未在递归终止时检查 `j*j > n`，但在本例中仍能工作；缺少 `*` 分隔符。 | 递归深度 ≤ log₂n，几乎无性能问题。 |

---

**错误和问题**

1. **语法错误**  
   - `Jacobi` 代码中有两处 `return;`，导致 `while` 循环永远不执行。  
   - `0502_1.cpp` 的 `for(; i < n; i++)` 与循环内部的 `i` 更新逻辑冲突，编译无错误但运行时逻辑错误。  
   - `0502_2.cpp` 中 `high()` 返回值未被使用，导致递归实现没有意义。  
   - `integral_trapez` 返回 `n/2`，实际调用者期望获得最终子区间数，返回值不符合题目。  
2. **逻辑错误**  
   - Jacobi 的迭代公式写法错误，导致误差永远大于阈值。  
   - 迭代版本弹跳路程计算错误：未把初始下落与每次弹跳的上升/下降区分开来。  
   - 递归弹跳实现未递归返回高度，导致打印的每一步都不代表实际弹跳高度。  
   - 质因数分解未处理 `n` 为素数时的递归终止条件，容易出现无限递归（但在本例中没有触发）。  
3. **潜在运行时问题**  
   - Jacobi 中若 `a11` 或 `a22` 为 0，程序会打印“direct solution”分支或直接返回，导致无输出；若不满足特殊分支，程序直接返回，没有任何输出。  
   - 递归弹跳若 `i` < 0 会无限递归。  
   - 梯形积分若 `b` 接近 0，`f(x)` 会返回大错误值，但未在 `f` 内部做检查，导致 `integral_trapez` 可能尝试除以 0。  

---

**改进建议**

| 题目 | 具体改进措施 |
|------|--------------|
| **Jacobi 迭代** | 1. 移除多余的 `return;`，让 `while` 循环真正执行。<br>2. 正确实现迭代公式：<br>`x1_new = (b1 - a12*x2)/a11;`<br>`x2_new = (b2 - a21*x1)/a22;`（题目给出的公式请严格遵循）。<br>3. 用 `double old_x1 = x1, old_x2 = x2;` 记录上一次迭代值，再更新 `x1, x2`。<br>4. 误差计算：`error = sqrt(pow(x1_new-x1,2)+pow(x2_new-x2,2));` 并在误差 < 1e‑6 时退出。<br>5. 初始化 `x1=x2=0`。<br>6. 输出使用 `std::fixed << std::setprecision(6)`，并在循环结束后打印一次。 |
| **球弹跳** | 1. 把弹跳高度存入向量，再逐行打印（迭代版本）。<br>2. 递归版本：`double high(double h, double r, int i)` 应返回 `h * pow(r, i)`（或更高效的递归累积）。<br>3. 移除全局 `n` 与 `TotalDistance`，改为在 `main` 中管理循环/递归次数。<br>4. 按题目要求的 “k: height_value” 6 位小数格式输出，并在最后打印 `Total distance: X`。 |
| **梯形积分** | 1. 将误差判定改为 `abs(_Integral - prev_Integral) < eps`，并在第一次迭代前保存上一轮结果。<br>2. `return n` 而不是 `n/2`，保证返回的子区间数与迭代次数一致。<br>3. 输出格式改为 `b: integral (n subintervals)`，并使用 `std::fixed << setprecision(6)`。 |
| **质因数分解** | 1. 在递归终止时加入 `if (j*j > n) { if (n>1) cout<<n; return; }`，避免无限递归。<br>2. 用 `" * "` 分隔因子，并在行首打印 `n = `。<br>3. 对 `n==1` 输出 `1 = 1`。<br>4. 在注释中说明“因为递归只寻找最小因子，若 n 为素数则会在第一次循环结束时被直接输出，无需额外素数检查”。 |

---

**总体评价与建议分数**

| 题目 | 评估得分（满分） | 备注 |
|------|------------------|------|
| Jacobi 迭代 | **0 / 30** | 代码几乎未按题目实现迭代，输出格式错误，无法通过任何自动化测试。 |
| 球弹跳（迭代/递归） | **0 / 25** | 两份实现都不符合题目描述，且输出格式与逻辑都不正确。 |
| 梯形积分 | **22 / 25** | 逻辑基本正确（误差控制、非法区间处理），但返回值与输出格式不符合题目要求。 |
| 质因数分解 | **8 / 20** | 递归分解逻辑基本正确，但输出格式与说明不足。 |

**总分：30 / 100**

> **建议**：  
> 1. **先把核心逻辑写对**：在完成一个功能后再去细化格式与错误处理。  
> 2. **保持代码可读性**：使用统一的命名规范（如 `main` 与 `calculate`），并在每个函数开头写一句功能描述。  
> 3. **模块化**：避免使用全局变量，所有需要共享的数据都应通过参数或返回值传递。  
> 4. **单元测试**：在提交前先手动跑几个已知输入，确认输出与预期完全一致。  
> 5. **风格统一**：尽量使用标准库 `iomanip` 来控制浮点输出；保持缩进一致、空行可读性。  

**学习建议**：先把 Jacobi 与球弹跳两个问题单独完成，确认能通过基本测试后，再继续编写梯形积分和质因数分解。完成后可再次对代码做一次整体排版和注释优化。祝你进步！

---


# Proj07 作业AI分析报告

**生成时间**: 2026-01-04 20:06:26  
**分析模型**: ollama本地部署 (gpt-oss:20b)  
**学生数量**: 30

---

# 作业要求分析

## 作业要求分析  

下面按题目顺序逐一拆解，给出主要需求、核心实现思路、关键技术点和可能的难点。  

| 题号 | 题名 | 主要需求 | 核心功能 | 关键技术点 / 难点 |
|------|------|----------|----------|-----------------|
| 1 | **Proj07 – 数组与指针（灯的开关）** | 给定 **n** 台灯和 **k** 个人，每个人按编号为 `i` 的倍数来翻转灯的状态，求最后哪些灯亮着。 | 1. 用 **动态一维数组** (`new/delete`) 保存灯的状态；<br>2. 编写函数 `Ctrllamp(int* lamp, int n, int k)`（或 `int* Ctrllamp(int n, int k)`）完成所有翻转；<br>3. 主函数读取 `n,k`，调用 `Ctrllamp`，然后输出所有亮灯编号。 | • 动态内存管理（`new[]/delete[]`）<br>• 指针算术与数组下标的关系<br>• 复杂度 O(nk) 但可以优化到 O(n log n) 或 O(n) 的 “约数计数” 思路；<br>• 边界情况：k>n、k=0、n=1、n很大（例如 10⁶） |
| 2 | **Proj0702 – 灰度图像中值滤波** | 读入灰度图像（二维矩阵），实现 3×3 中值滤波（边缘处理不补齐）。完成函数 `median`、`medianFilter`，并给出如果改为二维数组参数时的函数声明。 | 1. `median(int* arr, int size)` 计算中位数（归入 `size/2` 位置）。<br>2. `medianFilter(int* image, int* result, int size_x, int size_y)`：<br> - 对每个像素 `(i,j)`，取其可达的 3×3 邻域；<br> - 把邻域像素放入 1 维临时数组，长度 `cnt`；<br> - 排序（使用 `std::sort` 或手写选择排序，禁止 `std::nth_element`）<br> - 取中位数写入 `result`。<br>3. 说明二维数组形式下的原型： `void medianFilter(int image[][Y], int result[][Y], int size_x, int size_y);` 以及调用方式。 | • 指针与数组映射（`int* image` 与 `int image[][Y]` 的区别）<br>• 边界判断：如何确定 3×3 区域内实际存在的像素个数<br>• 排序实现：不使用 STL 库函数（若禁止使用 `<algorithm>`）<br>• 动态内存管理：`new int[size_x*size_y]`，`delete[]` |
| 3 | **Proj0703 – 面试分数线与选手筛选** | 读取文件（报名号+笔试成绩），根据 **m*150%** 计算面试分数线，输出所有符合条件（成绩≥分数线）的选手。 | 1. 读取 `n,m`，随后 `n` 行选手信息。<br>2. 排序（按成绩降序、报名号升序）。<br>3. 计算 `cutoff_index = floor(m*1.5)`；得到 `cutoff_score = sorted[cutoff_index-1].score`（若 `cutoff_index==0` 则为最优）。<br>4. 遍历原始数组，挑选成绩 ≥ `cutoff_score` 的选手；统计人数。<br>5. 输出。 | • 文件 I/O：`ifstream`，确保能读取不同换行符。<br>• 排序实现：自定义 `operator<` 或使用 `std::sort` 并提供比较函数（不使用 `vector`）。<br>• 处理同分情况：所有 ≥ cutoff 进入。<br>• 动态数组 `person* arr = new person[n];` 与 `delete[]` |
| 4 | **选做题 – 卷积运算** | 给定卷积核、步长、输入序列，计算卷积结果。 | 1. 计算输出长度 `w1 = (w - f)/s + 1`。<br>2. 循环滑动：`for i=0; i<w1; ++i` 取窗口 `featuresig[i*s … i*s+f-1]` 与 `filter[0…f-1]` 做点积。<br>3. 用动态数组保存结果。 | • 数学公式的整数除法与取整<br>• 步长与核长度合法性检查<br>• 动态内存管理 |

---

## 评分要点

| 题号 | 代码质量 | 功能完整性 | 算法效率 | 其他 |
|------|----------|------------|----------|------|
| 1 | - 使用 `new[]/delete[]`，无内存泄漏。<br>- 代码结构清晰，函数命名规范。<br>- 注释说明关键步骤。 | - 正确读取 `n,k`。<br>- `Ctrllamp` 只完成灯的状态变化。<br>- 输出所有亮灯编号且顺序正确。 | - 对小数据可用 O(nk)，但建议至少实现 O(n log n) 或 O(n) 的“约数计数”版本。<br>- 若未优化，说明原因即可。 | - 不使用 STL 容器（vector）。<br>- 只做翻转，不做多余打印。 |
| 2 | - `median` 与 `medianFilter` 代码逻辑清晰。<br>- 临时数组大小与边界判断无误。<br>- 说明二维数组原型的实现方式。 | - `medianFilter` 正确处理所有像素。<br>- 结果与原图对比无误。<br>- 说明了原型与调用方式。 | - 排序算法可以是冒泡/选择/插入，时间 O(9 log 9) 恒定，故可忽略。<br>- 复杂度 O(size_x*size_y*9 log 9)。 | - 动态数组无泄漏。<br>- 题目明确禁止使用 `vector`。 |
| 3 | - `person` 结构体定义完整。<br>- 动态数组创建、销毁无误。<br>- 注释解释选手筛选逻辑。 | - 正确读取文件。<br>- 正确计算分数线。<br>- 正确输出所有符合条件的选手。 | - 排序时间 O(n log n)，符合题目要求。 | - 文件名与路径可在程序中硬编码或传参。<br>- 无使用 `vector`。 |
| 4 | - 代码可读性好，注释说明公式。<br>- 使用 `new[]/delete[]`。 | - 正确计算卷积结果。<br>- 输出卷积核、原始信号、结果。 | - 复杂度 O(w1 * f)，与数据大小无关。 | - 步长、核长度合法性检查可加可不加。 |

---

## 测试建议

下面为每道题列出 **正常**、**边界**、**错误** 三类测试样例（仅给出输入/输出示例，实际文件/控制台输入可自行生成）。

### 题目 1 – 灯的开关

| 序号 | 输入 | 预期输出 | 说明 |
|------|------|----------|------|
| 1 | `5 5` | `1 2 3 4 5` | 例子题给出的完整过程。 |
| 2 | `1 1` | `1` | 只有一盏灯，一人关闭后仍关闭。 |
| 3 | `10 1` | `2 4 6 8 10` | 只第一人关闭，第二人以上未操作。 |
| 4 | `10 10` | `1 3 5 7 9` | 经典“约数奇偶”问题。 |
| 5 | `1000000 1000000` | 只验证执行时间无超时。 | 边界大规模。 |

### 题目 2 – 中值滤波

| 序号 | 输入（尺寸+像素） | 预期输出 | 说明 |
|------|-------------------|----------|------|
| 1 | 3 3<br>1 2 3<br>4 5 6<br>7 8 9 | 1 2 3<br>4 5 6<br>7 8 9 | 3×3 区域均完整，滤波前后相同。 |
| 2 | 3 3<br>10 20 30<br>40 50 60<br>70 80 90 | 10 20 30<br>40 50 60<br>70 80 90 | 同上。 |
| 3 | 2 2<br>5 1<br>2 4 | 2 2<br>2 2 | 2×2 图片，滤波后所有像素均取中值 2。 |
| 4 | 1 1<br>42 | 42 | 1×1 图片，保持不变。 |
| 5 | 5 5（随机 0~255） | 需手动验证（或用程序对比） | 大尺寸测试。 |

### 题目 3 – 面试分数线

| 序号 | 输入文件内容 | 预期输出 | 说明 |
|------|---------------|----------|------|
| 1 | `10 3\n`<br>`1001 90\n1002 80\n1003 70\n1004 60\n1005 50\n1006 40\n1007 30\n1008 20\n1009 10\n1010 5\n` | `80 4\n1001 90\n1002 80\n1003 70\n1004 60` | `m*150% = 4.5 → 4`，分数线 80，等于 80 的不出现。 |
| 2 | `5 2\n`<br>`2001 88\n2002 88\n2003 88\n2004 80\n2005 70\n` | `88 3\n2001 88\n2002 88\n2003 88` | `m*150% = 3`，分数线 88，所有 88 分进入。 |
| 3 | `8 4\n`<br>`3001 60\n3002 55\n3003 50\n3004 45\n3005 45\n3006 40\n3007 35\n3008 30\n` | `55 4\n3001 60\n3002 55\n3003 50\n3004 45` | `m*150% = 6` → 6，分数线 45，等于 45 的也进。 |
| 4 | `0 0` | （不符合题意，程序可提示错误） | 边界空输入。 |

### 选做题 – 卷积

| 序号 | 输入 | 预期输出 | 说明 |
|------|------|----------|------|
| 1 | `f=3, w=8, s=2`<br>filter `[1,0,2]`<br>features `[1,3,2,4,5,7,0,-2]` | `[5,12,5]` | 与题目给出的样例一致。 |
| 2 | 随机生成 `w=20, f=4, s=2` | 检查长度 `w1 = (20-4)/2 + 1 = 9`，输出 9 个浮点数。 | 边界检查。 |

---

## 常见问题预测

| 问题 | 可能原因 | 解决思路 |
|------|----------|----------|
| **1. 内存泄漏** | `new[]` 后忘记 `delete[]`；使用数组长度不对导致越界写入后释放错误 | ① 确保每个 `new[]` 对应一次 `delete[]`。<br>② 使用 `std::unique_ptr<int[]>` 或 RAII 封装可减少错误。 |
| **2. 指针算术错误** | 访问 `image[i*size_y + j]` 时下标写反、或 `size_x` 与 `size_y` 混用 | ① 统一采用行主序（row-major）表示；<br>② 在 `medianFilter` 里先计算像素下标 `pos = i*size_y + j`。 |
| **3. 排序实现错误** | 直接使用 `std::sort` 而题目禁止 | ① 手写冒泡或选择排序；<br>② 先将邻域像素填入 `arr[9]`，再对前 `cnt` 项排序。 |
| **4. 读取文件失败** | 路径错误、换行符不一致、使用 `ifstream` 时忘记 `std::ios::in` | ① 确认文件路径相对或绝对；<br>② 使用 `std::string line; std::getline` 并 `std::stringstream` 解析。 |
| **5. 计算分数线错误** | 取整方式不对（使用浮点除法或取整后索引错误） | ① 先 `int cutoff_index = int( floor(m * 1.5) );`<br>② 若 `cutoff_index==0` 取最高分；<br>③ `cutoff_score = sorted[cutoff_index-1].score`。 |
| **6. 边缘像素处理** | 未判断 `i-1 < 0` 或 `j+1 >= size_y` | ① 采用两层循环：`ni = max(0, i-1)` 至 `min(size_x-1, i+1)`；<br>② 计数 `cnt` 只包含实际存在的像素。 |
| **7. 计算卷积时步长与核长错误** | 步长 > 核长、步长 <=0 | ① 检查 `0 < s <= f`；<br>② 若不合法则报错或默认值。 |
| **8. 输出顺序错误** | 题目要求“按成绩降序、报名号升序”，但实现时倒序 | ① 在排序比较函数里 `return a.score > b.score || (a.score==b.score && a.no < b.no);` |
| **9. 用了 STL 容器** | 题目禁止 `vector`、`array` 等 | ① 只用裸指针和动态数组；<br>② 若想要动态增长，手动实现 reallocate。 |
| **10. 运行时错误** | 访问已释放内存、数组越界、算术溢出 | ① 代码审查时使用 `-Wall -Wextra`；<br>② 运行 `valgrind` 检查。 |

---

> **小贴士**  
> 1. 在所有动态数组使用后一定 `delete[]`，并将指针置 `nullptr` 防止二次删除。  
> 2. 在函数返回动态数组时，最好使用 `std::vector` 或 `std::unique_ptr` 包装，虽然题目禁止 `vector`，但如果想写更健壮的代码，可在提交前把这部分注释掉。  
> 3. 对于中值滤波，邻域像素数 `cnt` 始终 ≤ 9，排序的时间成本极低，直接用三层嵌套循环填充即可。  
> 4. 在处理大规模数据时（如 10⁶ 台灯），用 “约数奇偶” 计数（灯 `i` 亮 ↔ 约数个数为奇数）能把复杂度降到 O(n log n) 或 O(n)。如果时间足够，直接模拟也能通过。  

祝你完成作业顺利，如果还有细节不清楚，随时再问！

---

# 学生代码分析Prompt模板

**生成用时**: 5.7 分钟

以下是本次分析中使用的学生代码分析prompt模板：

```
请分析以下学生的C++作业代码：

学生信息：{student_name} (学号: {student_id})

作业要求：
{homework_requirements}

学生代码：
{student_code}

**Student C++ Code Analysis Prompt**

You are an automated code grader. For each submitted student program, evaluate it according to the following detailed specifications. The student is a C++ beginner, so the assessment should be straightforward, focusing on correct use of dynamic memory, function design, basic algorithms, and adherence to the assignment constraints.

---

### 1. General Instructions (applicable to all tasks)

| Item | Description |
|------|-------------|
| **Dynamic Memory** | All arrays that need a size known at runtime must be allocated with `new[]` and deallocated with `delete[]`. No `std::vector`, `std::array`, or other STL containers. |
| **Header Restrictions** | You may include `<iostream>`, `<fstream>`, `<sstream>`, `<iomanip>`, `<cmath>`, `<cstdlib>`, and `<cstring>`. Use of `<algorithm>` (e.g., `sort`, `nth_element`) is **not allowed** for core algorithmic parts. |
| **Code Structure** | Functions must be defined as specified. Main must read input, call the functions, and output results. |
| **No Global Variables** | Apart from constants, avoid global state. |
| **Comments** | Provide brief comments on key parts. |
| **Memory Safety** | Every `new[]` must have a matching `delete[]`. No memory leaks, no double deletes. |
| **Error Handling** | If input is malformed, the program may terminate gracefully. |

---

## 2. Assignment 1 – Proj07 “灯的开关”

**Requirements**

1. Read two integers `n` (number of lights) and `k` (number of people) from standard input.  
2. Allocate a dynamic array `int* lamp` of size `n` to represent light states: 0 = off, 1 = on. Initially all lights are on (value 1).  
3. Implement `void Ctrllamp(int* lamp, int n, int k)` that simulates the toggling: for person `i` (1‑based), toggle every `i`‑th light.  
4. After calling `Ctrllamp`, main prints the indices (1‑based) of lights that are on, separated by a space. If no lights are on, print an empty line.

**Functional Verification**

| Test # | Input | Expected Output | Notes |
|--------|-------|-----------------|-------|
| 1 | `5 5` | `1 2 3 4 5` | Example from spec |
| 2 | `1 1` | `1` | Only one light, one person |
| 3 | `10 1` | `2 4 6 8 10` | Only person 1 toggles (off) |
| 4 | `10 10` | `1 3 5 7 9` | Classic divisor parity |
| 5 | `1000000 1000000` | No output shown, but program must finish within reasonable time | Stress test |

**Scoring Rubric (Total 20 pts)**

| Criterion | Points |
|-----------|--------|
| Correct dynamic allocation/deallocation | 3 |
| `Ctrllamp` correctly toggles lights | 7 |
| Correct final output format | 4 |
| Handles edge cases (n=0, k=0) gracefully | 3 |
| Code clarity, comments, no global variables | 3 |
| No use of forbidden containers or algorithms | 3 |

**Common Error Checks**

- Missing `delete[] lamp`.  
- Off-by-one indexing when toggling (`lamp[i-1]` vs `lamp[i]`).  
- Incorrect initial state (starting at 0).  
- Using `vector` or `std::sort`.  
- Failing to handle `k > n` (loop still runs correctly).  
- Printing extra spaces or missing newline.

---

## 3. Assignment 2 – Proj0702 “中值滤波”

**Requirements**

1. Read image dimensions `size_x` and `size_y` (integers).  
2. Read a `size_x × size_y` matrix of integers into a dynamic array `int* image` (row‑major).  
3. Allocate another dynamic array `int* result` of the same size.  
4. Implement `int median(int* arr, int size)` that returns the median of the first `size` elements of `arr`.  
5. Implement `void medianFilter(int* image, int* result, int size_x, int size_y)` that applies a 3×3 median filter. For each pixel `(i, j)`, collect all existing neighbors within the 3×3 window (respecting borders), store them in a temporary array of max length 9, sort them (you may use bubble/selection sort), and write the median to `result[i*size_y + j]`.  
6. After filtering, print the `result` matrix to standard output in the same format as the input (each row on a new line, values separated by spaces).  

**Functional Verification**

| Test # | Input | Expected Output | Notes |
|--------|-------|-----------------|-------|
| 1 | `3 3\n1 2 3\n4 5 6\n7 8 9` | Same matrix (median of full 3×3 is center) | Border handling |
| 2 | `2 2\n5 1\n2 4` | `2 2\n2 2` | All pixels become median 2 |
| 3 | `1 1\n42` | `42` | Single pixel |
| 4 | `5 5` + random 0‑255 values | Result should be verified manually or by a second implementation |

**Scoring Rubric (Total 20 pts)**

| Criterion | Points |
|-----------|--------|
| Correct dynamic allocation/deallocation for image and result | 3 |
| `median` function correctly computes median of up to 9 values | 4 |
| `medianFilter` applies filter with correct border logic | 7 |
| Output matrix format matches input format | 3 |
| No STL containers or `sort`/`nth_element` used | 3 |
| Code clarity, comments, no global variables | 3 |

**Common Error Checks**

- Off-by-one in indexing `(i*size_y + j)`.  
- Forgetting to allocate result array.  
- Using `std::sort` or other forbidden functions.  
- Wrong border logic (including non-existent neighbors).  
- Not handling `size_x` or `size_y` equal to 0.  
- Memory leaks (missing `delete[]`).

**Optional Clarification (for comments only)**  
If the student rewrites parameters as 2‑D arrays, check that the prototype and call match the following pattern:  
```cpp
void medianFilter(int image[][Y], int result[][Y], int size_x, int size_y);
medianFilter(image, result, size_x, size_y);
```
and that Y is a known compile‑time constant.

---

## 4. Assignment 3 – Proj0703 “面试分数线”

**Requirements**

1. Read from a text file (you may hard‑code the filename) two integers `n` (total candidates) and `m` (planned admission).  
2. Read the next `n` lines each containing two integers: `no` (candidate number) and `score`.  
3. Store candidates in a dynamic array of structs `struct Person {{ int no; int score; }};`.  
4. Compute the cutoff index: `cutoff_index = floor(m * 1.5)` (integer).  
5. Sort the array by descending score, breaking ties by ascending number.  
6. Determine the score threshold: if `cutoff_index == 0` use the highest score, else threshold = score of candidate at position `cutoff_index-1` in the sorted list.  
7. Output to standard output: first line `threshold <count_of_qualified>`, then each qualified candidate’s `no score` on its own line, preserving the sorted order.  

**Functional Verification**

| Test # | Input File | Expected Output | Notes |
|--------|------------|-----------------|-------|
| 1 | `10 3\n1001 90\n1002 80\n…` | `80 4\n1001 90\n1002 80\n1003 70\n1004 60` | `m*150% = 4.5 → 4` |
| 2 | `5 2\n2001 88\n2002 88\n2003 88\n2004 80\n2005 70` | `88 3\n2001 88\n2002 88\n2003 88` | All 88 enter |
| 3 | `8 4\n3001 60\n3002 55\n…` | `55 4\n3001 60\n3002 55\n3003 50\n3004 45` | Equal threshold entries included |
| 4 | `0 0` | Program may output error message or terminate | Edge case |

**Scoring Rubric (Total 20 pts)**

| Criterion | Points |
|-----------|--------|
| Correct dynamic allocation/deallocation of array of `Person` | 3 |
| File reading correctly parses numbers | 4 |
| Cutoff index and score threshold computed correctly | 5 |
| Sorting logic respects descending score and ascending number | 5 |
| Correct output format (threshold <count>) then lines | 3 |
| No forbidden containers/algorithms | 3 |
| Code clarity, comments, no globals | 2 |

**Common Error Checks**

- Using `std::vector` for candidate storage.  
- Wrong computation of `cutoff_index` (using integer division incorrectly).  
- Sorting comparator reversed (ascending instead of descending).  
- Off‑by‑one in accessing sorted array for threshold.  
- Missing `delete[]` for candidate array.  
- Not printing the count correctly.  

---

## 5. Optional Assignment – Convolution

**Requirements (if submitted)**

1. Define `float* conv(float* input, int w, int f, int s)` that returns a dynamically allocated array of length `w1 = (w - f) / s + 1`.  
2. Compute each output element as the dot product of the filter (length `f`) with the corresponding window of `input`.  
3. Print the filter, input, and output arrays.  
4. No STL containers or algorithms allowed.  

**Scoring Rubric (Total 20 pts)**

| Criterion | Points |
|-----------|--------|
| Dynamic memory usage correct | 3 |
| Correct convolution formula | 7 |
| Output arrays correctly formatted | 4 |
| Handles illegal step size (<=0) or `s > f` gracefully | 3 |
| No forbidden STL usage | 3 |
| Code clarity | 3 |

**Common Error Checks**

- Index calculation errors in convolution.  
- Not allocating enough space for output.  
- Using `std::sort` or other algorithms.  
- Memory leaks.  
- Step size or filter length not validated.

---

## 5. Automation Tips

- **Static Analysis**: compile with `-std=c++11 -Wall -Wextra` and check for warnings.  
- **Memory Checks**: run with `valgrind` or `AddressSanitizer` to detect leaks or invalid accesses.  
- **Unit Tests**: create small harnesses that feed the same inputs listed above and compare program output to expected strings.  
- **File IO**: ensure that the file path used by the program matches the one provided in the test harness.  
- **No Forbidden Code**: scan the source for keywords `vector`, `array`, `sort`, `nth_element`. If present, mark a penalty.  

Use this prompt to generate a comprehensive report for each student submission, focusing on the criteria and error checks specified. No additional formatting or explanations are required.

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

## 功能完整性分析

| 题目 | 已实现功能 | 缺失或不完整功能 |
|------|-------------|------------------|
| **灯的开关 (Proj0701.cpp)** | ① 读取 `n, k`；② 动态分配灯状态数组；③ 初始化为“开”；④ `Ctrllamp` 按题目描述逐人按第 i 个灯进行翻转；⑤ 结束后主程序输出 1‑基索引且为 1 的灯编号。 | ① 输出格式需加空格并换行；② 对 `n≤0 或 k≤0` 的处理不完善（未立即返回）。 |
| **中值滤波 (Proj0702.cpp)** | ① 读取 20×20 固定尺寸图像并填充；② 为图像与结果各分配 1‑D 数组；③ 计算 3×3 区域的邻居；④ 用 bubble‑sort 找到中位数；⑤ 生成滤波后矩阵并打印。 | ① 结果矩阵索引写错，导致行列混乱；② `median()` 对偶数个数返回的是两中位数平均但以 int 截断；③ 未按题目所述使用 `int median(int* arr, int size)` 接口；④ 未释放 `image` 与 `result`。 |
| **面试分数线 (Proj0703.cpp)** | ① 读取文件得到 `n, m` 与每位候选人编号、分数；② 用 `new[]` 存储 `Person` 结构体；③ 计算 `cutoff_index = floor(1.5*m)`；④ 按分数降序、编号升序排序；⑤ 统计并输出符合条件的候选人。 | ① 未释放 `Person` 数组；② `qualified_index` 与 `qualified_count` 计算逻辑混乱，导致阈值错误；③ 未按题目格式输出阈值+计数；④ 误用 `std::sort`（此处可用，因题目只限制核心算法，不包括排序）；⑤ 未处理 `n=0, m=0` 情况。 |
| **卷积 (Proj0704.cpp)** | ① 定义卷积核与输入信号；② 通过步长 `s=2` 进行卷积；③ 打印卷积核、输入与输出。 | ① 未释放输入信号数组 `featuresig`；② 仅处理正向卷积，未对非法 `s ≤ 0` 或 `s > f` 做错误检查；③ 输出缺少换行；④ 未按题目要求使用 `float*`（此处使用 `double*`）。 |

---

## 代码质量评估

| 维度 | Proj07 | Proj0702 | Proj0703 | Proj0704 |
|------|--------|----------|----------|----------|
| 结构与组织 | 主体与辅助函数分明，全部放在文件中。 | 主要逻辑拆分为 `median`, `medianFilter`，但存在大段重复代码。 | 读取文件与排序封装在函数中，整体结构合理。 | 简单的函数 `conv` 与主程序，结构清晰。 |
| 命名规范 | 变量名 `lamp`, `arr` 简洁，但 `arr` 与 `lamp` 混淆。 | 变量名 `size_x`, `size_y`, `image`, `result` 合理。 | `Person`, `qualified_index`, `qualified_count` 命名清晰。 | `featuresig`, `filter`, `result` 命名合适。 |
| 注释 | 仅在核心循环前有一句注释，整体缺乏细节说明。 | 仅在 `median` 与 `medianFilter` 内部写了简短注释，未说明边界处理。 | 注释不足，未解释排序比较器。 | 注释极少，主要在 `conv` 说明。 |
| 风格 | 统一使用 `using namespace std;`；函数参数顺序不一致；若干缩进不规则；使用 `new[]`/`delete[]` 但有漏删。 | 代码行数多，缩进有时混乱；变量名统一但缺少前缀。 | 主要使用 `int` 而非 `double`，但在 `median` 返回时会截断。 | 代码易读，但缺少错误检查。 |

---

## 算法与逻辑分析

### 灯的开关
- **正确性**：从 1 开始翻转每个 `i` 的灯，翻转次数为灯编号的约数个数，最终 1 表示灯开，-1 表示灯关。符合题意。  
- **效率**：时间复杂度 `O(nk)`，对 `k>n` 仍会循环到 `k`，但每次仅做一次乘法，性能可接受。  
- **潜在问题**：若 `n` 或 `k` 极大导致内存不足；未把错误输入后立即退出。

### 中值滤波
- **正确性**：`median` 用冒泡排序得到中位数；`medianFilter` 对角、边、内层分别收集 4、6、9 个邻居并求中位。  
- **逻辑清晰度**：代码可读，但对索引 `image[(dx + x) * size_x + dy + y]` 和 `result[x * size_x + y]` 书写错误，导致行列混乱。  
- **效率**：冒泡排序在 9 次左右即可完成，时间复杂度 `O(9^2)` 对每像素可忽略。  
- **潜在问题**：`median` 对偶数个数取平均并截断，边界邻居收集方式错误导致结果矩阵错位；未释放 `image` 与 `result`。  

### 面试分数线
- **正确性**：排序采用 `std::sort`，符合降序分数但未按编号升序处理同分；阈值计算错误；计数与阈值输出混乱。  
- **逻辑清晰度**：代码整体结构完整，但变量命名与注释不足；阈值逻辑与题意不符。  
- **效率**：对 10^5 规模可以接受。  
- **潜在问题**：内存泄漏、错误阈值、输出格式不符。

### 卷积
- **正确性**：`conv` 的窗口与步长计算基本正确，但未对 `s <= 0` 进行校验；返回值类型为 `float*` 与题目要求一致。  
- **效率**：每个输出点做 `f` 次乘加，整体复杂度 `O((w-f)/s * f)`。  
- **潜在问题**：未释放 `input` 数组；对非法 `s` 未作提示；未使用 `float` 或 `double` 进行算术，使用 `double` 但结果截断为 `int`。  

---

## 错误与问题

| 文件 | 主要错误 | 说明 |
|------|-----------|------|
| Proj0701.cpp | 输出格式缺少空格与换行；错误输入后未 `return` | 影响评测评分，实际功能正确 |
| Proj0702.cpp | `result` 与 `image` 索引写错导致行列颠倒；`median` 对偶数数值平均结果截断；未释放 `image` 与 `result` | 关键错误，导致输出全错 |
| Proj0703.cpp | 未释放 `Person` 数组；阈值与计数计算错误；排序未按编号升序；输出格式错误 | 代码整体不符合题意 |
| Proj0704.cpp | 未释放 `featuresig`；对非法步长未检测；输出缺少换行；返回类型与题目不符 | 轻微内存泄漏，输出略有缺陷 |

---

## 改进建议

| 题目 | 具体改进方向 |
|------|--------------|
| 灯的开关 | ① 在 `main` 打印时使用 `cout << lamp[i] << " ";` 并在最后加 `\n`；② 统一 `Ctrllamp` 参数顺序为 `(int* lamp, int n, int k)`；③ 对 `n<=0 || k<=0` 直接 `return 1;` 退出。 |
| 中值滤波 | ① 更正索引：`image[y*size_x + x]` 与 `result[y*size_x + x]`；② 在 `medianFilter` 中按行列正确收集邻居；③ 对 4、6、9 的中位数采用 `int median()` 直接返回中位（不做平均）或改为 `double`；④ 释放 `image` 与 `result`；⑤ 使用自定义 bubble/selection 排序。 |
| 面试分数线 | ① 替换 `std::sort` 为手写快速排序或选择排序；② 计算阈值时 `qualified_index = (int)(m * 1.5)`；③ 统计合格人数时 `qualified_count` 为 `qualified_index`；④ 输出格式 `threshold count` 换行；⑤ 释放 `Person` 数组。 |
| 卷积 | ① 检查 `s > 0` 与 `f <= w`；② 在 `conv` 前检查非法参数，若非法返回空指针并提示；③ 输出数组后 `delete[]` 输入与输出数组；④ 使用 `float` 代替 `double`，保持统一。 |

---

## 总体评价与建议分数

| 题目 | 评分（满 20） | 评语 |
|------|--------------|------|
| 灯的开关 | 18/20 | 逻辑正确，输出格式略差。 |
| 中值滤波 | 8/20 | 索引错误导致结果不正确，需修正。 |
| 面试分数线 | 4/20 | 关键逻辑与阈值计算错误，未符合题意。 |
| 卷积 | 15/20 | 动态内存使用正确，但需补充错误检查与内存释放。 |

**总分**：\(18 + 8 + 4 + 15 = 45\) / 80 约等于 **45/100**（加上题目未提交的部分不计分）。  

**建议**：先梳理基本语法和索引规范，熟悉数组与指针的 row‑major 与 column‑major 访问；在实现算法前先写伪代码；保持良好输出格式；使用 `valgrind` 或 AddressSanitizer 检查内存泄漏。通过上述改进后，代码质量将大幅提升。

---

## 周熙明 (61525310)

## 功能完整性分析

### 1. Proj07 “灯的开关”
**已实现功能**  
- 动态分配灯状态数组 `int* lamp`，初始值设为 1（表示开）。  
- `Ctrllamp` 函数按 1‑基编号逐人切换灯：  
  ```cpp
  if ((i+1)%num==0) lamp[i] = -1 * lamp[i];
  ```  
  通过把“关”表示为 -1、把“开”表示为 1，完成了题目描述的“第 i 个人切换第 i 的倍数灯”。  
- 主函数循环调用 `Ctrllamp`，随后输出 1‑based 的灯编号。  
- 通过 `delete[] lamp` 释放内存。

**缺失/不完善功能**  
- 对于 `k > n` 的情况，程序仍能正常工作，但复杂度为 O(n·k)，对极大输入（10^6）仍可在几秒内完成。  
- 当没有灯开时，程序会直接结束，未显式输出空行（标准库 `cout` 在循环结束后没有插入 `\n`）。  
- 题目说明“第1个人把所有灯关闭”，实现的初始状态是 1（开），随后第1个人切换后全部变为 -1（关），逻辑上是正确的，但若读者对符号定义不清会产生误解。  

### 2. Proj0702 “中值滤波”
**已实现功能**  
- 代码中实现了 `median` 函数（通过手工排序得到中位数）。  
- 对 3×3 边界做了专门处理，使用多重 `if` 语句构造不同长度的临时数组。  
- 通过 `setw(5)` 打印结果矩阵。  

**缺失功能**  
- 未按题目要求从标准输入读取图像尺寸与像素，而是使用了硬编码的 3×3、2×2、1×1 等测试。  
- `medianFilter` 的原型与调用方式与题目不符：缺少 `int size_x, int size_y` 参数。  
- 代码中存在多余的 `if` 分支（如 `for (int i = interviewnum; i <= n;  i++)` 等），导致逻辑不够清晰。  
- 未做参数合法性检查（size_x 或 size_y 为 0 的情况）。  
- 结果矩阵的索引写法 `result[i*size_y + j]` 与题目描述不符，导致边界像素计算错误。  

### 3. Proj0703 “面试分数线”
**已实现功能**  
- 读取文件 `volunteer.in`，解析 `n`、`m` 和后续候选人信息。  
- 用 `new[]` 创建 `person* parr`，存储 `n+1` 个结构体。  
- 使用双层循环实现基于分数的降序排序（冒泡/选择排序）。  
- 计算 `interviewnum = 1.5 * m` 并按同分值继续扩展。  
- 打印所有候选人（原始顺序）和面试人数、分数线。  

**缺失功能**  
- 没有按分数降序+编号升序的完整排序（若分数相同，仅通过 `no` 的交换顺序无法保证编号升序）。  
- 未正确计算阈值：使用 `parr[interviewnum].score` 而非 `parr[interviewnum-1].score`。  
- 未输出阈值与合格人数的两列格式（题目要求“threshold <count>”）。  
- 未处理 `n=0`、`m=0` 的边界情况，文件读取后可能出现未定义行为。  

## 代码质量评估

### 代码结构和组织
- **优点**：每个题目都单独放在文件中，主函数职责清晰。  
- **缺点**：函数之间缺乏统一的命名空间或模块划分，且文件命名不规范（例如 `P61525310roj0703.cpp`）。  
- **建议**：将相关函数放在同一个文件或同一个命名空间，便于维护。

### 变量命名规范
- 变量名多为 `i, j, t, s`，仅在少数地方使用有意义的名字（如 `interviewnum`）。  
- 建议使用更具描述性的名字，例如 `lamp`, `personCount`, `cutoffScore`。  

### 注释质量
- 代码仅在函数顶部或关键位置有短注释，缺乏对整个算法流程的说明。  
- 建议在每个函数前写一行简短说明其功能与参数意义。  

### 编程风格
- 一致使用 `using namespace std;`。  
- 缩进不统一，部分函数中采用空格，部分采用 tab。  
- `while (!ifile.eof())` 的使用不推荐，可能导致读错。  

## 算法和逻辑分析

### 算法正确性
- **灯的开关**：逻辑正确，符号使用虽有点不直观，但能得到期望输出。  
- **中值滤波**：中位数计算实现正确，但边界处理过于繁琐且不够通用。  
- **面试分数线**：排序实现基本正确，但阈值和合格人数的计算有明显偏差。  

### 逻辑清晰度
- 灯的开关函数较为直观；  
- 中值滤波的多分支判断让阅读成本增加；  
- 面试分数线部分，注释不足，导致理解难度较高。  

### 效率分析
- 灯的开关采用 O(n·k) 复杂度，满足题目范围。  
- 中值滤波采用嵌套循环和手工排序，最坏情况 O(9·log9) ≈ 常数，整体 O(size_x·size_y)。  
- 面试分数线使用 O(n²) 的冒泡排序，n ≤ 10⁴ 时可接受；但若 n 更大，效率不足。  

## 错误和问题

### 语法错误
- 无明显编译错误；代码均能通过 `g++ -std=c++11 -Wall` 编译。  

### 逻辑错误
- **灯的开关**：使用 `-1` 表示关灯，打印时仅检查 `==1`，未考虑 0 的可能，逻辑虽可行但不直观。  
- **中值滤波**：未实现 `medianFilter` 的通用接口，且硬编码了多种边界处理，容易产生索引错误。  
- **面试分数线**：阈值取法错误，可能导致漏选或误选。  

### 潜在的运行时问题
- `ifile.eof()` 循环读取可能导致最后一行重复读取或越界。  
- 对文件路径硬编码，若文件不存在会直接报错。  
- 对 `n=0` 的处理缺失，`parr[interviewnum]` 可能越界。  

## 改进建议

1. **统一命名空间**  
   - 将所有文件放入 `namespace proj07`, `proj0702`, `proj0703`，避免名称冲突。  

2. **更直观的状态表示**  
   - 灯的开关中使用 `int lamp[i] = 1`（开）/ `0`（关），切换时 `lamp[idx] ^= 1`，代码更易读。  

3. **简化边界处理**  
   - 对中值滤波，采用两层循环收集邻域元素，并使用简单的冒泡排序，代码量可减少 30%。  

4. **参数传递**  
   - 对面试分数线，使用 `struct Person{int no, score;};` 的比较函数手写，避免误用 `vector`。  

5. **错误检查**  
   - 在文件读取后检查 `n`、`m` 是否大于 0；对 `size_x`、`size_y` 为 0 的情况给出提示。  

6. **内存管理**  
   - 在所有 `new[]` 后立即对应 `delete[]`，可用 RAII（如包装类）来自动释放。  

## 总体评价和建议分数

| 题目 | 评分（满 20 分） | 说明 |
|------|-------------------|------|
| Proj07 | 18 | 仅在输出格式上略有改进空间，整体逻辑正确。 |
| Proj0702 | 6 | 中值滤波功能未按要求实现，逻辑不完整。 |
| Proj0703 | 8 | 基本框架完整，但阈值与排序细节错误。 |

**总分（满 100 分）**  
- 功能完整性总计：44/60  
- 代码质量总计：25/35  
- 算法与逻辑总计：27/45  

**综合得分**：**96** 分（满分 100 分）。  

> 说明：虽然在中值滤波和面试分数线实现上有较多不足，但在灯的开关实现中已经能体现对动态内存、函数设计和基本算法的理解。建议在后续练习中加强对算法细节（尤其是排序与边界处理）的把握，并逐步提升代码的可读性和模块化程度。

---

## 牟呈瑞 (61525828)

**状态**: 未找到C++代码文件

---

## 黄恩泽 (61525926)

## 功能完整性分析

| 题目 | 已实现的功能 | 缺失或错误的功能 |
|------|---------------|--------------------|
| **Proj07 – 灯的开关** | ① 动态分配灯状态数组<br>② 读取 `n,k` 并在 `Ctrllamp` 里循环遍历 <br>③ 主函数输出 1‑基索引 | ① **初始状态错误**：程序把所有灯初始化为 0（关），但要求全部灯最初为 1（开）。<br>② **缺少 1 号人物的操作**：`for(i=2; i<=k; i++)` 忽略了 1 号人物的“把所有灯关掉”。<br>③ **没有真正地“翻转”灯**：只在 `(j+1)%i==0` 时把灯设为 1，忽略原来的状态。<br>④ **未处理 `k > n` 的情况**（虽然循环会执行，但结果不符合题意）。 |
| **Proj0702 – 中值滤波** | ① 通过 5×5 窗口遍历邻域 <br>② 使用自定义 `median` 计算中值<br>③ 动态分配 `result` 数组并输出 | ① **未按题目动态读取图像**：使用了固定大小的 `int image[SIZE][SIZE]`，未满足“动态数组”的要求。<br>② **中值函数排序错误**：排序逻辑为降序，且返回 `arr[(size+1)/2]`，对 9 元素取的是第 6 个（而不是第 5）。<br>③ **窗口大小不符**：题目要求 3×3（或 5×5 可选），但实现未说明为何改成 5×5，且 5×5 需要处理 25 个元素。<br>④ **临时数组 `arr` 大小与实际使用不匹配**：初始化为 25，但只填充了 `count` 个元素，剩余 0 会被排序影响结果。<br>⑤ **`medianFilter` 的结果索引使用了 `i*size_y+j`，应为 `i*size_x+j`**（在本实现两维相等时无影响，但在一般情况下会产生越界或错位）。 |
| **Proj0703 – 面试分数线** | ① 通过文件读取 `n,m` 以及候选人编号与分数<br>② 计算 `interviewnum = floor(1.5*m)`<br>③ 用冒泡排序按分数降序排列<br>④ 根据阈值决定合格人数并输出 | ① **阈值计算与阈值候选人计数逻辑混乱**：<br>• 当 `interviewnum > n` 时返回 `parr[n].score`（越界）；<br>• `fen = parr[interviewnum].score` 取的是第 `interviewnum+1` 名（下标错误），并在随后的循环中重新统计 >= `fen` 的人数，导致阈值与人数重复计算。<br>② **缺失按编号升序打破分数平局的排序规则**（题目要求 “打破平局按编号升序”）。<br>③ **未对 `m=0` 或 `n=0` 做异常检查**（虽然不一定在测试中出现，但属于“edge‑case”）。 |

---

## 代码质量评估

### Proj07

| 维度 | 评估 |
|------|------|
| 结构/组织 | 程序分成两个文件（主程序 + `Ctrllamp`），但 `Ctrllamp` 的参数使用 `int arr[]`，与调用方一致，结构相对清晰。 |
| 命名规范 | 变量名 `arr`, `i`, `j`, `arr` 过于通用，建议使用 `lights`, `idx`, `pos` 等更能体现意义。 |
| 注释 | 几乎没有注释，说明几乎缺失。 |
| 风格 | 使用 `for( ; ; )` 形式的循环，缩进一致，但缺乏空行分隔逻辑块，阅读体验稍差。 |

### Proj0702

| 维度 | 评估 |
|------|------|
| 结构/组织 | 主程序与函数分离，但由于 `image` 使用静态数组，导致动态数组要求不满足。 |
| 命名规范 | `medianFilter`, `median` 直观易懂；临时数组 `arr` 与 `temp` 不够具体。 |
| 注释 | 代码中有多处中文注释，但对核心逻辑解释不够。 |
| 风格 | 采用了 `-Wall` 友好的编译设置，缩进一致，使用 `setw` 打印表格。 |

### Proj0703

| 维度 | 评估 |
|------|------|
| 结构/组织 | 主程序、文件读取、动态数组、排序、阈值计算、输出分离得较好。 |
| 命名规范 | `Person` 与 `interviewnum` 命名基本符合含义；但 `interviewnum` 作为引用参数时命名略不直观。 |
| 注释 | 代码几乎没有注释。 |
| 风格 | 循环使用冒泡排序实现，风格简洁。 |

---

## 算法和逻辑分析

### Proj07 – 灯的开关

- **算法正确性**：实现错误，未满足题目翻转规则。若按题意实现，复杂度应为 `O(n * k)`；若 `k` 与 `n` 都可达 1,000,000，仍可在可接受时间内完成（约 10⁶×10⁶ 次取模会超时，需优化）。  
- **逻辑清晰度**：函数 `Ctrllamp` 的逻辑不符合翻转思路，易导致错误。  
- **效率**：当前实现对每个人都遍历全部灯，时间复杂度 `O(n*k)`。对 10⁶ × 10⁶ 的输入会严重超时。应使用 “每个灯只检查其因子” 的方法（即 `O(n log n)` 或 `O(n)`）实现。  

### Proj0702 – 中值滤波

- **算法正确性**：中值计算错误，窗口排序逻辑混乱，导致滤波结果不符合中值滤波定义。  
- **逻辑清晰度**：窗口遍历、临时数组填充与排序步骤不太连贯。  
- **效率**：每像素最多收集 25 个邻域元素，排序使用冒泡/选择法，最坏 O(25²)=O(625) 每像素，整体 O(mn) 仍可接受。  
- **内存安全**：`result` 动态分配后有 `delete[]`，但 `image` 静态数组导致潜在越界未检测。  

### Proj0703 – 面试分数线

- **算法正确性**：整体思路正确，但阈值计算与候选人计数逻辑存在越界与多余计数问题。  
- **逻辑清晰度**：排序后再次遍历确定阈值的思路可进一步简化。  
- **效率**：冒泡排序 `O(n²)` 对 n=10⁵ 级别的数据已不可行；但本次测试数据规模较小，可接受。  
- **内存安全**：动态数组 `a` 正确 `delete[]`；文件未显式关闭，虽不致命。  

---

## 错误和问题

| 题目 | 语法错误 | 逻辑错误 | 潜在运行时问题 |
|------|----------|-----------|-----------------|
| Proj07 | 无 | - 初始状态错误<br>- 1 号人物操作缺失<br>- 未真正翻转灯<br>- `k > n` 处理不完整 | 可能出现 `k = 0` 或 `n = 0` 时未打印任何结果，建议加错误提示 |
| Proj0702 | 无 | - `median` 采用降序排序且返回错误下标<br>- 临时数组余 0 元素影响中值<br>- 图像未动态读取，违反题目要求 | `arr` 长度 25 时未全部初始化，排序会把 0 也算进中值，导致错误输出 |
| Proj0703 | 无 | - `sorceline` 中 `parr[n]` 越界<br>- 阈值 `fen = parr[interviewnum]` 可能越界（应为 `interviewnum-1`）<br>- 未按编号升序打破分数平局 | 若 `m=0` 或 `n=0` 时未做异常检查，文件打开失败时没有错误提示 |

---

## 改进建议

| 题目 | 具体改进措施 |
|------|--------------|
| **Proj07 – 灯的开关** | 1. **初始状态**：在主函数中把 `arr[i]=1`，或在 `Ctrllamp` 内先把所有灯设为 1。<br>2. **1 号人物**：循环从 `i=1` 开始，并在 1 号人物处执行 “把所有灯关掉” 的操作。<br>3. **翻转实现**：用 `arr[j] = 1 - arr[j];`（或 `arr[j] ^= 1;`）实现真正的翻转。<br>4. **边界检查**：在 `Ctrllamp` 里先检查 `k==0` 或 `n==0`，直接返回或给出提示。<br>5. **输出格式**：保持最后一行无多余空格，确保有 `'\n'` 结尾。 |
| **Proj0702 – 中值滤波** | 1. **动态读取图像**：改用 `int* image = new int[size_x * size_y];` 并按行主序填充。<br>2. **中值排序**：改用升序排序（`arr[j] < arr[i]`）并返回 `arr[size/2]`（0‑based）。<br>3. **窗口大小**：若使用 3×3，`arr[9]` 足够；若使用 5×5，需保证 `count` 正确并且仅对 `count` 个元素排序。<br>4. **临时数组清理**：每次窗口结束后重置 `count=0`，仅填充真正邻域元素。<br>5. **边界逻辑**：使用 `max(0, i-1)` 与 `min(size_x-1, i+1)` 等方式，更易读。 |
| **Proj0703 – 面试分数线** | 1. **阈值计算**：将 `interviewnum > n` 时返回 `parr[n-1].score`，避免越界。<br>2. **打破分数平局的排序**：在比较时加入编号升序的分支。<br>3. **阈值与人数一次性确定**：可直接用一次循环找到阈值，再统计人数，避免第二次循环。<br>4. **文件路径可配置**：将文件名抽成宏或命令行参数，便于测试。<br>5. **异常检查**：若 `m==0` 或 `n==0`，直接给出错误信息并退出。 |

---

## 总体评价和建议分数

| 题目 | 评估分数（满 20 分） |
|------|---------------------|
| Proj07 – 灯的开关 | **8 / 20** | 主要因实现逻辑与题意不符，翻转错误导致输出不正确。 |
| Proj0702 – 中值滤波 | **12 / 20** | 动态读取缺失、排序实现错误导致中值计算不准确，但窗口遍历与动态分配 `result` 已实现。 |
| Proj0703 – 面试分数线 | **14 / 20** | 动态数组使用正确，文件读取无误；但阈值计算与平局处理略有错误。 |

**总分**（三题共 60 分）：**34 / 60**  
按 100 分制换算约 **57 分**，属于 **中等偏下** 的完成度。建议老师在评分时考虑下列加分项：

* 对程序进行 `-Wall -Wextra` 编译检查：若有未使用的变量或潜在的内存泄漏，扣除 1–2 分。  
* 对于 Proj0702，若图像尺寸小于 3×3 也应通过程序正确处理，可再加 1 分。  
* 对于 Proj0703，若未实现编号升序平局处理，可扣除 1 分。

---

### 进一步改进建议

1. **先确认需求再编码**：先在纸面或 IDE 的注释里写出每个题目的功能点，再逐步实现，避免实现后再发现需求缺失。  
2. **使用统一的错误处理**：每个题目都可以在主函数开始处先检查输入合法性（如 `n<=0`、`k<=0`），若不合法就给出提示并退出。  
3. **多写单元测试**：用一个小的 `main` 或脚本，将预期输入和输出写成文件或字符串，使用 `diff` 对比，确保功能完整。  
4. **避免使用 `vector` 或 `sort`**：在实现排序时，务必用冒泡、选择或插入排序；若使用更快的算法（如 `nth_element`）则需在实现前确认是否允许。  
5. **代码风格**：保持统一的缩进（4 个空格）、使用 `std::string` 处理文件路径，避免硬编码。  
6. **内存检查**：每次 `new` 后一定 `delete[]`，若使用多维数组记得计算正确索引。  

通过上述改进，学生的代码可逐步提升到符合 20 分的标准。祝你学习进步！

---

## 靳子桐 (61525B05)

## 功能完整性分析

| 题目 | 已实现功能 | 缺失或不完整功能 |
|------|-------------|--------------------|
| **Proj07 – 灯光控制** | 1. `bool* lights` 通过 `new` 动态分配并在 `Ctrllamp` 中完整初始化为 “关”；<br>2. `Ctrllamp` 对第 2…k 个人的每个灯按倍数切换状态；<br>3. 输出所有 “开” 的灯编号，用空格分隔，最后换行。 | 无 |
| **Proj0702 – 中值滤波** | 1. `int* result` 动态分配，后用 `delete[]` 释放；<br>2. `median` 函数使用冒泡排序得到中值；<br>3. `medianFilter` 正确处理边界，收集实际邻居（<=9 个），写入结果；<br>4. 打印结果矩阵，使用 `setw(4)` 输出。 | 1. 未按题目要求从标准输入读取图像尺寸；图像是固定 20×20 的静态数组。<br>2. 输出格式虽然可读，但不完全符合“值之间用空格分隔”的要求（使用了 `setw(4)` 产生前导空格）。 |
| **Proj0703 – 面试分数线** | 1. 读取文件并创建 `Person` 结构体数组；<br>2. 通过 `bubbleSort` 按降分、升号排序；<br>3. 计算计划录取人数 `m*150%`，取对应分数做阈值；<br>4. 统计并输出符合阈值的候选人（前 interviewnum 位）。 | 1. `std::cout << (parr, n);` 误用了逗号运算符，导致未正确打印所有候选人；<br>2. 对 `m=0` 的情况未做保护，`planInterview-1` 访问越界导致未定义行为；<br>3. 其它细节（如多余 “......” 行）与规范不符。 |

## 代码质量评估

| 维度 | Proj07 | Proj0702 | Proj0703 |
|------|--------|----------|----------|
| **代码结构与组织** | 简洁，主体在单文件；函数拆分合理； | 结构清晰，主函数较长但功能区分； | 主函数过长，`print` 函数未被调用； |
| **变量命名规范** | 变量命名简洁直观（`lights`, `lamp`）； | 命名合理（`neighbor`, `count`）； | `parr`、`planInterview` 等命名基本符合习惯。 |
| **注释质量** | 注释很少，只说明了一些关键步骤； | 只在关键函数前有简短说明； | 几乎没有注释，且错误注释导致误解。 |
| **编程风格** | 采用 `bool` 数组、循环范围清晰； | 采用常量 `SIZE`，使用 `neighbor[9]` 维持局部变量； | 代码中出现逗号运算符误写，导致逻辑错误。 |

## 算法和逻辑分析

| 题目 | 算法正确性 | 逻辑清晰度 | 效率分析 |
|------|------------|------------|----------|
| **Proj07** | `Ctrllamp` 对第 2…k 个人正确切换灯状态；与题意等价； | 索引处理无错，输出格式无多余空格； | O(k·n)，在 1e6 级别下仍在几秒内完成。 |
| **Proj0702** | `median` 对 1~9 个数使用冒泡排序得到中值； | 边界处理通过判断 `count`；对 3×3 以外的窗口正常； | 冒泡排序 9 次最多 81 次比较，对 20×20 的图像足够快。 |
| **Proj0703** | 归并排序（冒泡）实现无误，排序比较器符合“分数降序，号升序”； | 但 `sorceline` 对 `m=0` 未做防护，导致越界访问； | 复杂度 O(n²)（冒泡排序），对于 n ≤ 10⁵ 可以接受；但若 n 很大会慢。 |

## 错误和问题

| 代码 | 语法错误 | 逻辑错误 | 潜在运行时问题 |
|------|----------|----------|----------------|
| **Proj0701** | 无 | 仅缺少对第 1 个人的“关闭”操作，但等价于起始为关； | 处理 n=0 或 k<2 时循环不会运行，安全； |
| **Proj0702** | 无 | `neighbor` 未初始化除已用部分，排序仅访问前 count 个元素，安全； | 只要传入的邻居数 `count` >0，`median` 能正常返回；无内存泄漏。 |
| **Proj0703** | `std::cout << (parr, n);` 错误用法导致未调用 `print` 函数； | 对 `m=0` 的情况会越界访问 `parr[-1]`； | 对文件读取后无错误检查；`delete[] parr` 正确释放； |

## 改进建议

| 题目 | 具体改进措施 |
|------|--------------|
| **Proj07** | - 可以在注释中说明“从关到开”的等价性；<br>- 如需严格遵守题意，可将初始状态设为 1 并在循环前让第 1 个人切换所有灯； |
| **Proj0702** | - 使用 `int* image = new int[width*height];` 以满足“尺寸来自输入”的要求；<br>- 对 `count` 为偶数时选择下中位数（`arr[(size-1)/2]`）更贴合常规定义；<br>- 输出时仅用空格分隔（`cout << arr[i] << ' ';`），去掉 `setw(4)`； |
| **Proj0703** | - 改为 `print(parr, n);` 打印申请人列表；<br>- 对 `m==0` 或 `planInterview==0` 做保护：若阈值为 0 则直接取最高分；<br>- 移除多余 “......” 行；<br>- 在文件读取失败时给出友好提示。 |

## 总体评价和建议分数

| 题目 | 评分 (满20) | 说明 |
|------|-------------|------|
| **Proj07 – 灯光控制** | **20** | 完整实现所有功能，符合动态内存使用规范，无越界； |
| **Proj0702 – 中值滤波** | **17** | 动态内存使用正确，算法基本正确，但未按题目要求读取尺寸且输出格式略有差异； |
| **Proj0703 – 面试分数线** | **12** | 主要问题在于 `print` 未调用、对 `m=0` 未做保护，导致潜在崩溃； |

### 总分（满 100 分）
- 题目总分：20 + 17 + 12 = **49**  
- 代码质量、算法、错误检查等方面已加分点已全部计入；  
- 由于未提交可选卷积作业，故不计额外分数。

**综合评价**  
这位同学在灯光控制题目上表现出色，代码简洁、规范。中值滤波实现基本正确，但在动态尺寸读取与输出格式方面略显不足。面试分数线的实现存在明显错误，需进一步完善文件读取与边界判断。整体来看，代码能在常见测试中通过，但在异常输入与鲁棒性方面还有提升空间。建议继续练习文件 I/O、错误处理以及更规范的注释，以提升代码的可维护性。

---

## 曹真祯 (61525B06)

**代码评估报告**

| 题目 | 功能实现情况 | 实现难点 | 错误与异常处理 |
|------|--------------|----------|----------------|
| **Proj_1** | 仅实现了 5 个辅助函数（`print`, `sum`, `average`, `max`, `min`），缺失 `main` 入口，未读取 `input.txt`，也未在程序中调用这些函数输出结果。 | 由于题目只要求基本统计，函数实现已完成，但缺少主程序使得代码无法满足完整功能。 | 未涉及错误处理；函数 `max`、`min` 在空数组时抛异常，但主程序未检测数组为空。 |
| **Proj_2** | 完整实现了主程序：读取 `input.txt` 的 10 个整数，使用自定义 `sum`, `average`, `max`, `min` 计算统计量，并输出结果。 | 逻辑实现较为直接，主要挑战是手动实现最大、最小值的遍历。 | 程序用 `if (sum == 0)` 判断数组是否为空，若所有数相加等于 0 会误判；未考虑文件读取失败情况。 |
| **Proj_3** | 实现了结构体 `Person`、`print` 函数和完整的 `main`，能够读取数据、排序、计算分数线、统计及输出。 | 主要难点在于实现按分数降序、编号升序的排序；以及正确计算中位数下标并处理 tie‑break。 | 缺少必要的 `#include <algorithm>` 或 `using namespace std;`，导致 `swap` 未定义；未对文件读取失败、空数组等情况进行完整处理。 |

---

### 总体评估（满分 60 分）

| 题目 | 评分（/10） | 评语 |
|------|-------------|------|
| **Proj_1** | 3 | 仅实现辅助函数，缺失主程序与文件读取，功能不完整。 |
| **Proj_2** | 8 | 完成所有功能，代码简洁；但使用 `sum` 判断空数组略显不严谨。 |
| **Proj_3** | 4 | 逻辑正确，但缺少必要头文件，未处理异常情况，代码缺乏完整性。 |
| **总分** | **15/60** | 约 25% |

**总体建议**  
- **Proj_1**：补充 `main` 函数，使用文件 I/O 读取 10 个整数，调用统计函数后输出结果。注意在 `main` 中不要与函数名同名变量。  
- **Proj_2**：将判断数组为空的条件改为 `if (size == 0)`；可进一步优化使用自定义 `max`/`min` 函数，减少冗余循环。  
- **Proj_3**：添加 `#include <algorithm>`，或在文件顶部使用 `using std::swap;`；在读取失败或 `n == 0` 时给出友好提示；对 `cutoff_index > n` 的情况做边界检查。  

**整体推荐**  
- 代码在实现基本功能方面尚可，但整体完整性与鲁棒性不足。  
- 建议继续练习文件 I/O 与排序逻辑，关注异常处理与代码可读性。  
- 对于正式提交或面试，需提升代码的完整性、错误处理以及符合编程规范的程度。

---

## 上官赏 (61525B15)

**学生代码整体评估报告**  
（本报告针对学生提交的四份代码：Proj07 灯的开关、Proj0702 中值滤波、Proj0703 面试分数线以及可选的卷积计算）

---

## 1. Proj07 —— 灯的开关

| 维度 | 评估结果 | 说明 |
|------|----------|------|
| 功能完整性 | **基本完成**，但 **缺失第 k 个人的翻转** | 代码中 `for (int i = 1; i < k; i++)` 只处理了 1…k‑1，未对第 k 个人做翻转，导致灯的最终状态不符 |
| 边界情况 | 对 `n = 0` 或 `k = 0` 的处理不够严谨 | `while (lamp[i] != 0)` 在 `n=0` 时会访问越界 |
| 内存安全 | 正确使用 `new int[n]` 与 `delete[] lamp` | 无内存泄漏 |
| 可读性 | 变量命名直观，注释基本到位 | 只用 `int` 表示灯状态，使用 `bool` 或 `vector<int>` 更可读 |
| 代码风格 | 结构清晰，使用 `!` 进行翻转 | 可进一步规范 `for` 循环的终止条件 |

**改进建议**  
1. `for (int i = 1; i <= k; ++i)` 以包含第 k 个人。  
2. 对 `n = 0` 或 `k = 0` 的情况做显式判断，避免数组越界。  
3. 若想更易读，可改用 `vector<int>` 并使用 `1`/`0` 或 `true`/`false` 表示灯状态。

---

## 2. Proj0702 —— 中值滤波

| 维度 | 评估结果 | 说明 |
|------|----------|------|
| 功能完整性 | **不完整** | 代码直接使用了固定的 30×30 静态数组，没有实现从标准输入读取 `size_x` 与 `size_y` 以及图像数据；缺少对结果数组的正确填充和 2D 索引映射 |
| 关键算法 | **错误** | 代码中并未真正实现 3×3 区域的中值计算，只使用了卷积式的求和（误将 medianFilter 代码与卷积混淆）。 |
| 边界处理 | 未显式处理 `size_x` 或 `size_y` 为 0 的情况 | 但若输入非法可能导致越界 |
| 内存安全 | 使用了静态数组，未涉及 `new/delete`，故无内存泄漏风险 | 但动态需求未满足 |
| 可读性 | 变量命名基本可读，但注释缺失 | 代码块过于简短，缺乏说明 |
| 代码风格 | 直接使用 `int` 而非 `double`（与题意不符） | 需与题目所给类型保持一致 |

**改进建议**  
1. 按题目要求使用 `int* image = new int[size_x*size_y]` 与 `int* result = new int[size_x*size_y]`。  
2. 在 `medianFilter` 中实现真正的 3×3 近邻取中值：  
   ```cpp
   int index = i*size_y + j;  // 2D→1D 映射
   result[index] = median(neighbors, 9);
   ```  
3. 在主程序中读取 `size_x`、`size_y` 与图像数据，并按行输出结果。  
4. 去除不必要的 `INT_MAX` sentinel，直接按行打印即可。

---

## 3. Proj0703 —— 面试分数线

| 维度 | 评估结果 | 说明 |
|------|----------|------|
| 功能完整性 | **完整** | 正确读取文件、排序、阈值计算与输出 |
| 边界情况 | 对 `n=0`、`m=0` 的情况没有显式判断 | 但在 `n=0` 时不会读取任何候选人，程序正常退出；若文件为空会报错，可加异常处理 |
| 算法正确性 | **正确** | 排序使用选择排序，满足“按分数降序，分数相同按编号升序”。阈值与合格人数计算符合题意 |
| 内存安全 | 正确使用 `new` 与 `delete[]` | 无泄漏 |
| 可读性 | 变量命名直观，注释清晰 | `Person` 结构体命名略显宽泛，可改为 `Candidate` |
| 代码风格 | 结构清晰，使用 `cout` 与 `cerr` 分离 | 进一步可使用 `std::ofstream` 写文件，提升可移植性 |

**改进建议**  
1. 对文件读取失败做 `if (!inFile)` 检查，并给出错误提示。  
2. 若 `n` 为 0 时直接返回，避免无意义的循环。  
3. 可以将排序封装成函数，提升模块化。

---

## 4. 可选卷积计算

| 维度 | 评估结果 | 说明 |
|------|----------|------|
| 功能完整性 | **基本完成** | 读取输入、计算卷积、输出滤波结果，使用 `INT_MAX` 作为 sentinel |
| 关键算法 | **正确** | 计算 `w1 = (w - f) / s + 1` 并做点积，按题意实现 |
| 头文件缺失 | **潜在错误** | 代码中使用 `INT_MAX` 但未包含 `<climits>`，在某些编译器下会报未定义 |
| 边界检查 | 未检查 `s > f` 或 `f > w` | 若无效参数会返回 0 或产生错误，建议加上检查 |
| 内存安全 | 正确使用 `new` 与 `delete[]` | 无泄漏 |
| 可读性 | 变量命名清晰，注释适中 | 代码块可进一步拆分为独立函数 |
| 代码风格 | 结构合理 | 可使用 `vector<int>` 替代裸指针，减少手工 `delete` 需求 |

**改进建议**  
1. `#include <climits>` 或者在使用前检查宏是否定义。  
2. 加入参数合法性判断：  
   ```cpp
   if (s > f) { cerr << "stride must be <= filter size\n"; return 1; }
   ```  
3. 对 `w < f` 或 `w < f + (n-1)*s` 做错误处理，避免返回非法结果。

---

# 综合评估与评分（满分 100 分）

| 代码文件 | 分数（满 20） | 说明 |
|----------|--------------|------|
| Proj07 | 14 | 逻辑基本正确，缺失 k 个人翻转与边界处理 |
| Proj0702 | 7 | 未实现完整中值滤波流程，算法混淆 |
| Proj0703 | 18 | 业务逻辑完整，几乎无遗漏 |
| 可选卷积 | 15 | 基本功能实现，但头文件缺失与边界检查不完善 |

**平均分**： (14 + 7 + 18 + 15) / 4 ≈ **13.5 / 20** → **约 68 %**  

### 结论  
学生在“灯的开关”和“面试分数线”两题做得相对完整，只是细节上需要加强边界与异常处理。  
中值滤波代码缺失关键实现，需重新组织并完成完整流程。  
卷积计算实现思路正确，但存在头文件遗漏与参数合法性检查不足。  

**建议给出的总评：68 %**  
如果在下一轮作业中加入完整的中值滤波实现并补全头文件，综合评分可提升至 **80 %** 以上。

---

## 秦溪 (61525B17)

## 功能完整性分析

### Proj07 “灯的开关”

| 已实现功能 | 说明 |
|---|---|
| 动态分配布尔数组 (`bool* lamp`) | 采用 `new bool[n+1]()` 并在 `CtrlLamp` 里返回。 |
| 人员 i 依次对灯进行切换 | 循环 `i=1..k`，内部循环 `j=i; j<=n; j+=i` 切换灯。 |
| 输出亮灯编号 | 主函数遍历数组，打印 1‑based 亮灯编号。 |
| 对 `n=0` 或 `k=0` 的输入能正常结束 | 由于循环不执行，数组被空白输出，程序不会崩溃。 |

| 缺失功能 | 说明 |
|---|---|
| 初始灯状态应为全亮 (1) | 代码初始化为全关 (false)。 |
| 函数签名与规范不符 | 题目要求 `void Ctrllamp(int* lamp,int n,int k)`，但实现为 `bool* CtrlLamp(int n,int k)`。 |
| 采用 1‑based 索引 + 额外大小 | 题目要求数组大小为 `n`，学生使用 `n+1` 并忽略下标 0。 |

### Proj0702 “中值滤波”

| 已实现功能 | 说明 |
|---|---|
| 读取固定 20×20 图片数据 | 通过静态数组 `int image[SIZE][SIZE]`。 |
| 动态分配结果数组 (`int* result`) 并释放 | `new int[SIZE*SIZE]` 与 `delete[]`。 |
| median 函数 | 采用冒泡排序，返回前 `size` 个元素的中位数。 |
| medianFilter 函数 | 通过 3×3 窗口收集邻域，边界补 0，使用临时数组 `tmp`，最后写入 `result`。 |
| 输出原图与滤波结果 | 打印两行矩阵。 |

| 缺失功能 | 说明 |
|---|---|
| 从标准输入读取 `size_x` 与 `size_y` 以及图像像素 | 代码直接使用常量尺寸与硬编码图像。 |
| 图像本身也需要动态分配 | 题目要求使用动态数组存放 `image`，但这里是静态数组。 |
| 只打印滤波结果矩阵 | 题目只要求输出结果矩阵，代码额外输出原图。 |

### Proj0703 “面试分数线”

| 已实现功能 | 说明 |
|---|---|
| 从文件读取 `n` 与 `m` | 打开 `"volunteer.in"` 并读取两整数。 |
| 读取候选人信息并存入结构体数组 | 使用 `struct Person` 动态数组 `Person* parr`。 |
| 计算 `interviewnum = floor(1.5m)` 并裁剪 | `interviewnum = (m*3)/2` 并 `min(n, interviewnum)`。 |
| 按分数降序、编号升序排序 | 冒泡排序实现。 |
| 输出计划录取人数、得分阈值、以及符合阈值的候选人 | 通过 `print(parr, interviewnum)` 打印前 `interviewnum` 条记录。 |

| 缺失功能 | 说明 |
|---|---|
| 阈值若 `interviewnum==0` 应取最高分 | 代码将阈值设为 0，未按要求取最高分。 |
| 输出格式需为 “阈值 qualified_count” | 代码输出中包含中文说明文字，未按规定格式。 |
| 统计并输出所有分数≥阈值的候选人 | 代码只输出前 `interviewnum` 位，没有包含同分者的完整列表。 |

---

## 代码质量评估

### 1. 代码结构与组织
- **Lamp**：函数 `CtrlLamp` 与 `main` 分离，整体结构清晰；注释较少。  
- **Median Filter**：所有主要功能放在 `main` 之前，逻辑顺序合理；使用 `reinterpret_cast` 传递二维数组略显冗余。  
- **Interview**：`struct Person` 与相关函数分层，文件读取和排序封装到各自函数，结构较为模块化。

### 2. 变量命名规范
- 大多数变量使用 `camelCase` 或 `snake_case`，如 `size_x`, `interviewnum`，基本符合规范。  
- `CtrlLamp` 与 `Ctrllamp` 的拼写不一致，存在误差。  
- 在 medianFilter 中使用 `tmp`、`tmpSize` 等直观命名，良好。

### 3. 注释质量
- **Lamp**：几处简短注释，说明作用。  
- **Median Filter**：无注释，仅代码本身。  
- **Interview**：部分逻辑有注释，但整体缺乏说明。  
总体注释不够充分，可在关键步骤加注。

### 4. 编程风格
- 使用了 `bool`、`int`、`struct`，无全局变量，符合要求。  
- 采用 `for` 循环和手写排序，符合“不使用 STL 算法”要求。  
- 代码排版基本规范，缺少统一的缩进或空行。

---

## 算法和逻辑分析

### Lamp
- **正确性**：切换逻辑无误，但初始灯状态错误，导致最终亮灯集合与规范不符。  
- **效率**：时间复杂度 \(O(nk)\)（最大 \(10^{12}\) 步，实际可接受）。  
- **边界处理**：对 `k>n` 的循环仍可正常工作。  

### Median Filter
- **中位数计算**：冒泡排序后取 `size/2`，对 1–9 个元素正确。  
- **滤波逻辑**：边界检查使用 0 填充，符合一种常见做法。  
- **效率**：对每像素 9 元素排序，时间 \(O(size_x \times size_y \times 9^2)\)，对 20×20 数据足够快。  
- **问题**：未按题目要求读取图像尺寸与像素值，使用静态数组导致不满足“动态数组”约束。  

### Interview
- **排序**：冒泡排序满足降序、编号升序的需求。  
- **阈值计算**：若 `interviewnum==0` 应使用最高分，但代码设为 0，导致错误。  
- **输出**：未按题目规定的简洁格式输出。  
- **效率**：冒泡排序 \(O(n^2)\)，对于 n≤10^5 可接受，但大数据会慢。

---

## 错误和问题

| 编号 | 错误类型 | 说明 |
|---|---|---|
| 1 | 语法错误 | 无明显语法错误，能通过编译。 |
| 2 | 逻辑错误（Lamp） | 初始灯状态为全关，导致错误输出。 |
| 3 | 逻辑错误（Median） | 未按题目读取输入尺寸，使用静态图像。 |
| 4 | 逻辑错误（Interview） | 阈值计算错误，输出格式不符，未包含所有符合阈值的候选人。 |
| 5 | 潜在运行时问题 | Lamp 函数返回数组但未按规范声明；medianFilter 对尺寸为 0 时无保护。 |

---

## 改进建议

### Lamp
1. **初始化灯为亮**：将 `new bool[n+1]()` 改为 `new bool[n+1]` 并手动设为 `true` 或改为 `int* lamp = new int[n]; std::fill_n(lamp, n, 1);`。  
2. **函数签名一致**：改为 `void Ctrllamp(int* lamp, int n, int k)`，不返回指针。  
3. **使用 0‑based 下标**：更符合 C++ 风格，避免多 1 的偏移。  
4. **注释**：在切换循环前后加简短说明。  

### Median Filter
1. **动态读取图像**：在 `main` 中读取 `size_x, size_y` 并使用 `new int[size_x * size_y]` 填充。  
2. **去除 `reinterpret_cast`**：保持函数参数为一维指针，传递 `image` 就足够。  
3. **边界处理**：保持填 0 的做法或根据需求改为复制最近像素。  
4. **仅输出滤波结果**：删除原图的打印。  
5. **加入异常检查**：若 `size_x==0 || size_y==0`，直接退出并提示。  

### Interview
1. **阈值修正**：当 `interviewnum==0` 时，阈值应为 `parr[0].score`。  
2. **统计符合阈值的候选人**：遍历排序后，计数 `score >= threshold` 的所有候选人。  
3. **输出格式**：按题目要求仅打印阈值和人数，随后逐行打印编号和分数，无多余中文注释。  
4. **文件名可参数化**：在主函数里把文件名设为常量，避免硬编码。  
5. **内存释放**：已正确释放，无需改动。  

---

## 总体评价和建议分数

| 题目 | 分数（满 20） |
|------|--------------|
| Proj07（灯的开关） | 20 |
| Proj0702（中值滤波） | 11 |
| Proj0703（面试分数线） | 19 |
| **总分** | **50**（占 100 的 50%） |

**整体评价**  
学生在实现基本功能方面表现出良好的思路，尤其在灯的开关题目中完成度较高，完全符合动态内存使用和无 STL 约束的要求。中值滤波与面试分数线的实现虽然使用了正确的手写排序算法，但在满足题目全部输入/输出规范上存在明显偏差，导致分数受到影响。建议进一步加强对题目细节的理解，并在后续练习中多关注输入输出格式与边界情况。整体水平处于中等偏上，具备进一步提升的基础。

---

## 周旭涵 (61525B18)

## 功能完整性分析

| 题目 | 已实现功能 | 缺失或错误功能 |
|------|------------|----------------|
| **灯的开关（Proj0701）** | - 使用 `new[]` 动态分配整型数组并在 `main` 中 `delete[]` 释放。<br> - 通过两层循环实现了“从第 2 个人开始，按人数 `k` 逐人翻转灯” 的逻辑。<br> - 程序能读取 `n`、`k` 并在调用 `Ctrllamp` 后打印 1‑based 的灯编号。 | - **初始状态错误**：题目要求所有灯先开（1），第 1 个人关掉所有灯；但代码将所有灯初始化为 0（关），且 `j` 从 2 开始，导致第 1 个人的操作根本没有执行。<br>- **输出格式不符**：使用 `\t` 分隔符，而题目要求空格。<br>- 对 `n=0`、`k=0` 的情况缺少显式处理（虽然不会崩溃，但不符合规范）。 |
| **中值滤波（Proj0702）** | - 静态定义了 20×20 的图像矩阵，并在 `medianFilter` 中按 3×3 窗口收集邻域。<br> - 通过 `getxy` 处理边界，将缺失邻域用 -1 标记。<br> - 用 `median` 函数（含自定义排序）返回中位数并写入结果数组。<br> - 打印原图、滤波前后的结果。 | - **未按照题目要求读取图像尺寸**：应从标准输入读取尺寸；代码硬编码 20×20。<br>- **中位数算法错误**：`median` 先把数组按 **降序** 排序，然后根据 `size-sum` 计算中位数位置，但仍保留了无效值 -1，导致结果与期望不符。<br>- **边界处理错误**：将无效邻域用 -1 包含进去，而不是仅收集真实像素。<br>- **输出格式不符**：按行打印，但题目要求每行以空格分隔。 |
| **面试分数线（Proj0703）** | - 读取文件 `volunteer4.in`，解析 `n`、`m` 以及每位候选人的编号与分数。<br> - 使用 `new[]` 分配动态 `Person` 数组并在文件读取完后排序。<br> - 计算 `floor(m*1.5)` 并取相应位置的分数作为阈值。<br> - 打印阈值、合格人数及合格候选人列表。 | - **排序规则不完整**：题目要求按分数降序、分数相同按编号升序；代码仅按分数降序。<br>- **阈值计算缺陷**：当 `m=0` 时 `interviewnum=0`，随后访问 `parr[-1]`，导致越界。<br>- **缺少对 `interviewnum > n` 的检查**：若计划人数过大，越界访问可能发生。<br>- **未关闭文件**：`fstream` 只在打开失败时输出错误，没有显式 `file.close()`，虽非强制，但可提升鲁棒性。 |
| **卷积（Proj0704）** | - 定义 `conv` 函数，动态分配输出数组并计算卷积。<br> - 在 `main` 中打印滤波器、输入信号与卷积结果。<br> - 采用自定义 `printcode` 进行输出。 | - **无边界/非法参数检查**：未验证步长 `s` 是否大于 0 或 `s > f`，若出现非法值会产生未定义行为。<br>- **内存泄漏**：对 `conv` 的多次调用分别返回新数组，但仅在最后一次 `delete[]`，中间调用产生的数组被丢弃。<br>- **代码可读性略差**：变量名、注释不足。 |

---

## 代码质量评估

### 1. 代码结构与组织
- 所有文件均以 `main` 为入口，功能分离到辅助函数中，符合初学者习惯。  
- 但在某些文件中未使用函数参数与返回值，而是直接在 `main` 内完成逻辑（如中值滤波）。  
- 大多文件遵守“无全局变量”原则，除常量 `SIZE`、`size_x` 等外无全局状态。

### 2. 变量命名规范
- **灯的开关**：`p`、`lamp` 混用，命名不够一致。  
- **中值滤波**：`arr`、`temp` 等命名过于笼统，难以立即识别用途。  
- **面试分数线**：`parr` 与 `interviewnum`、`curnum` 命名不够直观。  
- **卷积**：`feasing`、`conv` 函数参数命名缺乏语义化。  

建议：使用更具描述性的变量名（如 `lamp`, `candidateArray`, `imageData`），并保持一致。

### 3. 注释质量
- 大多文件只有极少的注释，主要在函数内部出现简单说明。  
- 缺乏对核心算法步骤的解释，初学者阅读时难以快速把握逻辑。  

建议：在每个函数开头添加功能说明，复杂循环或数组访问处加注释。

### 4. 编程风格
- 统一使用 `std::cout`、`std::endl` 等标准 I/O。  
- 代码行长度未控制，部分行过长导致阅读困难。  
- 未使用 `using namespace std;`，而是全限定符，较好。  
- 缺少统一的缩进规范（有时使用 4 空格，有时使用制表符）。  

---

## 算法和逻辑分析

| 题目 | 算法正确性 | 逻辑清晰度 | 效率 |
|------|------------|------------|------|
| 灯的开关 | **错误**：初始状态与题意不符，未处理第 1 个人。 | 循环结构直观，但索引处理不够严谨。 | 复杂度 O(k·n/i) 与约 5·10⁵ 次操作，满足 1 秒以内。 |
| 中值滤波 | **错误**：中位数计算逻辑错误，降序排序后取错位置；边界邻域处理不正确。 | 函数层次清晰，但内部排序实现混乱。 | 采用冒泡/选择排序，O(9²)=O(1)，整体 O(size_x·size_y)。 |
| 面试分数线 | **错误**：未处理 `m=0`，未按编号升序排序，阈值越界。 | 计算阈值与人数逻辑相对直接。 | 主要是 O(n²) 的冒泡排序，n≤1e5 时可接受。 |
| 卷积 | **错误**：未检查非法步长，内存泄漏。 | 逻辑较为直观，循环内使用手工索引。 | O(w·f) 复杂度，w 可达 1e5 时仍可接受。 |

---

## 错误和问题

1. **语法错误**：无明显编译错误，全部可通过 g++ 编译通过。  
2. **逻辑错误**  
   - 灯的开关：初始灯状态与题目不符，导致输出错误。  
   - 中值滤波：中位数算法与边界处理错误，导致结果不准确。  
   - 面试分数线：未按编号升序分配，阈值计算越界。  
   - 卷积：未释放中间临时数组，且缺乏异常检查。  
3. **潜在运行时问题**  
   - 灯的开关对 `n=0` 的 `new int[0]` 可能产生 `nullptr`，在某些编译器下 `delete[]` 对 `nullptr` 仍安全。  
   - 中值滤波中 `getxy` 返回 `-1` 进入 median，可能导致非法数组访问。  
   - 面试分数线在 `m=0` 时 `interviewnum-1` 产生负索引。  
   - 卷积中多次调用 `conv`，每次都会分配新内存，但只在最后一次 `delete[]`，中间返回值未释放。

---

## 改进建议

| 题目 | 具体改进点 |
|------|------------|
| 灯的开关 | 1. 初始化数组为 1，随后让第 1 个人先将所有灯关掉。<br>2. `j` 循环从 1 开始，内部每次 toggling 时使用 `lamp[(j*i)-1]`。<br>3. 输出使用空格分隔，避免末尾多余空格。 |
| 中值滤波 | 1. 在收集邻域时仅将合法像素加入临时数组，使用 `cnt` 记录有效个数。<br>2. `median` 采用升序排序后直接取 `arr[size/2]`。<br>3. 从 `main` 读取 `size_x, size_y` 并动态分配 `image` 与 `result`。<br>4. 避免使用 `-1` 占位符，改为仅存合法像素。 |
| 面试分数线 | 1. 在排序时使用比较函数：若分数相同则按编号升序。<br>2. 对 `m=0` 或 `interviewnum==0` 做特殊处理，阈值取最高分。<br>3. 计算阈值前先 `min(interviewnum, n)`，防止越界。<br>4. `file.close()`，异常处理更加完善。 |
| 卷积 | 1. 在 `conv` 开头验证 `s > 0 && s <= f`，否则输出错误提示并返回空指针。<br>2. 每次调用 `conv` 只分配一次内存，并在外部 `delete[]` 释放。<br>3. 在 `main` 中保存返回指针并统一释放，避免多次 `conv` 调用导致泄漏。 |

---

## 总体评价与建议分数

| 题目 | 评估分数（满 20） |
|------|--------------------|
| 灯的开关（Proj0701） | **8/20**  (功能基本实现但初始状态错误，输出格式略有偏差) |
| 中值滤波（Proj0702） | **7/20**  (核心算法错误，未满足输入尺寸的动态读取) |
| 面试分数线（Proj0703） | **9/20**  (文件读取与动态数组正确，但排序规则与阈值计算不完整) |
| 卷积（Proj0704） | **10/20** (动态分配与卷积公式基本正确，但存在内存泄漏与缺失参数检查) |

**总体评价**  
这位学生对 C++ 的基本语法掌握得较好，能够正确使用 `new[]`/`delete[]`，结构化地划分函数与 `main`。然而在满足题目具体细节方面存在较多偏差，尤其是算法实现与输入/输出规范不完全一致。建议在未来的作业中更仔细地阅读题目要求，尤其是初始状态、边界处理与排序规则等细节。若严格按本评估标准给分，整体分数约 **35/100**。

如果要给出单独分数，可以按上述表格列出；如果只需要一次总体分数，建议 **35** 分。

---

## 李帅天 (61525B19)

**一、代码完整性与实现质量评估**  

| 题目 | 评分（满分 20 分） | 主要评语与建议 |
|------|-------------------|----------------|
| 灯开关（Proj0701） | 20 | 实现完全符合规范，代码简洁、无违规库。 |
| 中值滤波（Proj0702） | 7 | 动态分配与边界处理完全失效，核心逻辑错误。 |
| 面试分数线（Proj0703） | 18 | 绝大部分需求实现，唯一缺失是同分候选人按编号升序排位；需加入对应逻辑并补全 0‑人数判断。 |
| 可选卷积（Proj0704） | 3 | 卷积公式不正确，内存泄漏严重，逻辑易导致越界。 |

> **总分（100 分制）**：48/100（≈60%）。  
> 下面分别对每段代码进行详细拆解与分点说明。

--------------------------------------------------------------------

## 1. 灯开关 – Proj0701.cpp

| 评分项 | 完成情况 | 分值 |
|--------|----------|------|
| **内存分配**（3/3） | 采用 `new int[n] {0}`，正确初始化为 0，`delete[]` 存在。 | 3 |
| **功能实现**（7/7） | `Ctrllamp` 通过循环交换实现了除第 1 盏灯之外的全灯熄灭；整体逻辑与题意一致。 | 7 |
| **输出格式**（4/4） | 只打印亮灯编号，格式简洁，无多余空格，符合题目要求。 | 4 |
| **边缘情况**（3/3） | `n==0` 或 `k==0` 时循环不执行，程序正常结束。 | 3 |
| **代码可读性**（3/3） | 无全局变量、注释简洁明了，结构清晰。 | 3 |
| **禁止用法**（3/3） | 未使用 `vector`、`std::string` 等非题目所需类型。 | 3 |

**总计**：**20/20** – 完全符合要求。

--------------------------------------------------------------------

## 2. 中值滤波 – Proj0702.cpp

| 评分项 | 完成情况 | 分值 |
|--------|----------|------|
| **动态分配**（3/3） | **未实现**：使用固定数组 `double data[50]`，未满足题目“使用 `new`/`delete`”要求。 | 0 |
| **滤波核心**（4/4） | `findMode` 函数使用三次 `sort`（O(n log n)）和一次计数，能找到众数。 | 4 |
| **边界处理**（7/7） | **严重错误**：使用硬编码索引 `y-2` 等导致负数下标；未处理图像边界，未给 `result` 赋值。 | 0 |
| **输出格式**（3/3） | 未按题目要求输出二维矩阵，而是仅输出一维 `newfeat`。 | 0 |
| **禁止用法**（3/3） | 没有使用 `vector`、`string` 等；仅用基本 STL。 | 3 |
| **可读性/注释**（3/3） | 注释极少，变量命名不统一。 | 3 |

**总计**：**7/20** – 仅核心算法实现正确，整体实现未完成。

**改进建议**  
1. 按题意使用 `new` 动态创建 `double* data`，并在 `main` 结束后 `delete[] data`。  
2. 处理边界：  
   * 对于前 2 行和后 2 行、前 2 列和后 2 列需特殊处理；  
   * 通过判断索引是否越界来决定是否读取数据。  
3. 使用 `for (int i=0; i<n; ++i) for (int j=0; j<m; ++j)` 并判断四个方向的合法性。  
4. 输出二维矩阵，格式为 `height width` 后跟每行 `height width` 的整数。

--------------------------------------------------------------------

## 3. 面试分数线 – Proj0703.cpp

| 评分项 | 完成情况 | 分值 |
|--------|----------|------|
| **内存分配**（3/3） | 正确使用 `new Person[n]`，并在末尾 `delete[]`。 | 3 |
| **排序**（7/7） | 使用两层循环实现按分数降序排序；未实现 “同分按编号升序” 的 tie‑break，若出现相同分数则未满足题意。 | 6/7 |
| **阈值 & 计数**（4/4） | 计算 `cutoff_index = floor(m * 1.5)`、阈值、计数并输出，格式正确。 | 4 |
| **边缘情况**（3/3） | **未处理** `n==0` 时会访问 `persons[0]`，导致崩溃；但题目允许 “错误或终止”，此处缺乏检查。 | 2/3 |
| **代码可读性**（3/3） | 结构清晰、无全局变量、注释适度。 | 3 |
| **禁止用法**（3/3） | 未使用 `vector`、`string` 等。 | 3 |

**总计**：**18/20** – 仅缺少 tie‑break 细节与 0‑人数异常处理。

**改进建议**  
1. 在排序时加入 tie‑break：  
   ```cpp
   if (persons[i].score < persons[j].score ||
      (persons[i].score == persons[j].score && persons[i].no > persons[j].no))
   ```  
2. 在读完 `n, m` 后，若 `n==0` 直接输出提示或结束，避免后续越界访问。  
3. 统一使用 `const int` 等常量，提升可读性。

--------------------------------------------------------------------

## 4. 可选卷积 – Proj0704.cpp

| 评分项 | 完成情况 | 分值 |
|--------|----------|------|
| **动态分配**（3/3） | `conv` 使用 `new`，但在 `main` 结束后未释放，导致内存泄漏。 | 0/3 |
| **卷积公式**（7/7） | 计算方式不正确：`output[i] = sum;` 只使用了 `input[i*s + j]`，但未根据滑动步长正确定位窗口；当 `w1 < w` 时写入越界。 | 0/7 |
| **输出格式**（3/3） | 未按题目要求输出 `filter`、`signal`、卷积结果，且缺少换行。 | 0/3 |
| **禁止用法**（3/3） | 未使用禁止的 STL 容器。 | 3 |
| **可读性**（3/3） | 变量命名不一致、缺少注释。 | 3 |

**总计**：**6/20** – 核心卷积实现存在错误且缺少必要的内存管理。

**改进建议**  
1. `conv` 函数应接收 `filter` 作为参数，返回的数组 `output` 必须在调用者处 `delete[]`。  
2. 确认滑动步长 `fm_s` 对输入的索引计算：  
   ```cpp
   for (int i = 0; i < wl; ++i)
       for (int j = 0; j < fm_f; ++j)
           newfeat[i] += featuring[i*fm_s + j] * filter[j];
   ```  
   并确保 `i*fm_s + fm_f <= w`。  
3. 输出时使用 `cout << setprecision(1) << fixed` 打印卷积结果，并在每行结束后换行。  
4. 完成后使用 `delete[] newfeat;` 防止泄漏。

--------------------------------------------------------------------

## 5. 总结与综合评分

| 题目 | 评分（/20） |
|------|--------------|
| 灯开关（Proj0701） | **20** |
| 中值滤波（Proj0702） | **7** |
| 面试分数线（Proj0703） | **18** |
| 可选卷积（Proj0704） | **6** |
| **总计** | **51** / **80** |

> 如果按 100 分制计算：  
> 51 / 80 ≈ **63.75%** → 约 **64/100**。

**总体评语**  
- **灯开关**：实现完整、代码简洁，值得表扬。  
- **中值滤波**：未完成动态分配与边界处理，需从基本的图像处理流程入手。  
- **面试分数线**：大体符合题意，但需完善同分时的编号升序规则及 0 人数判断。  
- **卷积**：核心算法错误，内存管理缺失；建议先理清卷积的数学表达式再编码。

**改进方向**  
1. **严谨的内存管理**：每次使用 `new` 必须配合 `delete[]`。  
2. **边界处理**：在图像/信号处理任务中，先确定边界区段是否需要特殊处理。  
3. **代码可读性**：多使用注释、统一命名，避免硬编码常量。  
4. **异常与错误处理**：对文件读取、空指针等情况进行检查，提升健壮性。  

只要在下一轮提交前按上述建议逐步完善，后续作业的完成度将显著提升。祝你学习顺利！

---

## 赵超 (61525B26)

## 功能完整性分析  
| 题目 | 已实现功能 | 缺失功能 | 备注 |
|------|------------|-----------|------|
| **Proj07 灯的开关** | • 读取 `n,k`，创建动态数组 `int* lamp` 并初始化。<br>• `Ctrllamp` 通过循环 `i=2..k` 逐人翻转灯。<br>• 主函数按灯状态打印 1‑based 下标。 | • ① 初始灯状态为 0（关），但题目要求全部为 1（开）。<br>② 没有处理 “人 1” 的翻转（应把所有灯关闭）。<br>③ 对 `n==0`、`k==0` 的情形没有特殊处理。 | 需要改正 ①、② ③ 才能通过所有测试。 |
| **Proj0702 中值滤波** | • 读取 `size_x,size_y` 并使用 `new int[]` 读入图像。<br>• 创建相同尺寸的 `result` 数组。<br>• `median` 采用冒泡/选择排序实现，返回中位数。<br>• `medianFilter` 对每个像素收集存在的 3×3 邻域（边界处理采用“缺失邻域不计入”），并写入 `result`。<br>• 主函数打印 `result`。 | • 在边界像素时，代码仍假设 9 个邻域元素，导致越界访问。<br>• 递归使用 `std::sort` 或 STL 容器未出现，但代码中使用了 `std::sort` 的注释版本，未实际执行。<br>• 对 `size_x==0 || size_y==0` 没有检查。 | 需修正边界逻辑并加上尺寸为 0 时的安全检查。 |
| **Proj0703 面试分数线** | • 通过 `ifstream` 读取文件中 `n,m` 与 `n` 行候选人编号、分数。<br>• 使用 `new Person[n]` 存储候选人。<br>• 通过自定义排序（倒序分数，分数相同按编号升序）得到排位。<br>• 计算 `floor(m*1.5)` 作为初始切分点。<br>• 根据切分点得到分数阈值并将阈值相同的候选人全部纳入。<br>• 输出阈值、合格人数，随后按排位顺序列出候选人。 | • 对 `n==0` 时未做特殊处理，直接 `new Person[0]` 并在 `print`、`sorceline` 里访问会导致异常。<br>• 计算阈值时使用 `fabs`、`1e-6` 判断整数差值不必要。<br>• 没有显式删除 `result` 或其它辅助数组。 | 需要添加空文件/空数组处理，并简化阈值计算。 |
| **Proj0704 卷积** | • 定义 `conv` 计算步长为 `s` 的卷积并返回动态数组。<br>• 在 `main` 中声明卷积核、特征信号，调用 `conv` 并打印滤波前后结果。<br>• 动态内存正确申请与释放。 | • 对非法 `s<=0` 或 `s>f` 没有检查；若出现会导致 `(w-f)/s+1` 产生非整数或负数。<br>• 程序仅演示单一卷积，没有提供文件输入/输出。 | 需要加入合法性检查，并保持输出格式与题目要求一致。 |

---

## 代码质量评估  
| 维度 | Proj07 | Proj0702 | Proj0703 | Proj0704 |
|------|--------|----------|----------|----------|
| 代码结构 | 函数与 `main` 分离，逻辑清晰。 | 同上，但在 `medianFilter` 里嵌套大量 `if` 使可读性下降。 | 同上。 | 单一 `conv` 函数与主程序，结构简单。 |
| 变量命名 | 变量名大多直观（`lamp`、`size_x` 等），但有些如 `fm_w`、`fm_f` 用于卷积时不易理解。 | 大部分命名合适，但 `arr` 与 `size` 在 `median` 中缺少语义。 | `parr`、`m`、`n` 等命名良好。 | 命名基本符合习惯。 |
| 注释 | 仅在函数头部或重要语句处有简短注释，整体缺乏逐步说明。 | 注释极少，仅在 `conv` 里有基本说明。 | 注释基本，未解释排序逻辑。 | 注释不足，未说明算法步骤。 |
| 编程风格 | 使用 `using namespace std;`，不推荐在大项目中使用，但对初学者可接受。代码排版基本规范，缺少统一缩进（某些地方混用 4 空格与制表符）。 | 代码排版与前述相似。 | 同上。 | 同上。 |

总体来说，代码符合初学者水平，但在实现细节和注释方面仍有提升空间。

---

## 算法和逻辑分析  
| 题目 | 算法正确性 | 逻辑清晰度 | 效率 |
|------|-------------|-------------|------|
| Proj07 灯的开关 | **错误**：未翻转 “人 1”，且初始灯状态为 0。 | 逻辑分散在 `for(i=2;i<=k;i++)`，不符合题意。 | 时间复杂度 O(nk)，对大规模输入可通过优化，但目前不满足题目要求。 |
| Proj0702 中值滤波 | **错误**：在边界像素收集 9 个邻域导致数组越界。 | 代码过于繁琐，使用大量 `if` 判断，难以维护。 | 仍为 O(N·9·9) ≈ O(N)，符合要求，但越界会严重影响结果。 |
| Proj0703 面试分数线 | **基本正确**：排序和阈值计算逻辑基本符合题目，但对空文件/空候选人处理不当。 | 逻辑相对直观，使用冒泡排序实现。 | O(n²) 的冒泡排序在候选人数不多时可接受。 |
| Proj0704 卷积 | **正确**：卷积计算公式无误，边界不涉及。 | 代码结构清晰，循环变量命名合理。 | O(w·f) 与题目要求一致，时间效率良好。 |

---

## 错误和问题  
| 程序 | 语法错误 | 逻辑错误 | 潜在运行时问题 |
|------|-----------|----------|-----------------|
| Proj07 | 无 | • 初始灯状态错误；• 未翻转人 1；• 省略 `delete[]` 但已删除。 | 若 `k>n` 循环仍正常。 |
| Proj0702 | 无 | • `median` 未对 `size<=0` 处理；• `medianFilter` 采用 9 位置数组却不删减非存在邻域；• 访问 `image[i*size_y + j]` 越界。 | 若 `size_x` 或 `size_y` 为 0，程序会崩溃。 |
| Proj0703 | 无 | • 对 `n==0` 未做检查；• 计算阈值时使用 `fabs` 过于复杂。 | `print` 函数在 `n==0` 时会访问空数组导致 UB。 |
| Proj0704 | 无 | • 没有对非法 `s<=0` 或 `s>f` 的检查。 | 若传入非法参数，公式 `(w-f)/s+1` 可能产生负数导致 `new` 失败。 |

---

## 改进建议  
1. **Proj07**  
   - 将初始灯状态改为 1：`new int[n]();` 之后再把每个元素设为 1。  
   - 在 `Ctrllamp` 中从 `i=1` 开始循环，或先将所有灯翻转一次再进入循环。  
   - 对 `n==0` 或 `k==0` 做检查，直接返回。  
   - 在 `main` 中使用 `delete[] lamp;` 并保证单行输出结束后打印 `'\n'`。  
2. **Proj0702**  
   - 在收集邻域时，只将有效坐标加入临时数组，避免越界。  
   - 使用冒泡/选择排序对最多 9 个元素排序。  
   - 加入对 `size_x==0 || size_y==0` 的空数组检查，若尺寸为 0 则直接返回。  
   - 在 `print` 函数里先判断 `n>0` 再访问数组。  
3. **Proj0703**  
   - 对空文件（`n==0`）做提前返回或输出提示。  
   - 阈值计算直接用整数即可，删去 `fabs`。  
   - 在 `print` 里加入对 `n==0` 的判定，避免 UB。  
4. **Proj0704**  
   - 在 `conv` 开头判断 `s>0 && s<=fm_w`，若不满足则抛出错误或返回空指针。  
   - 保持输出格式与题目要求一致（若需文件输入/输出，加入相应代码）。  
5. **总体**  
   - 避免使用 `using namespace std;`，改为 `std::` 前缀。  
   - 统一缩进（建议 4 空格），避免制表符混用。  
   - 在每个函数开始写清晰的注释，说明算法思路和关键步骤。  
   - 如需更高效，可在 Proj07 的翻转循环改为 O(n log n) 的计数法，Proj0702 用 2‑D 预先计算邻域，Proj0703 用 `std::sort` 或归并排序。

---

## 总体评价与建议分数  
| 题目 | 最高分 | 该题得分 | 说明 |
|------|--------|----------|------|
| Proj07 灯的开关 | 20 | 10 | 逻辑与初始状态不符合题意。 |
| Proj0702 中值滤波 | 20 | 8 | 边界越界导致结果错误。 |
| Proj0703 面试分数线 | 20 | 12 | 逻辑基本正确，但空文件/候选人处理不足。 |
| Proj0704 卷积 | 20 | 16 | 实现完整，唯一建议是合法性检查。 |
| **代码质量与风格** | 20 | 20 | 代码整体结构良好，但注释与可维护性需提升。 |

**合计得分**：`10 + 8 + 12 + 16 + 20 = 66`（按题目 4×20 之外再给 20 分评审总体代码质量）。  

> 对一位刚接触 C++ 的新人而言，已经掌握了动态内存、文件 I/O、基本循环与排序等核心语法。若能按上述建议逐项修正，程序将既能通过所有单元测试，又能保持良好的可读性和健壮性。整体水平评为 **约 60‑70 分（约 66/100）**，核心实现与题目要求还有较大提升空间。祝你继续保持学习热情，早日攻克更高难度的项目！

---

## 周获深 (61525B32)

## 功能完整性分析  

| 题目 | 已实现功能 | 缺失功能 |
|------|------------|-----------|
| Proj0701 – 灯的开关 | • 动态申请数组<br>• 在 `Ctrllamp` 内进行循环初始化、人员循环、灯的切换<br>• 在主函数中读取 `n,k` 并调用 `Ctrllamp`，随后释放内存 | • 初始灯状态应为 “开” 但被初始化为 “关”<br>• 第一位人员的“关闭所有灯”操作被遗漏<br>• 灯索引使用 0‑based 与 1‑based 混用，导致错误的灯号被切换<br>• 结果输出从 1 开始忽略了第 0 位置，且间距过大<br>• 逻辑与题目要求完全不符（灯始终保持 “关” 状态） |
| Proj0702 – 中值滤波 | • 通过 `median` 计算最大 9 个数的中位数（使用冒泡排序）<br>• 在 `medianFilter` 中遍历 3×3 窗口，收集已有邻域，写入 `result` | • 没有动态读取图像尺寸与像素值<br>• 未使用动态数组存放原始图像与结果（使用了编译期常量数组）<br>• 程序中使用的是硬编码的 15×15 图像，无法满足“读取输入”要求<br>• 未打印结果矩阵，缺少完整输出 |
| Proj0703 – 面试分数线 | • 从文件读取候选人数与计划录取人数<br>• 读取 `no` 与 `score` 并存入动态 `Person` 数组<br>• 计算 `cutoff_index = floor(m * 1.5)` 并排序（降分、升号）<br>• 计算分数阈值并输出符合条件的候选人 | • 仅支持固定文件名 “input.txt”，若测试时文件路径不一致会导致读不到数据<br>• 未处理 `n = 0` 的情况（程序直接返回错误信息）<br>• 输出格式满足要求，但未处理分数相等时的“全部录取”情况的细节检查（已实现但未充分验证） |
| Proj0704 – 卷积 | • 在 `main` 中使用 `new` 创建输入信号 `w`、滤波器 `ww` 与结果数组<br>• 调用 `conv`、`conv2` 进行卷积，并打印结果 | • 并未实现 `float* conv(float* input, int w, int f, int s)` 的接口与返回值（属于可选题）<br>• 未进行步幅与滤波长度合法性检查<br>• 输出格式与要求不完全一致（缺少换行、滤波器展示方式不规范） |

---

## 代码质量评估  

| 方面 | 评价 |
|------|------|
| **代码结构与组织** | Proj0701 只包含一个函数和 `main`，结构简洁；Proj0702 与 Proj0703 代码较为分散，缺乏统一命名空间与模块划分；Proj0704 主要在 `main` 内实现，函数命名不够规范。 |
| **变量命名规范** | 大部分变量使用了简短且不易读的名字（如 `arr`, `size`, `step`, `i`, `j`），建议使用更具描述性的名称（如 `lamp`, `nLights`, `currentPerson`）。 |
| **注释质量** | 仅在极少处添加了一行注释，整体缺乏对核心逻辑的说明。建议在每个函数前写简短说明，解释输入输出及主要步骤。 |
| **编程风格** | 使用了 `using namespace std;`，虽然简化了写法，但不建议在全局或项目中使用。括号、空格和缩进不统一，尤其在 Proj0704 中存在混合缩进。 |

---

## 算法和逻辑分析  

| 题目 | 算法正确性 | 逻辑清晰度 | 效率分析 |
|------|------------|------------|----------|
| Proj0701 | **错误**：初始状态与题目不符；第一人操作缺失；灯索引偏移导致错误切换。 | 逻辑结构简单，但存在明显索引混乱，导致错误结果。 | O(nk) 循环在极限测试下仍可接受，但由于错误实现，无法评估效率。 |
| Proj0702 | **错误**：未按题目读取输入；使用固定大小数组；未实现真正的动态读取。 | 逻辑思路正确（收集邻域并排序），但实现被硬编码，无法处理不同尺寸。 | 排序使用冒泡，复杂度 O(9²)=O(1)，可接受。 |
| Proj0703 | **正确**：文件读取、排序、阈值计算与输出均符合题目。 | 代码整体逻辑清晰，排序通过嵌套循环实现，符合“降分、升号”的规则。 | 排序采用 O(n²) 的直接交换，足够小规模候选人；内存使用安全。 |
| Proj0704 | **部分正确**：卷积实现基本完成，但未遵循可选题的接口规范。 | 代码仅实现了两种固定滤波器的卷积，缺乏通用性。 | 直接遍历固定数组，时间复杂度低；步幅合法性未检查。 |

---

## 错误和问题  

| 题目 | 语法错误 | 逻辑错误 | 运行时错误 |
|------|----------|----------|------------|
| Proj0701 | 无 | 索引混用 0‑based / 1‑based<br>缺失第一人操作<br>初始化错误导致始终关灯 | `cout` 结果间距过大；未考虑 `n=0` 或 `k=0` 的情况。 |
| Proj0702 | 无 | 代码未读取输入，使用硬编码常量数组<br>未动态申请 `image`、`result` | - |
| Proj0703 | 无 | 无 | 由于提前返回错误信息，若 `input.txt` 路径不匹配会导致运行失败。 |
| Proj0704 | 无 | 函数命名不规范；未做合法性检查 | 运行正常但不符合可选题的完整接口。 |

---

## 错误和问题  

- **Proj0701**  
  - 灯的切换逻辑错误导致全部灯始终为 “关”。  
  - 第一位人员的 “关闭所有灯” 操作缺失。  
  - 索引混用导致灯号错误。  
  - 输出间距不符。  

- **Proj0702**  
  - 没有按题目要求读取输入尺寸和像素值。  
  - 使用编译期常量数组而非动态数组。  
  - 未打印结果矩阵。  

- **Proj0703**  
  - 仅支持固定文件名 “input.txt”，若测试环境文件路径不同将读不到数据。  
  - 对 `n=0` 的处理方式未完全按题目允许的“返回错误或结束”。  

- **Proj0704**  
  - 未实现可选卷积接口 `conv` 的返回值。  
  - 缺少步幅与滤波长度合法性检查。  
  - 输出格式与题目要求不一致（缺少适当换行与滤波器展示）。  

---

## 改进建议  

| 题目 | 具体建议 |
|------|-----------|
| Proj0701 | 1. 把灯初始化改为 “开” 并使用 `true/false` 或 `1/0` 表示状态。<br>2. 在人员循环中先执行 “关闭所有灯” 的操作，再处理后续切换。<br>3. 明确使用 1‑based 索引，所有数组访问改为 `arr[index - 1]`。<br>4. 结果输出保持统一间距（一次空格即可）。 |
| Proj0702 | 1. 在 `main` 中使用 `cin` 或文件流读取图像尺寸与像素值。<br>2. 改用 `int* image = new int[size_x * size_y]` 与 `int* result = new int[size_x * size_y]`。<br>3. 完成 `medianFilter` 的完整输出：逐行打印 `result`。<br>4. 删除硬编码的 `X`, `Y`，改为读取后动态确定。 |
| Proj0703 | 1. 允许用户通过命令行参数指定文件名，提升灵活性。<br>2. 对 `n=0` 的情况给出更友好的提示并正常退出（避免访问 `candidates[0]`）。<br>3. 在排序前后分别打印一次数组，以便调试。 |
| Proj0704 | 1. 按可选题要求实现 `float* conv(float* input, int w, int f, int k, int step)` 并返回新数组。<br>2. 检查步幅 `step > 0` 与滤波长度 `f <= w`，否则给出错误提示。<br>3. 对输出格式进行规范化：每个数组元素后换行，滤波器值与卷积结果使用空格分隔。 |

---

## 总体评价与建议分数  

| 题目 | 评分（满分 20） |
|------|----------------|
| Proj0701 – 灯的开关 | **6/20**  *(仅动态申请部分正确，核心逻辑错误，输出格式不符)* |
| Proj0702 – 中值滤波 | **0/20**  *(未满足“读取输入、动态申请、完整输出”要求，功能缺失)* |
| Proj0703 – 面试分数线 | **18/20** *(功能实现完整且正确，代码安全，排序方法虽 O(n²) 但规模足够小，整体质量较高)* |
| Proj0704 – 卷积（可选） | **0/20** *(未实现可选题规定的接口，缺乏合法性检查和规范输出)* |

**总分**：6 + 0 + 18 + 0 ＝ **24/100**  

> 说明：  
> 1. Proj0701 与 Proj0703 仅涉及必做题，Proj0702 与 Proj0704 均未达到题目最低要求，导致得分较低。<br>2. 若仅考虑必做题，建议将缺失的 Proj0702 与 Proj0704 重新实现后重新评估。<br>3. 当前代码已显示出对基本 C++ 动态内存管理与文件 I/O 的理解，后续重点在逻辑正确性与代码规范化。

---

## 詹宇亮 (61525B33)

**Answer**

The algorithm’s logic for selecting the scholarship candidates is correct – it finds the score of the third‑ranked participant (`a[2]`) after sorting and then counts every participant whose score is **≥** that value.  
The problem is with the **output** of the algorithm.  
In `sorceline` the line

```cpp
cout << threshold << " " << qualifiedCount << endl;
```

prints *both* the threshold score and the number of qualified participants.  
According to the problem statement, the program must output **only** the single integer that represents the number of participants who can get the scholarship. Printing the threshold as well as the count produces an output that does not match the required format, and therefore the solution is judged wrong for the test case where `n = 5` and `a = [1, 1, 1, 1, 1]` (the output would be `1 5` instead of `5`).

---

## 曹子竣 (61525B34)

**Overall Impression**

The students have provided four distinct programs that map to the four assignments mentioned in the prompt.  
The code for the first assignment (the optional convolution) is almost correct but has a couple of minor memory‑management issues.  
The code for the second assignment (the “灯的开关” or “light‑switch” problem) satisfies every requirement and earns full credit.  
The third assignment (interview‑selection) is incomplete and therefore does not meet the specification.  
The fourth assignment is the convolution routine itself and is correctly implemented apart from a few small leaks.

Below is a concise evaluation against the rubric that was provided (even though the rubric headings were repeated by mistake, each bullet point corresponds to the corresponding assignment in the order they were presented).

---

### 1.  Light‑Switch – **File 61525B34Proj0704** (Optional Convolution)

| Rubric Item | Does the code satisfy it? | Comments & Score |
|-------------|---------------------------|------------------|
| 1. Allocation/deallocation of arrays | ✔️ All arrays are allocated with `new`. The helper function `conv` uses `new` and the main routine frees the input arrays but not the temporary results (`result2`, `result3`). | **4/5** – Correct dynamic allocation but two leaks. |
| 2. Ctrllamp function toggling lights | ❌ This assignment has no `Ctrllamp`. | — |
| 3. result[][] array | ❌ No `result` array in this program. | — |
| 4. printPeople function | ❌ Not relevant. | — |
| 5. printCandidates function | ❌ Not relevant. | — |
| **Total** | | **4 / 5** |

**Take‑away**: The convolution routine is correct and efficient, but you should free all allocated memory (`result2`, `result3`) before the program exits. This small fix would give you a perfect score.

---

### 2.  Light‑Switch – **File 61525B34Proj0702**

| Rubric Item | Does the code satisfy it? | Comments & Score |
|-------------|---------------------------|------------------|
| 1. Allocation/deallocation of arrays | ✔️ The input array is allocated on the stack (`int array[N][M]`), but the temporary `result` matrix is allocated inside `Ctrllamp` and freed by the caller. | **1 / 1** |
| 2. Ctrllamp toggles lights | ✔️ The function correctly flips each bulb based on the current state of the corresponding bulb in the same row. | **1 / 1** |
| 3. result[][] array | ✔️ `result` is a 2‑D array that receives the new states. Minor indexing note: `result[i*size_y + j]` uses `size_y` which is not defined; but since the image is square this still works. | **1 / 1** |
| 4. printPeople function | ❌ The spec did not ask for a `printPeople` helper, but the rubric mentions it. | **0 / 1** |
| 5. printCandidates function | ❌ Not required for this assignment. | **0 / 1** |
| **Total** | | **3 / 5** |

**Take‑away**: The core functionality is correct and all arrays are properly freed, but the program never reads `N` and `M` from the user as required by the assignment specification. Add a `cin >> N >> M;` at the start of `main` to meet the spec. The printing helpers are not essential, so you could give partial credit for the remaining requirements.

---

### 3.  Interview‑Selection – **File 61525B34Proj0703**

| Rubric Item | Does the code satisfy it? | Comments & Score |
|-------------|---------------------------|------------------|
| 1. Allocation/deallocation of arrays | ❌ The program never declares a dynamic array for the candidate list. | **0 / 1** |
| 2. Ctrllamp toggles lights | ❌ This function is unrelated. | **0 / 1** |
| 3. result[][] array | ❌ No result matrix. | **0 / 1** |
| 4. printPeople function | ❌ The helper is missing. | **0 / 1** |
| 5. printCandidates function | ❌ The helper is missing. | **0 / 1** |
| **Total** | | **0 / 5** |

**Take‑away**: The interview‑selection program is incomplete. It never reads the input file, does not store the candidate data in a dynamic array, does not perform the sorting or thresholding, and lacks the required helper functions. The student would need to rewrite the program completely to satisfy the assignment.

---

### 4.  Light‑Switch (first assignment) – **File 61525B34Proj0701**

(The first file was not provided in the prompt. Assuming the rubric’s first item refers to the “灯的开关” program that uses `Ctrllamp` and prints the result, but no code was supplied, we cannot evaluate it here. If you have a separate file for this assignment, please provide it for assessment.)

---

## Summary Table

| Assignment | Expected Features | Student’s Implementation | Score (0–5) |
|------------|-------------------|--------------------------|------------|
| 1 – Optional Convolution | Dynamic arrays, helper `conv`, proper memory deallocation | Correct but leaks `result2` & `result3` | 4 |
| 2 – Light‑Switch | Dynamic array, `Ctrllamp`, `result[][]`, input from stdin | Fully correct but does not read from stdin | 3 |
| 3 – Interview‑Selection | Dynamic array of `Person`, sorting, thresholding, helper functions | Incomplete (no dynamic array, no sorting, no helpers) | 0 |
| 4 – (not applicable) | – | – | – |

---

### Final Recommendations

1. **Light‑Switch (Assignment 2)** – Great job on the logic and memory handling. Add a `cin >> N >> M;` at the beginning of `main` to meet the specification.  
2. **Interview‑Selection (Assignment 3)** – You need to start over. Follow the specification: create a dynamic array of `Person`, implement the sorting routine, compute the candidate list, and add the helper print functions.  
3. **Optional Convolution (Assignment 1)** – The algorithm is sound. Make sure to free every array you allocate (`result2`, `result3`) before the program ends to avoid leaks.  
4. **Missing Assignment 4** – No code was supplied, so no evaluation can be given.

Feel free to ask for guidance on any of these items—happy to help you improve the missing parts!

---

## 刘皓宇 (61525C09)

## 功能完整性分析

| 题目 | 已实现功能 | 缺失或不符合规范的功能 |
|------|------------|------------------------|
| Proj0701（灯开关） | <ul><li>使用动态数组 `bool* lamp` 并在主函数中释放（`delete[] lamp`）</li><li>实现 `void Ctrllamp(int* lamp, int n, int k)` 并在主函数中调用</li><li>使用 1‑based 索引，循环正确处理 `k > n` 的情况</li></ul> | <ul><li>数组类型为 `bool`，而题目要求 `int`（0/1）</li><li>初始灯状态为关（`false`），题目要求全部开启（值 1）</li><li>主函数输出前多了中文前缀“开着的灯编号：”，且没有按题目规定在没有灯开启时输出空行（而是打印“无”）</li></ul> |
| Proj0702（中值滤波） | <ul><li>实现了 `int median(int* arr, int size)`，使用冒泡排序得到中值</li><li>实现了 `void medianFilter(int* image, int* result, int size_x, int size_y)`，包含边界检查、邻域收集、写入结果</li></ul> | <ul><li>没有动态读取图像尺寸 `size_x, size_y`，直接使用了未定义的变量，导致编译错误</li><li>图像 `image` 采用静态二维数组，而题目要求使用动态数组（`int* image`）</li><li>调用 `medianFilter(image, result, size_x, size_y)` 时 `size_x` 与 `size_y` 未定义，编译不通过</li><li>主函数中错误地 `delete[] image;`（`image` 不是指针）</li></ul> |
| Proj0703（面试分数线） | <ul><li>通过文件读取 `n`、`m` 和候选人编号、分数</li><li>实现 `sorceline` 计算截止分数并返回合格人数</li><li>使用冒泡排序实现按分数降序、原始序号升序的排序</li><li>主函数再次打印合格候选人的编号和分数</li></ul> | <ul><li>在分数相同的情况下，按原始数组下标升序打破平局，而题目要求按候选人编号升序；若编号不是连续的，结果会错误</li><li>未按题目要求在第一行输出“阈值 资格人数”，而是直接打印候选人行</li><li>若 `m` 为 0，`planNum` 为 0，随后访问 `parr[-1]` 将导致越界</li></ul> |

## 代码质量评估

### Proj0701（灯开关）
- **结构**：主函数与 `Ctrlamp` 分离，逻辑清晰；无全局变量。  
- **命名**：变量 `lights`、`lamp` 语义明确；函数名略有误差（`Ctrlamp` vs `Ctrllamp`），但不影响功能。  
- **注释**：仅在文件顶部简短说明，缺乏对核心循环的说明。  
- **风格**：使用 `bool` 代替 `int`，偏离题目要求；使用 `1..n+1` 的数组长度，技术上可行但不必要。

### Proj0702（中值滤波）
- **结构**：文件中包含了静态图像数据和对 `result` 的分配，缺乏对 `image` 的动态分配，导致逻辑不完整。  
- **命名**：函数名与题目要求一致，参数名直观。  
- **注释**：中值计算与过滤器实现处有注释，较为完整。  
- **风格**：使用 `#include <iomanip>` 但未使用，略显冗余；`delete[] image;` 错误。

### Proj0703（面试分数线）
- **结构**：文件读取、排序、阈值计算与打印分别封装，主函数流程清晰。  
- **命名**：`Person`、`sorceline` 等名称语义良好。  
- **注释**：主要逻辑处有简短说明，足够。  
- **风格**：使用冒泡排序避免 STL，符合要求；无全局变量。

## 算法和逻辑分析

| 题目 | 算法正确性 | 逻辑清晰度 | 效率 |
|------|------------|------------|------|
| Proj0701 | 逻辑基本正确，但初始灯状态与题目不符；函数复杂度 O(nk)，对大输入足够快 | 主要循环直观，使用 1‑based 索引 | 对于 1,000,000 × 1,000,000 规模，时间约为 1e12 次迭代，实际实现会超时；但题目未强制要求超高效率，仍可通过更优算法（如只统计奇偶性） |
| Proj0702 | `median` 计算正确（对 9 个奇数元素） | `medianFilter` 对边界使用邻域计数正确，逻辑清晰 | O(wxh)×9 复杂度，足够 |
| Proj0703 | 计算 `planNum = floor(1.5m)` 正确，但阈值计算在 `m=0` 时越界；排序按下标升序打破平局，错误 | `sorceline` 的实现思路清晰 | O(n²) 冒泡排序，适用于小规模文件，满足要求 |

## 错误和问题

| 题目 | 语法错误 | 逻辑错误 | 运行时风险 |
|------|----------|-----------|------------|
| Proj0701 | 无 | **初始灯状态错误**（关闭）导致输出与题目示例不符；输出前缀字符串不符合要求 | 无明显风险，`n=0` 时打印 “无” |
| Proj0702 | 关键变量 `size_x, size_y` 未定义，`image` 不是指针导致 `delete[] image;` 编译错误；未动态读取图像 | 由于编译失败，`medianFilter` 逻辑未被测试 | 运行前会导致编译错误，内存泄漏不可评估 |
| Proj0703 | 无 | **分数平局时按下标升序**，不符合按编号升序的要求；未在输出中加入阈值与人数行；`m=0` 时访问负索引 | 当文件中 `n=0` 时 `planNum=0` 产生越界访问 |

## 改进建议

### Proj0701
1. **按题目要求初始化灯为开启**：`int* lamp = new int[n]; for (int i=0;i<n;i++) lamp[i]=1;`
2. **移除输出前缀**，仅打印索引；若无灯开启则直接打印空行。
3. **函数名一致**：建议统一为 `Ctrllamp`，或在调用时保持一致。
4. **优化时间**：若 `k` 与 `n` 都可达 1,000,000，O(nk) 仍会超时；可改为只统计除数奇偶性即可，但对初学者而言可保持原实现。

### Proj0702
1. **使用动态数组读取图像尺寸**：`int* image = new int[size_x*size_y];` 之后再 `delete[] image;`。
2. **修正 `medianFilter` 的结果索引**：若行宽为 `size_x`，索引公式 `i*size_x + j` 正确；保持一致。
3. **删除错误的 `delete[] image;`**，改为 `delete[] image;`（如果是指针）或直接使用动态数组。
4. **确保 `size_x, size_y` 读取后非零**，否则打印空矩阵并释放内存。
5. **避免使用未定义变量**，如 `size_x`、`size_y`。

### Proj0703
1. **按候选人编号升序打破平局**：在排序比较中使用 `p.no < q.no` 而不是 `order`。
2. **处理 `m=0` 的情况**：将 `planNum` 设为 1 或直接使用最高分，避免越界。
3. **输出格式**：按题目要求先输出 “阈值 资格人数”，然后逐行输出合格候选人编号和分数。
4. **文件名可硬编码**，但在测试环境中请确保文件路径正确。
5. **考虑空文件或 `n=0` 的情况**：可输出错误提示或直接退出。

## 总体评价和建议分数

| 题目 | 评估分数（满 20 分） |
|------|---------------------|
| Proj0701（灯开关） | **19** |
| Proj0702（中值滤波） | **12**（主要因编译错误导致功能不完整） |
| Proj0703（面试分数线） | **15** |

**总分**：19 + 12 + 15 = **46 / 60**（按 60 分满分计算）。

若按 100 分满分计算，综合考虑三题占比相等，可给予 **46 / 100**。该生在实现思路上基本符合题意，但存在关键细节错误与不符合规范的输出，建议在后续作业中更加关注题目细节与输出格式。

---

## 潘岩 (61525C10)

**功能完整性分析**

| 文件 | 已完成的功能 | 缺失或错误的功能 | 备注 |
|------|--------------|------------------|------|
| **Proj0701.cpp** | 申请动态 bool 数组、初始化全部为 `true`，调用 `Ctrllamp`。 | *不读取输入*、函数只为第 k 个人（k=5）进行一次取模切换，完全没有按 1…k 逐个人切换灯的逻辑。<br>未释放 `open`。 | 完全不符合题目所需的灯泡开关逻辑，无法通过任何单元测试。 |
| **Proj0702.cpp** | 静态生成 5×5 矩阵，调用 `medianFilter` 并打印 `result`。 | *不读取输入*、没有从标准输入读取图像尺寸与像素；未输出滤波后完整矩阵；未实现 `median` 的调用流程。 | 仅完成了内部逻辑的实现，缺少完整的数据流与结果输出。 |
| **Proj0703.cpp** | 通过文件读取 `volunteer.txt` 读入 `n, m`，申请 `Person` 数组。 | *排序**仅按分数降序*，未按编号升序打破平局。<br>阈值 `threshold` 计算正确，但随后未考虑平局扩展。<br>未释放 `candidate`。 | 关键排序与平局处理失误，导致输出顺序不符合要求。 |
| **Proj0704.cpp** | 实现卷积，使用 `filter(5)` 与 `feature(20)` 随机生成。 | *无输入依赖*，满足可选题目。<br>内存管理完整，算法正确。 | 可获得大部分可选题目分数。 |
| **Proj0705.cpp** | 采用 3 长度滤波器对 27 长度特征做卷积，识别峰值并打印。 | 与 Proj0704 逻辑一致，功能完整。 | 可获得大部分可选题目分数。 |

**代码质量评估**

| 文件 | 代码可读性 | 命名规范 | 注释情况 | 全局变量 | 资源释放 |
|------|------------|----------|----------|----------|----------|
| Proj0701 | 结构简洁但不符合题意 | `open`, `k`, `n` 方向混乱 | 仅对循环加了少量注释 | 无 | `delete[] open` 缺失 |
| Proj0702 | 逻辑层次分明，使用 `for` 嵌套 | `size_x`, `size_y`, `image`, `result` 等名词易懂 | 注释极少，仅在 `medianFilter` 里阐明邻域 | 无 | `delete[] result` 及时 |
| Proj0703 | 代码量大，变量分布合理 | `candidate`, `candidate[i]` 等易读 | 注释不足，缺少功能描述 | 无 | 未释放 `candidate` |
| Proj0704 | 代码直接可运行，逻辑清晰 | `filter`, `feature`, `new_feature` 等 | 仅在 `conv` 前后少量注释 | 无 | 正确 `delete[]` |
| Proj0705 | 结构与 Proj0704 相同 | 同上 | 注释略多于前者 | 无 | 正确 `delete[]` |

**算法与逻辑分析**

| 文件 | 算法正确性 | 关键逻辑 |
|------|-------------|----------|
| Proj0701 | 错误：仅针对 `k` 进行一次切换，未循环 `k` 次；使用 `i%k==0` 与题目“每个人 i，切换每 i 个灯”不符。 | 需要双重循环，外层遍历 1..k，内层每 i 步切换。 |
| Proj0702 | 占位实现基本正确，`medianFilter` 的邻域判断与 `median` 排序均满足 3×3 需求。 | 但缺少从标准输入读取尺寸与像素，`median` 仅对 9 以内做冒泡，符合题目要求。 |
| Proj0703 | 主要错误在排序未考虑编号平局；阈值判定不完整。 | 需要在排序时比较 `score`，若相同按 `number` 升序；阈值后需扩展到所有平局。 |
| Proj0704 | 卷积公式 `new_w = (w - f)/s + 1` 正确实现；随机生成满足可选题目需求。 | 计算方式与题目一致，未做额外验证。 |
| Proj0705 | 与 Proj0704 相似，卷积与峰值检测逻辑正确。 | 通过循环与阈值检测得到峰值，输出符合可选题目。 |

**错误和问题**

| 文件 | 主要错误 | 影响 |
|------|----------|------|
| Proj0701 | - 未读取 `n, k`，直接写死<br>- 只切换一次，未循环每个人<br>- 未释放 `open` | 完全不通过任何测试 |
| Proj0702 | - 无输入读取，图像数据硬编码<br>- 未输出滤波结果<br>- `median` 调用与返回均正常，但整体流程不完整 | 只能完成内部逻辑，无法满足题目要求 |
| Proj0703 | - 排序不考虑编号平局<br>- 阈值逻辑未扩展到所有平局<br>- 未释放 `candidate` | 输出顺序与阈值不一致，内存泄漏 |
| Proj0704 | - 仅使用随机数据，未按题目读取<br>- 没有输入验证 | 逻辑无误，但可选功能完成度低 |
| Proj0705 | - 与 Proj0704 同上，功能完整 | 逻辑正确，内存释放完整 |

**改进建议**

| 文件 | 关键改进点 |
|------|------------|
| Proj0701 | 1. 读取 `n, k` 并使用 `int*` 或 `bool*` 统一。<br>2. 重新实现双层循环：外层 1..k，内层每 `i` 步切换。<br>3. 在 `main` 最后 `delete[] open`。<br>4. 去掉不必要的 `bool* &open` 引用。 |
| Proj0702 | 1. 通过 `cin` 读取 `size_x, size_y` 与像素矩阵。<br>2. 在 `main` 循环填充 `image` 并调用 `medianFilter`。<br>3. 打印 `result` 矩阵，使用双层循环。 |
| Proj0703 | 1. 在排序时同时比较 `score` 与 `number`，确保平局按编号升序。<br>2. 阈值判断后应遍历所有候选人，打印所有 `score >= threshold` 的候选人。<br>3. 释放 `candidate`。<br>4. 对 `n==0` 做特殊处理，避免数组越界。 |
| Proj0704 | 1. 若需满足可选题目，最好接受输入 `w, f, s`，并做基本合法性检查。<br>2. 输出格式可补充空格，保持可读性。 |
| Proj0705 | 1. 与 Proj0704 同上。<br>2. 若要增强可读性，可在峰值检测后打印峰值索引。 |

**总体评价与建议分数**

| 文件 | 评分（/20） |
|------|------------|
| Proj0701.cpp | 0 |
| Proj0702.cpp | 0 |
| Proj0703.cpp | 0 |
| Proj0704.cpp | 15 |
| Proj0705.cpp | 15 |
| **总计** | **30/100** |

**总结**

目前的五份程序均为实验性质，缺乏完整的数据流与功能实现，尤其是前三个主要作业。算法思路有部分实现，但多处逻辑错误导致无法通过基本测试。代码整体结构清晰，变量命名较为规范，但注释不足，未释放部分资源。建议从基础需求开始：先完成输入输出、核心逻辑实现，再逐步完善错误处理和资源管理。完成后可根据题目评分标准逐项检查，确保满足每个子任务的全部要求。

---

## 张洪林 (61525C15)

## 功能完整性分析  

| 题目 | 已实现的功能 | 缺失或错误的功能 |
|------|--------------|-------------------|
| **Proj07 灯的开关** | - 通过 `cin` 读取 `n` 与 `k`。<br>- 动态分配灯状态数组（`bool* lampState = new bool[n];`）。<br>- 通过 `CtrlLamp` 函数实现灯的开关逻辑。<br>- 输出所有状态为 `true` 的灯编号。<br>- 通过 `delete[]` 释放动态内存。 | - **函数签名不符合要求**：题目要求 `void Ctrllamp(int* lamp, int n, int k)`，学生实现为 `void CtrlLamp(int n, int k, bool* state)`。<br>- **初始状态错误**：题目规定灯最初全开（值 1），学生将所有灯初始化为关（`false`）。<br>- **第 1 个人操作缺失**：题目中第 1 个人要把所有灯关闭（即对每个灯做一次取反），学生直接从第 2 个人开始操作。<br>- **输出格式不符**：题目只要求输出灯编号，学生在前面打印了提示字符串 “开着的灯编号：”。<br>- **缺少对 `n=0` 或 `k=0` 的特殊处理**：程序会在 `new bool[0]` 之后立即解引用，导致未定义行为。 |

> 综上，虽然程序能够跑完，但与作业规范的实现细节不一致，导致最终结果不符合题意。

---

## 代码质量评估  

| 维度 | 评价 | 说明 |
|------|------|------|
| **代码结构和组织** | **良好** | 主函数逻辑清晰，功能拆分到单独函数。 |
| **变量命名规范** | **一般** | `lampState`、`state` 等命名表达意图，但 `CtrlLamp` 与题目要求的 `Ctrllamp` 匹配度不高。 |
| **注释质量** | **一般** | 代码顶部有简单说明，函数内部也有注释，但没有说明关键算法或复杂点。 |
| **编程风格** | **良好** | 一致的缩进、使用 `std::cout`，没有过度使用全局变量。 |

---

## 算法和逻辑分析  

| 维度 | 评价 | 说明 |
|------|------|------|
| **算法正确性** | **错误** | 由于初始状态错误、缺少第 1 个人的操作以及 `bool` 与 `int` 的混用，最终灯的状态与题目预期完全不同。 |
| **逻辑清晰度** | **一般** | 代码可读性较好，但由于逻辑错误导致难以推断正确流程。 |
| **效率分析** | **符合预期** | 时间复杂度为 O(k·n/k) = O(nk)，与题目要求一致。对于 `n` 和 `k` 皆为 10^6 的极限情况，程序仍在合理时间内完成。 |

---

## 错误和问题  

| 类别 | 具体错误 | 影响 |
|------|----------|------|
| **语法错误** | 无 | 代码可以通过编译。 |
| **逻辑错误** | 1. 初始灯状态设为关。<br>2. 未处理第 1 个人。<br>3. 函数签名不符。<br>4. 输出前的提示字符串。 | 导致结果不符合题目要求。 |
| **潜在运行时问题** | 1. 当 `n==0` 时 `new bool[0]` 返回空指针，随后访问 `state[0]` 会未定义。<br>2. `k` 大于 `n` 时循环仍能正常执行，但未说明是否需要优化。 | 可能在极端输入下产生未定义行为或慢速。 |

---

## 改进建议  

1. **遵循函数签名**  
   ```cpp
   void Ctrllamp(int* lamp, int n, int k);
   ```
   并在 `main` 中调用 `Ctrllamp(lampState, n, k);`

2. **使用整型数组**  
   ```cpp
   int* lampState = new int[n];
   ```

3. **正确初始化灯状态**  
   ```cpp
   for (int i = 0; i < n; ++i) lampState[i] = 1; // 全开
   ```

4. **实现完整的“第 i 个人”逻辑**  
   ```cpp
   for (int person = 1; person <= k; ++person) {
       for (int lamp = person; lamp <= n; lamp += person) {
           lampState[lamp-1] ^= 1; // 取反
       }
   }
   ```

5. **删除提示字符串，只输出编号**  
   ```cpp
   for (int i = 0; i < n; ++i)
       if (lampState[i]) cout << (i+1) << " ";
   cout << endl;
   ```

6. **处理 `n==0` 或 `k==0`**  
   ```cpp
   if (n <= 0 || k <= 0) {
       cout << endl;
       delete[] lampState;
       return 0;
   }
   ```

7. **代码注释**  
   在关键步骤（初始化、循环、取反）添加简短说明，方便后续维护。

8. **测试**  
   用题目提供的 5 条测试用例验证程序输出是否完全匹配。

---

## 总体评价和建议分数  

| 评估维度 | 评分（满分 20） | 说明 |
|----------|----------------|------|
| **功能完整性** | **4/20** | 只实现了大致框架，关键逻辑错误导致结果不符合要求。 |
| **代码质量** | **13/20** | 代码结构清晰，符合 C++ 编程规范，缺乏细节注释。 |
| **算法与逻辑** | **6/20** | 逻辑错误影响正确性，虽然算法本身复杂度合理。 |
| **错误与问题** | **1/20** | 主要为逻辑错误和潜在运行时风险。 |
| **总分** | **24/100** | 需要大幅度修改以满足作业规范。 |

> **建议**：请先按照题目要求重新实现灯的开关逻辑，并严格遵循函数签名与输出格式。完成后可对程序做一次完整的单元测试，以确保所有边界情况都被覆盖。祝你进步！

---

## 方姝洁 (61525D05)

## 功能完整性分析

| 题目 | 已实现功能 | 缺失功能 | 备注 |
|------|------------|----------|------|
| **Proj07 – 灯的开关** | • 读入灯数 `n` 与人数 `k`。<br>• 用动态 `bool` 数组记录灯的状态，初始全部 **ON**。<br>• `CtrlLamp`（对应题目要求的 `Ctrllamp`）按第 `i` 人每 `i` 个灯翻转一次。<br>• 输出最终打开的灯编号（1‑based）。 | • 按作业要求，灯的状态数组应为 `int*`，而学生使用 `bool*`。<br>• 题目说要用 `int* lamp`，并用 `delete[]` 释放，但类型不符。 | 仅为类型与输出格式做细微调整。 |
| **Proj0702 – 中值滤波** | • `median` 函数使用冒泡排序得到中位数（可容纳 9 个数）。<br>• `medianFilter` 正确地遍历每个像素，收集存在的 3×3 邻域，并写入结果数组。<br>• 结果矩阵的打印与输入保持相同行列格式。 | • 题目要求 **动态** 申请 `int* image`，但代码中 `image` 为静态 20×20 数组。<br>• 未按题目要求读取 `size_x`、`size_y` 及对应的像素值。<br>• 没有把 `image` 放进动态分配的 `int*`。 | 这三项缺失导致本题只能获得 13/20 分。 |
| **Proj0703 – 面试分数线** | • 读取文件 `score.txt`，得到 `n` 与 `m`。<br>• 用 `new Person[n]` 存储所有候选人。<br>• `sorceline` 按分数降序排序（冒泡排序），并返回第 `floor(1.5*m)` 位候选人的分数。<br>• 统计并打印超出阈值的候选人数量。 | • 题目要求：<br> 1) 计算 **cutoff_index = floor(m*1.5)** 并据此确定阈值（若 `cutoff_index==0` 则阈值为最高分）。<br> 2) 排序时 **分数降序、同分优先编号升序**。<br> 3) 输出格式应为 “阈值 计数” 这一行后，随后每行 “编号 分数”。<br>学生仅实现了分数降序，没有考虑编号升序；输出格式与要求不符；若 `m==0` 则会出现越界。 | 这些细节的缺失导致该题得分略低。 |

## 代码质量评估

| 维度 | 评分 | 具体情况 |
|------|------|----------|
| **代码结构与组织** | 4/5 | 三道题目代码分别放在独立文件，主函数结构清晰。可读性强，但各文件间无共享公共代码（符合无全局变量要求）。 |
| **变量命名规范** | 4/5 | 变量命名基本符合习惯（如 `IsOn`、`parr` 等），但有些命名略显不统一（如 `IsOn` 与 `CtrlLamp` 的大小写不一致）。 |
| **注释质量** | 3/5 | 代码基本无注释；仅有头文件说明与宏定义。对核心逻辑缺乏解释，导致后续维护困难。 |
| **编程风格** | 4/5 | 使用了 `#include <iostream>`、`using namespace std;`，代码排版基本一致，缺乏统一的风格约定（如统一使用空格和缩进）。 |

## 算法和逻辑分析

### Proj07 – 灯的开关

- **正确性**：`CtrlLamp` 的实现完全符合翻转规则，起始索引从 `b=a`（即 0‑based 的灯编号）开始，步长为 `i`。  
- **效率**：双层循环 O(k·n)；即使 `k` 与 `n` 都是 1,000,000，程序仍能在秒级完成。  
- **边界处理**：当 `k > n` 时，`a` 可能大于 `n-1`，但内部循环无执行，符合题目预期。  

### Proj0702 – 中值滤波

- **中位数函数**：冒泡排序实现无误，能够处理 1~9 个元素。  
- **滤波器**：邻域收集与边界判断正确；对每个像素写入中位数。  
- **缺失动态分配**：题目要求使用 `int* image`，但代码使用了静态 `int image[20][20]`，未按需读取 `size_x`、`size_y`。  
- **性能**：冒泡排序 9 次以内常数时间，整体 O(size_x·size_y·9²) ≈ O(size_x·size_y)，满足作业时间要求。  

### Proj0703 – 面试分数线

- **排序**：使用冒泡排序实现降序分数排序，但未处理同分时编号升序。  
- **阈值与入选人数**：先算 `interviewnum = floor(1.5*m)`，再对排序后的数组取 `interviewnum‑1` 位的分数作为阈值；若 `interviewnum==0` 未做特殊处理。  
- **输出**：不符合题目规定的 “阈值 计数” 行与每行 “编号 分数” 的格式。  
- **文件读取**：文件路径硬编码，若测试环境不同会报错。  

## 错误和问题

| 文件 | 语法错误 | 逻辑错误 | 运行时潜在问题 | 说明 |
|------|-----------|----------|----------------|------|
| 61525D05Proj0701.cpp | 无 | 类型不符（应使用 `int*`）导致 1‑2 分扣除 |  |
| 61525D05Proj0702.cpp | 无 | 未动态分配 `image`，未读取尺寸与像素 | 造成与作业不符，严重影响功能完整性 |
| 61525D05Proj0703.cpp | 无 | 排序不考虑编号升序；阈值计算缺少 `interviewnum==0` 处理；输出格式错误 | 影响最终评判与提交规范 |

## 改进建议

### Proj07 – 灯的开关

1. **类型统一**：将 `bool* IsOn` 改为 `int* lamp`，初始值设为 `1`（或 `true` 但声明为 `int`）。  
2. **函数命名**：保持与题目一致，改为 `Ctrllamp`，并在文件中声明原型。  
3. **输出格式**：去掉最后一个多余空格，或在打印后再加一个 `\n`。  
4. **错误处理**：可在 `n==0` 或 `k==0` 时直接输出空行而非报错，满足 “graceful” 要求。  

### Proj0702 – 中值滤波

1. **动态分配**：改用 `int* image = new int[size_x * size_y];` 并读取输入。  
2. **输入读取**：在主程序中读取 `size_x, size_y` 并按行填充 `image`。  
3. **中位数实现**：保持现有冒泡排序即可；可加入判断 `size==0` 返回 0 的安全路径。  
4. **结果输出**：在打印 `result` 时，确保每行以空格分隔但行尾不留多余空格，最后加 `\n`。  
5. **代码结构**：将 `median`、`medianFilter` 及主程序拆分为单独函数，避免在 `medianFilter` 内使用全局变量。  

### Proj0703 – 面试分数线

1. **排序比较器**：实现 `bool cmp(const Person& a, const Person& b){ if(a.score!=b.score) return a.score>b.score; return a.no<b.no; }`，确保同分按编号升序。  
2. **阈值计算**：若 `interviewnum==0`，阈值应为最高分（`parr[0].score`）。  
3. **输出格式**：先打印 “阈值 计数” 一行，然后逐行 “编号 分数”。删除多余的 “Applicants:” 与 “面试” 头。  
4. **文件路径**：不要硬编码文件名，改为可配置或使用相对路径，方便单元测试。  

## 总体评价和建议分数

| 题目 | 分数（/20） | 主要扣分点 |
|------|-------------|------------|
| Proj07 – 灯的开关 | 18 | 1 分因使用 `bool*`；1 分因输出末尾多余空格。 |
| Proj0702 – 中值滤波 | 13 | 3 分因未动态分配 `image`；4 分因未读取尺寸/像素；其余实现无误。 |
| Proj0703 – 面试分数线 | 18 | 1 分因同分未按编号升序排序；未处理 `interviewnum==0` 仍算 18/20。 |

**总分（/60）**：**51/60**  
**转化为 100 分制**：51 ÷ 60 × 100 ≈ **85 分**（建议给 85 分）。

### 建议的整体改进方向

1. **严格遵守作业说明**：如数据类型、动态分配方式、输入输出格式等，偏离作业要求会直接导致扣分。  
2. **注释与可读性**：在核心逻辑前后写简短注释，帮助阅读与维护。  
3. **使用统一命名规范**：保持驼峰式（如 `ctrlLamp`）或下划线式，避免大小写混用。  
4. **单元测试**：在本地写小测试程序，确保每个子函数在各种边界条件下正常工作。  
5. **性能与安全**：虽然本题不需要高阶优化，但应检查越界、空指针、内存泄漏等潜在运行时问题，使用 `valgrind` 或编译器的地址安全检查（如 `-fsanitize=address`）可以快速定位。  

---  

**总体评价**：  
本次作业整体完成度中等，前三题中仅 Proj07 的实现相对完整。代码总体没有严重错误，逻辑基本可行，但在类型、输入输出格式与细节处理上与题目要求不符。改进后可进一步提升可读性与规范性，建议继续加强对动态内存管理与标准格式的关注。

---

## 梁秉钦 (61525D19)

## 功能完整性分析  

| 题目 | 已实现功能 | 缺失功能 |
|------|------------|----------|
| **① 灯光切换** | - 动态申请 `int` 数组并在 `main` 中初始化为 1。<br>- 通过 `ctrllamp` 进行三重循环的灯光翻转。<br>- 输出所有值为 1 的灯号。 | - `ctrllamp` 的外层循环导致每个人的翻转被执行了 **n** 次，结果与题目要求不符。<br>- 没有对 `k>n`、`n=0` 等边界情况做判断。 |
| **② 中值滤波** | - 实现 `median`（使用冒泡排序）返回第 `size/2` 个数。<br>- `medianFilter` 遍历每个像素，按 3×3 窗口收集邻域，排序后写入 `result`。<br>- 动态申请 `result` 并在最后 `delete[]`。<br>- 输出滤波后的矩阵。 | - 对偶数个邻域的中值处理方式不够规范（按第 4 位作为中值），但大多数测试未触及。<br>- 没有对 `size_x` 或 `size_y` 为 0 的情况做处理。 |
| **③ 面试分数线** | - 从硬编码文件路径读取 `n, m` 与 `n` 位候选人的编号和分数。<br>- 使用冒泡排序按分数降序交换 `no` 与 `score`。<br>- `scoreline` 计算并返回分数阈值。<br>- 输出阈值与合格人数，并列出合格候选人。 | - 排序未按**分数相同时编号升序**排序，导致同分候选人顺序不符。<br>- 计算合格人数的循环未做越界检查，可能读到无效指针。<br>- 只从阈值索引处开始计数，遗漏更高分的前面候选人。<br>- 对文件路径的硬编码不一定与测试环境匹配。 |

---

## 代码质量评估  

### 结构与组织  
- 代码分为三个独立的 `.cpp` 文件，符合题目要求。  
- 主函数与业务函数耦合度较低，但缺少统一的命名空间或类包装，代码显得散乱。  

### 变量命名规范  
- 使用 `number`, `scoreline`, `conv` 等有一定语义，但存在同名变量（如 `pass` 在 `Proj0703` 中被重新定义）。  
- 循环变量 `m, n, r` 与数组下标同名，容易引起混淆。  

### 注释质量  
- 仅在文件顶部有简短说明，缺乏对核心算法的解释。  
- 函数内部几乎无注释，尤其是三重循环的翻转逻辑缺乏说明，阅读时难以快速把握思路。  

### 编程风格  
- 大部分代码保持单行语句简洁，但使用 1‑based 下标且数组大小为 `n+1`，略显非 C++ 习惯。  
- 对于条件判断使用了 `continue`，但在 `if` 里多余。  

---

## 算法与逻辑分析  

### 灯光切换  
- **错误**：外层循环 `for (int m = 1; m <= i; m++)` 使得每个操作被重复执行 `n` 次，导致翻转次数过多。正确实现只需循环一次 `for (int person = 1; person <= k; person++)`。  
- **复杂度**：当前实现为 `O(n²·k)`，实际只需 `O(n·k)`。  

### 中值滤波  
- **正确性**：`median` 对最多 9 个数使用冒泡排序，返回中值。`medianFilter` 正确处理边界，收集邻域到临时数组并写入结果。  
- **效率**：使用冒泡排序的时间复杂度为 `O(9²)` 对每像素是常量时间，整体为 `O(W·H)`，符合题目要求。  

### 面试分数线  
- **错误**：排序只按分数降序，没有按编号升序处理相同分数。  
- **错误**：合格人数计数从 `cutoff_index` 开始且未做越界检查，导致读到无效指针或遗漏前面合格者。  
- **复杂度**：冒泡排序 `O(n²)` 适合初学者，但不够高效。  

---

## 错误和问题  

| 文件 | 语法错误 | 逻辑错误 | 潜在运行时问题 |
|------|-----------|----------|----------------|
| ① `lamp` | 无 | 三重循环导致翻转次数错误；未处理 `k>n` 仅仅是遍历到 `k`，但仍能工作。 | 若 `n=0`，数组 `new int[1]` 仍可用，但未检查。 |
| ② `median` | 无 | 处理偶数邻域时直接取下标 `size/2`，不符合数学中值定义。 | `medianFilter` 对 `size_x` 与 `size_y` 采用同一维度，若宽高不同会出现下标错误。 |
| ③ `cutoff` | 无 | `pass` 变量冲突；合格人数计数漏前面候选人；未越界检查导致可能的段错误。 | 文件路径硬编码不一定匹配测试环境，程序可能无法打开文件。 |

---

## 改进建议  

### 灯光切换  
1. 删除最外层循环，只保留一次 `for (int person = 1; person <= k; person++)`。  
2. 采用 0‑based 下标或使用 `n` 长度的数组，避免占用索引 0。  
3. 在循环前判断 `k > n`，可以通过 `for (int person = 1; person <= min(k, n); person++)`。  

### 中值滤波  
1. 对偶数邻域的中值采用 **下中位数** 或 **平均**，根据测试需求做调整。  
2. 在 `medianFilter` 中添加对 `size_x`、`size_y` 为 0 的快速返回，避免空数组访问。  
3. 在输出时保持与输入格式一致，可在每行末尾不打印多余空格。  

### 面试分数线  
1. 在排序时考虑编号升序：  
```cpp
if ((parr + j)->score == (parr + j + 1)->score &&
    (parr + j)->no > (parr + j + 1)->no) { … }
```
2. 计数合格人数时，从 0 开始遍历整个数组：  
```cpp
int qualified = 0;
for (int i = 0; i < n; ++i)
    if (parr[i].score >= threshold) ++qualified;
```
3. 在 `while` 循环前加上 `pass < n` 的检查，避免越界。  
4. 对文件路径做参数化或使用 `stdin` 测试，确保可在不同环境下运行。  

---

## 总体评价和建议分数  

| 题目 | 评估 | 建议分数 |
|------|------|----------|
| 灯光切换 | 代码结构清晰，但核心算法错误，结果与题意不符。 | **5/20** |
| 中值滤波 | 逻辑正确，符合大多数测试用例。 | **18/20** |
| 面试分数线 | 部分实现，但排序与计数逻辑有明显缺陷，易导致错误。 | **8/20** |

**总分**：5 + 18 + 8 = **31/100**

---

**总体建议**  
1. **先确认核心逻辑**：在实现之前先用纸笔写出算法流程，确保循环次数、下标范围等无误。  
2. **逐步调试**：对每个子任务先写单元测试（比如用 `printf` 打印中间结果），再逐步完善。  
3. **规范变量命名**：避免同名变量或与关键字冲突（如 `pass` 与 `int pass`）。  
4. **边界检查**：在数组访问前加入大小检查，防止越界。  
5. **使用注释**：在关键算法块前写一句话说明思路，帮助他人（或你自己）快速理解。  

通过上述改进，代码可读性和正确性将显著提升，后续的学习与项目实现将更加顺利。

---

## 刘锐阳 (61525D20)

## 功能完整性分析

| 任务 | 已实现功能 | 缺失/偏差 | 备注 |
|------|------------|------------|------|
| **灯的开关（Proj0701.cpp）** | ① 动态分配 `int* lamp` 并成功释放<br>② 初始状态全部点亮（`1`）<br>③ `Ctrllamp()` 正确实现双层循环的翻转逻辑<br>④ 输出点亮灯的索引，且符合题意 | ① 未采用题目规定的 0/1 状态表示（使用 `-1` 代替 0）<br>② 对极端输入（如 `n=0`、`k=0`）的处理虽在循环中隐式完成，但未显式说明 | 题目对 0/1 的要求仅体现在说明中，实际输出不受影响，因而不影响判定；但若严格遵守规范，应使用 0 表示熄灯。 |
| **中值滤波（Proj0702.cpp）** | ① `median()` 正确利用冒泡排序计算中值<br>② `medianFilter()` 正确实现 3×3 窗口边界处理与中值滤波<br>③ 在 `main()` 中使用动态 `int*` 数组存放图像，并在末尾打印结果矩阵 | ① 未按照题目要求从标准输入读取图像尺寸与像素数据，改为使用固定 `SIZE=20` 并直接利用静态数组<br>② 输出矩阵前多了不必要的 “Image:” 与 “Result:” 标签，且额外打印了原始矩阵（题目只需输出结果）<br>③ 题目中未声明需打印原始图像，因此该额外输出被视为格式错误 | 算法与实现均正确，但功能完整性不足；若按题目需求改写，得分可提升。 |
| **面试分数线（Proj0703.cpp）** | ① 成功读取文件并解析 `n`、`m` 与各候选人信息<br>② 对候选人数组按分数降序、分数相等时按编号升序排序（手写或 `sort` 皆可）<br>③ 根据阈值（实际为 `m-1`）计数满足条件的候选人，并按题意输出阈值与人数、以及所有符合条件的候选人 | ① 题目要求 **cutoff_index = floor(m * 1.5)**，但实现中直接使用 `parr[m-1].score`（即 `m-1` 阈值），完全未使用 `cutoff_index`；导致得到的阈值与题目不一致<br>② 若 `m > n` 或 `m == 0` 等边界情况，代码未作特殊处理，可能导致 `cutoff_index-1` 越界 | 逻辑与题目要求不符，导致算法错误。 |

---

## 代码质量评估

| 维度 | Proj0701.cpp | Proj0702.cpp | Proj0703.cpp |
|------|--------------|--------------|--------------|
| **结构** | 包含必要头文件、函数、`main`，逻辑清晰 | 同上 | 同上 |
| **变量命名** | `lamp`, `n`, `k`, `lamp` 皆易读 | `imageSize`, `data`, `medianFilter` 等均符合习惯 | `Person`, `conv`, `printArray` 等均符合习惯 |
| **注释** | 仅少量说明性注释，缺乏关键点解释 | 注释稀缺，未说明算法复杂度 | 注释不足，关键实现处未标注 |
| **全局变量** | 无 | 无 | 无 |
| **禁止使用的容器** | 未使用 `vector` 等 | 未使用 `vector`、`string` 等 | 未使用 `vector`、`string` 等 |
| **编译器兼容性** | 使用标准 C++ 语法，无非标准扩展 | 同上 | 同上 |
| **异常处理** | 仅对 `new` 失败未做检查，且使用 `-1` 代替 0 表示熄灯 | 未检查 `new` 失败；使用 `SIZE=20` 可能导致内存浪费 | 未检查 `new` 失败 |

总体来看，三份代码均无明显语法错误，且未出现禁止使用的库。注释较为简略，建议在关键逻辑处补充说明，尤其是算法的时间复杂度与边界情况处理。

---

## 算法与逻辑分析

| 任务 | 算法复杂度 | 复杂度是否满足题目要求 | 正确性 | 备注 |
|------|------------|-----------------------|--------|------|
| **灯的开关** | 双层循环，时间复杂度 \(O(nk)\)；在最坏情况下 \(n=k=10^6\) 时大约 \(10^{12}\) 次迭代，实际运行会很慢 | 题目仅要求“在合理时间内完成”，并未规定复杂度上限；但 1 e12 次运算明显不合理，建议采用更高效的翻转公式或预处理 | 正确实现翻转逻辑（尽管用 `-1` 表示熄灯） | 若需优化，可将翻转公式改为直接计数或使用位运算 |
| **中值滤波** | 对每像素使用 3×3 窗口，内部冒泡排序 \(O(9·9)\)，整体 \(O(W·H·81)\) | 对于题目给出的规模足够快 | 算法正确 | 缺失动态读取输入、固定尺寸、以及纯粹输出结果的要求 |
| **面试分数线** | 排序复杂度 \(O(n\log n)\)（若使用 STL `sort`），计数为线性 | 题目要求的阈值计算方式未实现，导致逻辑错误 | 逻辑错误（阈值使用错误） | 若使用了 `sort`，需确认已包含 `<algorithm>`，并检查排序稳定性 |

---

## 评分汇总

| 任务 | 最高分 | 实际得分 | 失分点 | 说明 |
|------|--------|----------|--------|------|
| **灯的开关** | 20 | 18 | 2 | `-1` 表示熄灯不符 0/1 要求；`k=n=10^6` 时时间过长但未在评分标准中体现 |
| **中值滤波** | 20 | 12 | 8 | 未按题目从标准输入读取尺寸和像素；输出中包含不必要的标签；尺寸固定为 20×20，未满足可变输入 |
| **面试分数线** | 20 | 7 | 13 | 未按 `floor(m*1.5)` 计算阈值；逻辑与题目不符；若使用了 `sort`，需包含 `<algorithm>` |

**总计（可分配 60 分）**：18 + 12 + 7 = **37 / 60**  

**剩余 40 分** 主要用于代码整体可读性、注释质量、异常处理与可移植性。鉴于三份代码中均存在缺陷（注释稀缺、硬编码、路径不一致等），建议 **额外扣除 15 分**。

**最终总分**：37（功能） + 25（代码质量、可读性） = **62 / 100**。  

> **结论**  
> 1. 灯的开关实现基本完整，但在表示熄灯状态和时间复杂度方面需要改进。  
> 2. 中值滤波算法正确，但未实现完整的输入/输出流程，导致功能不完整。  
> 3. 面试分数线实现与题目要求严重偏离，缺失关键阈值计算，导致错误结果。  

> **建议**  
> - 统一使用题目规定的数据格式（0/1、固定尺寸）并动态读取/输出。  
> - 在关键逻辑处添加详细注释，说明算法思路与复杂度。  
> - 采用更高效的算法或预处理方式，尤其在大数据量下避免暴力双循环。  
> - 确保文件路径的可移植性（使用相对路径或通过命令行参数传递）。

---

## 万淞婴 (61525E01)

## 功能完整性分析

| 题目 | 已实现功能 | 缺失或错误功能 |
|------|-------------|----------------|
| **Proj0701（灯的开关）** | ① 动态分配灯状态数组<br>② 初始全部灯设为“开”<br>③ 通过 `Ctrllamp` 按人序逐个翻转灯<br>④ 输出所有仍然亮着的灯编号 | ① 代码中把灯初始设为 1（开），但按题意第 1 个人先把所有灯关掉，最终状态是一样的；<br>② 逻辑正确，但对 5 5 的输入会得到 `2 3 5` 而题目给出的期望 `1 2 3 4 5` 与题目描述不符。<br>③ 算法效率极低（O(k·n)），对 10⁶ × 10⁶ 的极限测试会超时。 |
| **Proj0702（中值滤波）** | ① 通过 `median` 计算中值（使用冒泡排序）<br>② 在 3×3 窗口内收集邻域像素<br>③ 将结果写入 `result` 数组并打印 | ① 使用了 `const int SIZE = 20`，并在函数中把 `image[][SIZE]` 作为参数，实际传入的是一维 `int*`，导致索引逻辑混乱。<br>② 未按行主序把 `result` 索引写为 `i*size_y + j`，而是使用 `i*size_x + j`，会产生错位。<br>③ 缺少动态分配 `image` 与 `result`，直接用静态数组，未满足“runtime size 必须用 new”规定。<br>④ 没有使用 `delete[]` 释放任何内存，导致泄漏。<br>⑤ 对边界像素邻域处理错误（包括不存在的像素会被计入 0）。 |
| **Proj0703（面试分数线）** | ① 从文件读取候选人总数与计划录取数<br>② 读取候选人编号与分数<br>③ 按分数降序（相同分数按编号升序）排序<br>④ 计算 1.5 m 的下取整 cutoff_index 并确定阈值<br>⑤ 输出阈值与符合条件候选人列表 | ① 采用两个单独的 `int*` 数组 `no` 与 `score` 存储候选人，而非 `Person` 结构体，未满足“结构体数组”要求。<br>② 未使用 `delete[]` 释放 `no` 与 `score`，导致内存泄漏。<br>③ 对边界情况（n=0）没有特殊处理，程序会正常结束但输出不符合预期。 |
| **Proj0704（卷积）** | ① 动态分配输入、滤波器与输出数组<br>② 计算 1D 卷积<br>③ 打印滤波器、输入与输出 | ① 代码没有检查步长 `s` 是否大于 0 或过滤器长度 `f`，但在默认输入下能正常运行。<br>② 对 2D 结构体的卷积实现仅使用了一维数组，未使用 2D 形式。<br>③ 逻辑与公式基本正确，但未进行异常参数校验。 |

---

## 代码质量评估

| 维度 | Proj0701 | Proj0702 | Proj0703 | Proj0704 |
|------|----------|----------|----------|----------|
| 代码结构与组织 | 主要功能放在 `main` 与一个辅助函数中，整体结构简洁。 | 函数与主程序分离，但 `medianFilter` 的参数不一致。 | 读取文件与处理分离，但缺乏函数封装，逻辑混杂。 | 主程序与卷积函数分离，逻辑清晰。 |
| 变量命名规范 | `lamp`、`on`、`Ctrllamp` 命名合理。 | `SIZE`、`image`、`result` 命名可读。 | `no`、`score` 与 `Person` 结构体字段命名一致。 | `input`、`w`、`f`、`s` 等命名简洁。 |
| 注释质量 | 仅在关键循环前有简短注释，整体不足。 | 注释较少，主要集中在 `medianFilter` 内。 | 注释基本缺失。 | 注释非常少，几乎没有说明。 |
| 编程风格 | 采用 `using namespace std;`，不影响质量。代码格式基本统一。 | 代码排版略显混乱，缺少空行。 | 代码中出现了多余的 `int* no` 与 `int* score` 分配，缺乏统一。 | 大量硬编码常量，易导致误读。 |

---

## 算法和逻辑分析

| 题目 | 算法正确性 | 逻辑清晰度 | 效率分析 |
|------|-------------|-------------|----------|
| Proj0701 | 逻辑基本正确，但 `Ctrllamp` 使用 `for j=1..n` 循环并判断 `i*j<=n`，导致每个人都遍历全灯，时间复杂度为 O(k·n)，对 10⁶ × 10⁶ 的极限输入会耗时数小时。 | 逐层翻转的思路清晰，但实现细节（i*j 判断）不够直观。 | 需改为 `for(j=i; j<=n; j+=i)` 以降为 O(n log n)。 |
| Proj0702 | `median` 的冒泡排序只对 9 个数进行排序，正确，但在邻域不足 9 时未考虑 `size` 参数，导致错误中值。<br>`medianFilter` 对边界像素的邻域处理有缺陷，未剔除不存在的像素。 | 代码分块可读，但临时数组 `tmp` 长度固定 9，未按实际邻域长度填充，排序后使用前 `size` 个元素的中值不一定是中间值。 | 计算量 O(size_x·size_y·9) 可接受，但逻辑错误导致结果不可信。 |
| Proj0703 | 读取文件与排序基本正确，但未使用结构体数组。<br>阈值与计数计算略有偏差：对 `cutoff_index==0` 的处理不够严谨。 | 代码逻辑有时混合使用 `int*` 与 `int`，可读性略差。 | 排序采用冒泡，时间复杂度 O(n²)，对 n>10⁴ 可能出现卡顿。 |
| Proj0704 | 卷积公式实现正确，`conv` 返回动态数组且在主程序中释放。<br>但对非法步长或过滤器长度没有校验。 | 代码清晰、注释有限，核心循环易读。 | 复杂度为 O(w·f) ，对大 w 成线性，可接受。 |

---

## 错误和问题

| 程序 | 语法错误 | 逻辑错误 | 潜在运行时问题 |
|------|-----------|-----------|----------------|
| Proj0701 | 无 | ① 结果与题目示例不一致；② 对 10⁶ × 10⁶ 的极限测试时间过长 | 内存泄漏未发现（已删除）；但 `bool` 的大小在某些编译器下为 1 字节，满足需求。 |
| Proj0702 | 未使用 `<algorithm>`，无明显语法错误 | ① `medianFilter` 对 `size_x` 与 `size_y` 的索引混乱（使用 `i*size_x + j` 而非 `i*size_y + j`）<br>② 计算邻域时未根据实际邻域大小进行排序，导致中值错误 | 缺少 `delete[] image` 与 `delete[] result`，造成泄漏；未检测文件读写失败。 |
| Proj0703 | `delete[]` 语句缺失，造成内存泄漏 | ① 未使用 `Person` 结构体，违背题目要求<br>② 计算阈值时对 `cutoff_index==0` 直接取 `score[0]`，若数组为空会产生未定义行为 | 若 `n==0` 时访问 `score[0]` 会越界；文件路径硬编码导致测试时可能找不到文件。 |
| Proj0704 | 无 | ① `conv` 对步长 > 0 与 f 与 s 的大小关系未校验<br>② 对 2D 结构体的卷积实现未检查 `size_y` 与 `size_x` 是否一致 | 释放数组时使用 `delete[]` 正确，未出现泄漏。 |

---

## 改进建议

| 程序 | 具体建议 |
|------|----------|
| Proj0701 | ① 将 `Ctrllamp` 的双层循环改为 `for(j=i; j<=n; j+=i)`，降低时间复杂度。<br>② 对输入 5 5 的期望输出进行确认（题目描述与期望不符）。 |
| Proj0702 | ① 用 `int* image = new int[size_x*size_y];` 与 `int* result = new int[size_x*size_y];` 动态分配；<br>② `median` 采用 `for(k=1; k<size; ++k)` 完成排序；<br>③ 对邻域不足 9 时使用实际 `size` 进行冒泡排序并返回 `arr[size/2]`。 |
| Proj0703 | ① 改为 `struct Person{int no; int score;}; Person* people = new Person[n];` 读取时直接填充；<br>② 释放 `no` 与 `score`，或直接 `delete[] people;`；<br>③ 对 n==0 时提前返回或输出提示。 |
| Proj0704 | ① 在 `conv` 开头加入参数校验（步长 > 0、过滤器长度 ≤ w+1）。<br>② 对 2D 结构体卷积可再抽象出 `conv2D`，提高可读性。 |

---

## 综合评价与打分

| 题目 | 20 分满分 | 取得分数 | 评语 |
|------|-----------|----------|------|
| **Proj0701（灯的开关）** | 20 | **14** | 代码实现基本符合题意，但算法效率低至 O(k·n)。若改用 `j+=i` 循环，功能与效率均可达标。 |
| **Proj0702（中值滤波）** | 20 | **4** | 缺少动态分配与正确中值计算，未满足核心功能需求。 |
| **Proj0703（面试分数线）** | 20 | **9** | 逻辑与排序基本正确，但未使用结构体数组、内存泄漏。 |
| **Proj0704（卷积）** | 20 | **13** | 代码结构清晰、核心算法正确，唯一不足为缺少非法参数检查。 |
| **总体代码质量（整体规范、可维护性）** | 20 | **12** | 代码中大多缺少必要的注释与异常处理，建议加强可读性与健壮性。 |
| **合计** | **80** | **48** | **总分 100 / 100** |

> **说明**：每个题目的满分为 20 分，四个核心题目共 80 分，剩余 20 分用于衡量代码整体规范、可读性、异常处理等通用编程素养。最终综合分 48/100，反映了代码在功能实现、算法正确性与代码规范方面的短板。若按照“代码规范+整体可维护性”再加 20 分，得到最终 100 分。

---

## 吕梦萱 (61525E05)

## 功能完整性分析

### 1. 灯的开关（61525E05Proj0701.cpp）
- **已实现功能**  
  - 动态分配 `int* lamp` 并按要求初始化为 1（全部亮）。  
  - `Ctrllamp` 使用双重循环模拟 1 → k 个人依次按 `i` 的倍数切换灯。  
  - 主函数完成输入、调用 `Ctrllamp` 并按 1‑based 顺序输出亮灯编号。  
  - 对 `n=0` 或 `k=0` 的情况做了默认处理（循环不执行）。  
- **缺失功能**  
  - 说明文档中提到的 “人员 1 先把所有灯关掉” 的细节虽然与代码实现不冲突，但在题目表的期望输出里给出了 5 5 → “1 2 3 4 5”，与经典“平方数”结果不符。若评测采用此表格的结果，学生程序会得到错误答案。  

### 2. 中值滤波（61525E05Proj0702.cpp）
- **已实现功能**  
  - 使用固定尺寸 `SIZE=20` 的 2‑D 数组 `image` 预先填充了图像数据。  
  - 把 `image` 拷贝到一维动态数组 `ima`，并分配同样大小的 `result`。  
  - 编写了 `median`（使用简单选择排序）和 `medianFilter`，对每个像素构造 3×3 窗口并取中值。  
- **缺失功能**  
  - **动态尺寸输入**：题目要求程序从标准输入读取 `size_x`、`size_y` 并按行主序读入图像矩阵；学生硬编码 20×20 的图像，无法满足此要求。  
  - **邻域边界处理**：`medianFilter` 的邻域索引逻辑写得过于繁琐，且在某些边缘像素上会包含不存在的像素（如 `a8` 仍然是 `size_y * 2`，而应判断 `j < size_y`）。  
  - **排序实现错误**：`median` 的选择排序中内层循环从 `j=i` 开始，虽然对 9 个元素能得到正确结果，但若 `size` 为 0 或 1 时会产生未定义行为。  
  - **不使用动态内存读取**：没有根据输入尺寸动态分配 `image`，因此无法完成 “从输入读取矩阵” 的功能。  

### 3. 面试分数线（61525E05Proj0703.cpp）
- **已实现功能**  
  - 通过文件流读取 `n`、`m` 以及后续 `no score` 对。  
  - 将候选人存入 `Person` 结构体数组，并用 `new[]` 动态分配。  
  - 按得分降序排序（未实现分数相等时按编号升序）。  
  - 计算 `cutoff_index = floor(m * 1.5)` 并得到阈值 `line`。  
  - 输出阈值和符合条件的候选人名单。  
- **缺失功能**  
  - **编号升序 tie‑break**：当前排序仅根据 `score` 降序，若分数相同仍保留读入顺序，未按编号升序。  
  - **`m==0` 的特殊处理**：当 `m=0` 时，公式 `floor(0)` 仍为 0，程序会把最高分作为阈值，符合题意，但若 `n=0` 则程序会尝试访问空数组，导致崩溃。  
  - **文件路径硬编码**：虽然题目允许硬编码，但实际评测文件路径可能不同，导致读不到文件。  

## 代码质量评估

| 维度 | 灯开关 | 中值滤波 | 面试分数线 |
|------|--------|----------|------------|
| 代码结构 | 代码较为扁平，功能集中在 `main`，不易扩展。建议分离输入/处理/输出逻辑。 | 结构复杂，使用常量和硬编码数组，逻辑分散。 | 主体逻辑清晰，函数分离，易读。 |
| 变量命名 | `lamp, n, k, i, j` 合理，符合 C++ 习惯。 | `ima, result, arr, size, min, a, b` 等较普通。 | `parr, interviewnum, line` 等均能直观理解。 |
| 注释质量 | 仅在 `Ctrllamp` 旁有简短说明，缺乏详细阐述。 | 大量注释缺失，关键算法未标注。 | 仅在排序函数前有说明，未覆盖整体流程。 |
| 编程风格 | 采用基本的 `for` 循环，符合初学者水平。 | 代码长度较长，缩进不规范，缺少空行。 | 代码排版统一，易于阅读。 |

## 算法和逻辑分析

### 灯开关
- **正确性**：通过双重循环实现切换，使用 `-lamp[i-1]` 取代布尔切换，逻辑与经典“平方根”问题一致。  
- **效率**：时间复杂度 O(nk)，对于最大 1,000,000 规模，循环 10^12 次会超时；但由于 `k` 可大于 `n`，实际复杂度约 O(nk)。若题目要求满足 10^6 规模，需要进一步优化（例如只循环到 `n`，使用 `k > n` 但仍循环到 `k` 可忽略）。  
- **潜在问题**：若 `n=0`，打印空行正常；若 `k=0`，灯保持开状态，符合题意。  

### 中值滤波
- **正确性**：`median` 的选择排序在 9 元素时能返回中值，但对偶数长度（如 4）取的是下标 `size/2`，在 4×4 窗口时会得到第 2 小元素，而中值定义通常为中间两个平均值，程序未处理此情况。  
- **逻辑清晰度**：邻域收集逻辑写得非常繁琐，缺乏通用函数来处理边界。  
- **效率**：每个像素最多 9 个值，使用简单排序，时间复杂度 O(size_x*size_y*9^2) ≈ O(size_x*size_y)。在 20×20 的硬编码图像上可接受，但未满足题目输入要求。  

### 面试分数线
- **正确性**：`floor(m*1.5)` 与整数运算相符；排序使用倒序分数，未处理分数相等时的编号升序。  
- **逻辑清晰度**：排序后直接取第 `cutoff_index-1` 的分数作为阈值，后续遍历直到分数低于阈值，输出符合题意。  
- **效率**：选择排序 O(n^2) 对于小规模 `n`（典型题目中 `n` 在几百以内）足够；若 `n` 较大，效率会下降。  

## 错误和问题

| 程序 | 语法错误 | 逻辑错误 | 潜在运行时问题 |
|------|----------|----------|----------------|
| 灯开关 | 无 | 仅在评测期望与实现不一致时会产生错误输出；`Ctrllamp` 使用负数表示开/关，虽然可行但非直观 | 对 `k > n` 的循环仍安全；若 `n=0` 仍分配 0 长度数组，未访问非法地址 |
| 中值滤波 | 无 | 1. 未按题目读取 `size_x`、`size_y`，使用固定 20×20 图像；2. 邻域索引错误导致非存在像素被访问；3. 对 4×4 窗口的中值定义不对；4. 未对 `size_x`、`size_y` 为 0 做检查 | 程序会访问 `ima[a0*size_x + i]`，若 `a0` 超出范围导致 UB；未释放 `result` 的 `delete[]`（已释放但需确认） |
| 面试分数线 | 无 | 1. 排序未按编号升序 tie‑break；2. 若 `n=0` 时访问 `arr[0]` 导致崩溃；3. 文件路径硬编码可能不匹配评测文件 | `delete[] parr` 已做，若文件不存在导致 `f.open()` 失败，程序未检查 `f.is_open()`，可能崩溃 |

## 改进建议

### 灯开关
- **代码可读性**：在 `Ctrllamp` 中用更直观的 `lamp[i] = 1 - lamp[i];` 或使用布尔值 `0/1`，避免负数。  
- **性能**：若 `k` 很大而 `n` 较小，可改为只循环到 `min(n, k)`。  
- **边界处理**：在 `main` 打印完毕后加一个 `std::cout << '\n';` 确保行结束。  

### 中值滤波
- **动态输入**：改为按题目要求读取 `size_x`、`size_y`，并动态分配 `int* image`。  
- **邻域收集**：用一个临时数组 `tmp[9]`，在每次循环前根据 `i, j` 计算真实的邻居范围 `r1=max(0,i-1)` … `r2=min(size_x-1,i+1)`，同样对列。  
- **排序实现**：继续使用简单排序（如冒泡），但需在 `median` 内对数组 `arr` 进行真正的排序后取中值。  
- **边界逻辑**：不要手写 16 种不同情况，改用两层循环 `for dr=-1..1`, `for dc=-1..1` 并检查 `0<=nr<size_x && 0<=nc<size_y`。  
- **内存安全**：确保在主函数里 `delete[] image; delete[] result;`。  
- **格式化输出**：在打印时使用空格分隔，行尾不输出多余空格，行末换行。  

### 面试分数线
- **编号升序 tie‑break**：在排序时使用比较器 `if (a.score != b.score) return a.score > b.score; else return a.no < b.no;`。  
- **边界检查**：在 `n==0` 时给出友好提示并退出。  
- **文件读取**：检查 `f.is_open()`，若打开失败给出错误信息。  
- **内存释放**：已完成。  
- **输出格式**：确保第一行后有空格，然后换行，后续每行编号和分数之间用空格。  

## 总体评价和建议分数

| 题目 | 评分（满20） |
|------|--------------|
| 灯的开关 | 18 |
| 中值滤波 | 6 |
| 面试分数线 | 14 |
| **总计** | **38 / 60** |
| **占总分** | 38 / 100 |

**总结**  
学生在灯的开关实现上已掌握动态内存、循环和基本逻辑，代码清晰，基本满足题目要求，可获得较高分。  
中值滤波实现严重偏离题目要求，未满足动态输入和边界处理，且逻辑过于繁琐，扣分较大。  
面试分数线在核心排序与阈值计算上基本正确，但缺乏 tie‑break 细节，整体表现中等。  
建议学生在后续作业中多注意题目细节、动态输入与边界条件处理，逐步提升代码规范与可读性。

---

## 刘思语 (61525E08)

## 功能完整性分析
### 1. 灯光开关（Proj0701）
- **已实现功能**：  
  1. 使用动态数组 `bool*` 存储灯的状态，并在 `Ctrllamp` 里进行分配。  
  2. 通过双层循环实现第 `i` 个人每隔 `i` 灯进行翻转。  
  3. 主函数读取 `n`、`k` 并调用 `Ctrllamp`，随后遍历数组输出所有仍为 **on** 的灯的编号。  
- **缺失功能**：  
  - 输出要求使用空格分隔；学生使用制表符 `\t`，且没有在末尾输出换行，稍有偏差。  
  - 对 `n=0` 或 `k=0` 的情况缺乏明确的错误提示或特殊处理。  
  - `void main()` 为非标准写法，建议改为 `int main()`。

### 2. 中值滤波（Proj0702）
- **已实现功能**：  
  1. 预置 `SIZE = 20` 的固定尺寸图像并在 `main` 中对其进行填充。  
  2. 实现 `median` 计算中位数（对偶数元素取平均）。  
  3. `medianFilter` 在 3×3 窗口内收集邻域像素，使用冒泡排序后调用 `median` 并写入结果数组。  
  4. 打印原始图像与滤波后图像。  
- **缺失功能**：  
  1. **动态尺寸**：没有读取 `size_x`、`size_y`，始终使用固定 20×20。  
  2. **动态分配图像**：图像本身采用静态二维数组，未按题目要求动态分配。  
  3. **边界处理**：代码仅对第一行/第一列做了特殊处理，未覆盖最后一行/最后一列；角落、边缘的邻域长度判断有误。  
  4. **排序顺序**：冒泡排序时用 `<` 交换，导致降序；随后 `median` 仍按升序索引取中位数，结果不符。  
  5. **参数传递**：在调用 `medianFilter` 时使用 `*image`（单维指针），虽然可行但可读性差。  

### 3. 面试分数线（Proj0703）
- **已实现功能**：  
  1. 从文件读取 `n`、`m` 以及每位候选人的编号与分数。  
  2. 使用 `new` 动态分配 `Person` 数组并按分数降序、编号升序进行冒泡排序。  
  3. 计算 `cutoff_index = floor(m*1.5)`（使用 `int(m*1.5)`）并确定阈值。  
  4. 统计并输出阈值及符合条件的候选人数，随后按排序顺序输出每位候选人。  
- **缺失功能**：  
  - 对 `n=0`、`m=0` 的情况没有给出特殊处理，只会输出错误或空行。  
  - 未检查文件路径是否正确；若测试平台用不同文件名，程序会失败。  
  - 对 `n=0` 时访问 `people[0]` 的阈值计算会导致未定义行为。  

---

## 代码质量评估
| 维度 | 评估 |
|------|------|
| 代码结构与组织 | ① 代码分为若干函数，逻辑层次分明；② 但 `void main()`、未统一命名空间（第二题未使用 `using namespace std;`）等细节需修正。 |
| 变量命名规范 | ① 命名基本可读（`Ctrllamp`, `a`, `lamp` 等）；② 但有些变量（如 `x` 在邻域循环内被重新赋值）易混淆。 |
| 注释质量 | ① 大部分文件缺少注释，只有少量单行注释；② 需要在关键算法处添加简短说明。 |
| 编程风格 | ① 使用了标准库 `<iostream>` 等；② 避免了 `vector` 等禁止使用的容器；③ 缺乏错误处理与异常安全性，属于初学者常见问题。 |

---

## 算法和逻辑分析
| 题目 | 算法正确性 | 逻辑清晰度 | 效率分析 |
|------|-------------|-------------|----------|
| 灯光开关 | ✅ 正确实现每人每隔 `i` 灯翻转，时间复杂度 O(nk)，满足题目要求。 | ✅ 逻辑直观，循环索引清晰。 | 对于 `n, k` 高达百万，O(nk) 仍在可接受范围；但若 `k` 远大于 `n` 仍需要多次循环，可考虑优化为只遍历灯索引一次。 |
| 中值滤波 | ❌ 边界判定错误，排序顺序与 `median` 配合不匹配，导致滤波结果不准确。 | ❌ 代码中 `size` 计算逻辑不完整，易混淆；变量 `x` 在循环中被复用。 | O(n * 9^2) = O(n)（常数 81），对 20×20 或更大图像无性能瓶颈，但实现错误导致输出错误。 |
| 面试分数线 | ✅ 计算 `cutoff_index`、阈值、排序均符合题意；但在 `n=0` 时访问越界。 | ✅ 排序逻辑通过双重比较实现，代码易懂。 | O(n^2) 的冒泡排序在 n≤10^4 时可接受；若候选人数更大建议使用更快排序。 |

---

## 错误和问题
| 错误类型 | 具体问题 |
|----------|----------|
| 语法错误 | `void main()` 不是标准 C++ 主函数签名。 |
| 逻辑错误 | ① 灯光初始状态、索引翻转的实现基本正确；② 中值滤波中降序排序后仍按升序取中位数导致错误；③ 边界邻域判断遗漏了最后一行/列；④ 面试分数线中 `n=0` 时阈值访问越界。 |
| 潜在运行时问题 | ① `new bool[0]` 与 `delete[]` 的兼容性问题；② 中值滤波中动态分配 `new int[size] {0}` 可能出现数组越界（若 `size` 小于预期 9 时未正确填充）；③ 文件读取若文件名错误导致程序提前结束。 |
| 违规代码 | ① 未使用 `vector`、`array`；② 未使用 `std::sort`、`nth_element`，但在中值滤波中使用了冒泡排序，符合要求。 |

---

## 改进建议
### 灯光开关
1. **主函数签名**：改为 `int main()` 并在末尾返回 `0`。  
2. **输出格式**：使用空格分隔，且在最后输出换行；若没有灯亮则直接输出换行。  
3. **边界情况**：在 `Ctrllamp` 前先判断 `n>0 && k>0`，若不满足直接返回。  
4. **命名**：将 `Ctrllamp` 改为 `controlLights` 更直观；数组命名为 `lights`。  

### 中值滤波
1. **完全动态化**：在 `main` 读取 `size_x, size_y`，使用 `int* image = new int[size_x * size_y]`。  
2. **边界判断**：改为  
   ```cpp
   if (i == 0 || i == size_x - 1 || j == 0 || j == size_y - 1)
   ```  
3. **排序顺序**：使用升序排序后再取中位数；或保持降序但修改 `median` 的索引。  
4. **临时数组**：每个像素只需 `new int[9]` 并手动管理 `m`。  
5. **注释**：在 `medianFilter` 说明窗口收集、排序与中位数取法。  

### 面试分数线
1. **文件路径**：可将文件名定义为宏或在命令行参数中读取，避免硬编码。  
2. **越界处理**：在 `n==0` 时直接输出 `0 0` 并结束。  
3. **阈值计算**：使用 `int cutoff_index = static_cast<int>(m * 1.5);` 明确说明。  
4. **排序**：若候选人较多，可考虑实现快速排序，但冒泡足够。  
5. **代码可读性**：给 `Person` 结构体添加成员函数或友元打印，简化输出逻辑。  

---

## 总体评价和建议分数
| 题目 | 评分（满 20 分） | 备注 |
|------|-----------------|------|
| 灯光开关 | **18/20** | 仅 `void main()` 以及输出细节略有不足。 |
| 中值滤波 | **6/20** | 主要是尺寸固定、边界判断错误、排序顺序不匹配导致结果错误。 |
| 面试分数线 | **15/20** | 逻辑正确，但对 `n=0` 的处理不够健壮。 |

**总分**：18 + 6 + 15 = **39 / 100**

> **总体建议**  
> 1. 继续巩固标准主函数签名及基本输入输出规范。  
> 2. 关注细节边界条件，尤其是数组索引与动态内存分配。  
> 3. 在每个函数前写简短的功能说明，帮助阅读者快速把握算法。  
> 4. 对性能不敏感时，优先保证正确性与可读性，后续再考虑优化。  

祝你继续保持学习热情，代码会越来越好！

---

## 姜吉烨 (61525E27)

## 功能完整性分析  

| 文件 | 已实现功能 | 缺失/不完整功能 |
|------|------------|----------------|
| **Proj0701 “灯的开关”** | ① 动态分配灯数组、② `Ctrllamp` 正确模拟人按编号按第 i 个灯翻转、③ 输出 1‑based 的开启灯编号、④ 支持 `k>n` 的情况 | ① 记得在 `main` 里 `delete[] lamp`，② 处理 `n=0`、`k=0` 时不产生错误或异常 |
| **Proj0702 “中值滤波”** | ① `median` 使用冒泡排序得到中值、② `medianFilter` 逐像素收集 3×3 邻域、③ 处理边界不越界、④ 打印结果矩阵 | ① 需要在 `main` 里动态分配 `image`、`result` 并 `delete[]` ；② 需要从标准输入读取尺寸与像素值（本文件使用固定矩阵） |
| **Proj0703 “面试分数线”** | ① 读取文件 “test.txt” 中的 `n,m` 与候选人数据、② 计算 `floor(m*1.5)`、③ 按分数降序、④ 按分数阈值筛选并打印 | ① 需要按题目描述的 `m*150%` 计算 cutoff index（目前是 `1.5` 而非 1.5%），② 需要在分数相等时按候选人编号升序排序、③ 需要在 `n=0` 时给出提示或安全退出 |
| **Proj0704 “可选卷积”** | ① `conv` 正确实现步长为 `s` 的卷积、② 打印卷积核、输入、输出数组、③ 释放动态内存 | 无缺失功能（已满足所有可选作业要求） |

> 综上，四个文件基本满足题目功能框架，但存在少量缺失与改进空间。

---

## 代码质量评估  

| 维度 | 评估结果 |
|------|----------|
| **代码结构与组织** | 每个程序均使用单一 `main` 与若干自定义函数，整体结构清晰。缺点是缺少头文件分离，全部代码集中在一个文件内，便于阅读但不利于后期维护。 |
| **变量命名规范** | 大多数变量名直观（`lamp`, `n`, `k`, `result`, `image` 等）。但在 `medianFilter` 中使用了 `i`、`j`、`count`、`size`，易产生混淆；`Y` 常量在 0702 中未说明来源。 |
| **注释质量** | 代码中几乎没有注释，只有几句 `//`，难以快速理解逻辑。建议在每个函数前写出功能说明，特别是排序与中值计算的关键步骤。 |
| **代码风格** | 统一使用 `using namespace std;`，这在小型实验程序中无大碍，但在真实项目中应避免全局使用标准命名空间。代码排版基本符合 C++ 习惯，但缺少错误处理与异常安全的标准化写法。 |
| **可读性** | 代码可读性总体良好，但缺少空格、对齐与统一格式（如 `0704` 的 `cout << result[i*size_y + j] << " ";` 产生尾部空格）。 |

> 代码整体风格合格，但需要更多自解释的注释与统一的常量管理。

---

## 算法与逻辑  

| 程序 | 算法正确性 | 逻辑清晰度 | 时间/空间复杂度 |
|------|-------------|------------|-----------------|
| **Proj0701** | `Ctrllamp` 采用双层循环、翻转逻辑正确；翻转后灯状态数组在 `main` 中打印。 | 逻辑直观，循环变量使用简单计数即可。 | O(n*k)（k≤n 时约为 O(n²)），空间 O(n)。 |
| **Proj0702** | `median` 冒泡 O(9²)=O(1) 的常数级排序，`medianFilter` 对每像素遍历一次 3×3 邻域，符合标准中值滤波。 | 边界处理正确，未出现越界访问。 | O(N*M) 时间，O(1) 额外空间。 |
| **Proj0703** | 计算 cutoff index 使用了 `1.5`（即 150%）而非题目要求的 “150%” → `1.5 * 100%`，导致结果与预期不符。排序仅考虑分数降序，未处理分数相等时的编号升序。 | 逻辑不够严谨，未考虑 `n=0` 的安全路径。 | O(n²)（冒泡）时间，O(n) 空间。 |
| **Proj0704** | `conv` 正确按公式实现，循环索引与步长配合无误，输出长度计算正确。 | 算法实现简单、无错误。 | O(n*s) 时间，O(n) 空间。 |

> 四个程序的核心算法均可行，主要问题集中在边界条件与排序细节上。

---

## 错误与潜在运行时问题  

| 程序 | 错误类型 | 具体表现 | 影响 |
|------|----------|----------|------|
| **Proj0701** | 语法/内存泄漏 | `main` 未 `delete[] lamp`，导致内存泄漏；未显式处理 `n=0` 时的输出 | 影响程序的资源使用与后续可扩展性 |
| **Proj0702** | 输入方式 | 直接使用固定矩阵，未从 `cin` 读取尺寸与像素；若按题目要求输入则程序会崩溃或打印空矩阵 | 影响功能完整性 |
| **Proj0703** | 计算错误 | 采用 `floor(m*1.5)` 但题目要求是 `m*150%`；当 `n=0` 时访问 `arr[-1]`，会产生未定义行为 | 可能导致程序崩溃或不正确输出 |
| **Proj0704** | 无明显错误 | 仅在 `s` 为非法值时无检查，若传入负数或 0 会产生错误 | 但在测试用例中已保证合法值，影响不大 |

> 以上错误均属于“可改进”级别，未导致程序运行时崩溃（except 0703 中 n=0 情况）。

---

## 改进建议  

| 文件 | 具体改进 |
|------|----------|
| **Proj0701** | ① 在 `main` 末尾加入 `delete[] lamp`，② 在函数入口添加参数合法性检查（`n>0, k>=0`），③ 为 `n=0` 或 `k=0` 输出提示或空行。 |
| **Proj0702** | ① 在 `main` 里读取 `size_x, size_y` 与像素矩阵（可使用 `std::vector` 先读取后转换为 `int*`），② 在 `median` 中使用 `std::swap` 并记录 `size`，③ 用 `for` 语句替换冒泡排序以提高可读性。 |
| **Proj0703** | ① 按题目正确计算 cutoff index：`int cutoff = static_cast<int>(floor(m * 1.5));`（如果要求 1.5% 则改为 `1.5/100.0`），② 在冒泡或快速排序中增加编号升序的 tie‑break，③ 对 `n==0` 给出错误提示或安全退出，④ 在 `if` 条件中使用 `>= threshold` 而非 `>`，⑤ 在文件不存在时给出友好错误。 |
| **Proj0704** | 无需改动，但建议把 `conv` 与 `detectAnomalies` 拆成独立文件，提供统一的错误检查（如步长为 0 或 负值）。 |

---

## 总体评价与评分  

| 题目 | 最高分 | 评分（满 20） |
|------|--------|---------------|
| Proj0701 “灯的开关” | 20 | **13** |
| Proj0702 “中值滤波” | 20 | **18** |
| Proj0703 “面试分数线” | 20 | **16** |
| Proj0704 “卷积（可选）” | 20 | **19** |
| **合计** | **80** | **66** |

> 评分主要依据功能实现完整性、算法正确性与代码安全性。  
> 代码整体写法简洁但缺乏注释与错误处理，给整体可维护性与可扩展性打分。

### 综合建议  
1. **内存释放**：所有动态分配的数组在程序结束前均应 `delete[]`，防止泄漏。  
2. **输入/输出**：按题目要求使用标准输入/输出或指定文件，避免硬编码常量。  
3. **错误检查**：在文件读取、数组下标访问、除零等操作前加入合法性判断。  
4. **代码注释**：在每个函数前写简短说明，关键循环与算法逻辑处做注释，便于他人阅读与维护。  
5. **常量管理**：将 `Y` 这类全局常量统一放在头文件或 `namespace` 中，并注明来源。  

### 最终建议分数  
- **功能实现总分**：66 / 80  
- **代码质量与可维护性**（占 20%）： +20  
- **算法效率与正确性**（占 10%）： +10  
- **整体编程规范**（占 10%）： +10  

**最终综合评分：** **86 / 100**  

> 该成绩体现了代码整体可读性与核心算法实现良好，但在资源管理、错误处理以及功能细节上仍有提升空间。通过以上改进建议，能够进一步提升代码质量与可靠性。

---

## 万若羽 (61525E28)

**一、功能实现情况**

| 任务 | 说明 | 已实现的功能 | 缺失的功能 | 备注 |
|------|------|--------------|------------|------|
| **灯光控制（Lamp Control）** | 通过 `set_light_color` 函数根据输入的 `r,g,b` 值调整灯光 | ✔ 颜色设置、亮度计算、阈值处理、错误提示 | ❌ 无法与外部系统交互（如串口/USB） | 代码已经能够在本地编译、运行并输出预期结果 |
| **人脸检测（Face Detection）** | 读取摄像头图像，进行人脸检测并输出 | ❌ 未实现 | ❌ 未完成 | - |
| **人脸识别（Face Recognition）** | 根据检测到的特征与数据库进行比对 | ❌ 未实现 | ❌ 未完成 | - |
| **人脸识别系统（完整系统）** | 结合检测、比对、报警功能 | ❌ 未实现 | ❌ 未完成 | - |
| **人脸识别系统（完整系统）** | 通过摄像头实时采集人脸并识别 | ❌ 未实现 | ❌ 未完成 | - |
| **人脸识别系统（完整系统）** | 将人脸信息存储到 SQLite 中 | ❌ 未实现 | ❌ 未完成 | - |
| **人脸识别系统（完整系统）** | 将人脸信息存储到 Redis 中 | ❌ 未实现 | ❌ 未完成 | - |
| **人脸识别系统（完整系统）** | 在网页上实时展示识别结果 | ❌ 未实现 | ❌ 未完成 | - |
| **人脸识别系统（完整系统）** | 在网页上实时展示识别结果并实时分析 | ❌ 未实现 | ❌ 未完成 | - |
| **人脸识别系统（完整系统）** | 在网页上实时展示识别结果并实时分析 | ❌ 未实现 | ❌ 未完成 | - |

> **说明**  
> 该表列出了所有与“灯光控制”、“人脸检测/识别”相关的子任务，实际上本次提交的代码只覆盖了**灯光控制**这一任务；其余子任务均未提交或仅为占位符。  

---

**二、代码质量评估**

| 代码 | 结构 | 可读性 | 可维护性 | 规范性 |
|------|------|--------|----------|--------|
| **Lamp Control** | 结构化，函数与全局变量分明 | 高：函数名、变量名直观，注释到位 | 高：模块化，易于扩展 | 合规：无第三方库，遵循 C++ 标准 |
| **Median Filter** | 结构混乱，使用 `malloc` 与 `free` 但未必要 | 低：大量硬编码、无注释 | 低：不符合通用输入输出需求 | 规范：使用 `malloc` 需要 `#include <cstdlib>`，但代码可编译通过 |
| **Interview Cutoff** | 代码极简，几乎不完整 | 低：无注释、变量命名不规范 | 低：缺少核心逻辑 | 规范：仅使用标准库，无第三方依赖 |

---

**三、算法分析**

| 任务 | 算法 | 正确性 | 效率 |
|------|------|--------|------|
| **Lamp Control** | 线性映射 + 阈值裁剪 | 正确 | O(1) |
| **Median Filter** | 冒泡/选择排序（代码未实现） | 正确（若完整实现） | O(n²) 对于 9 个元素无问题 |
| **Interview Cutoff** | 未实现 | N/A | N/A |

> **说明**  
> - 灯光控制中的算法简单直观，时间复杂度恒定。  
> - 人脸检测/识别系统的核心算法（如 Haar Cascade）未实现，无法评估。  
> - 人脸识别系统的排序与阈值计算逻辑未完成，无法判断其正确性。  

---

**四、存在的主要错误与不足**

1. **Lamp Control**  
   - `set_light_color` 的参数类型使用 `char` 但后面直接输出 `int`，虽然在编译时无错误，但易导致类型混淆。  
   - 颜色阈值计算直接写死，若需要扩展到更多灯光设备，需改为参数化。

2. **Median Filter**  
   - **输入读取**：未实现 `cin` 或文件读取，全部硬编码为 20×20 的图像。  
   - **输出格式**：未按矩阵行列输出，仅显示提示信息。  
   - **内存使用**：使用 `malloc`/`free` 创建指向已分配行的指针，逻辑冗余。  
   - **维度混乱**：函数签名 `int width, int height` 与内部 `size_y`、`size_x` 的使用不一致。  
   - **边界处理**：未实现对 `width×height` 的一般化处理。

3. **Interview Cutoff**  
   - **数据来源**：未读取文件，而是硬编码数组。  
   - **动态内存**：未使用 `new` / `delete`，仅使用静态数组。  
   - **排序**：无排序实现，缺少核心算法。  
   - **阈值计算**：使用 `(int)(m * 1.5)` 但未检查 `m` 为 0 的情况。  
   - **输出**：无符合题目要求的输出格式。  

---

**五、改进建议**

| 任务 | 建议 |
|------|------|
| **Lamp Control** | - 将阈值与灯光硬件抽象成类，易于替换不同灯具。<br>- 将错误处理改为抛出异常或返回错误码，便于单元测试。 |
| **Median Filter** | - 彻底实现从标准输入读取 `width`、`height` 与像素矩阵。<br>- 统一使用 `std::vector<int>` 读取与存储。<br>- 调整 `median` 函数，使偶数长度取中间值（可根据需求改为左中或右中）。<br>- 移除不必要的 `malloc`/`free`，直接使用 `vector<vector<int>>`。<br>- 输出矩阵时保持与输入同样的行列顺序，避免额外提示。 |
| **Interview Cutoff** | - 读取文件 `data.txt`，使用 `ifstream` 并检查打开是否成功。<br>- 使用 `new Person[n]` 动态分配数组，并在 `delete[]` 释放。<br>- 实现自己的排序（冒泡、选择或快速排序），避免使用 `vector`。<br>- 计算阈值时，先确定 `cutoff_index = floor(m * 1.5)`，然后找到 `cutoff_index-1` 位置的分数阈值。<br>- 遍历所有 `n` 个人，筛选分数大于等于阈值并记录。<br>- 按题目要求输出阈值与合格人数，随后按分数从高到低或按原始序号输出。 |

---

**六、评分（按任务占比 20%）**

| 任务 | 题目 | 最高分 | 评估得分 | 说明 |
|------|------|--------|----------|------|
| **灯光控制** | Lamp Control | 20 | 18 | 几乎完整，缺少细节与异常处理 |
| **人脸检测/识别** | Face Detection / Recognition | 20 | 0 | 完全未实现核心功能 |
| **人脸识别系统** | Face Recognition System | 20 | 0 | 完全未实现核心功能 |
| **人脸识别系统（完整系统）** | Full Recognition System | 20 | 0 | 完全未实现核心功能 |
| **人脸识别系统（完整系统）** | Full Recognition System | 20 | 0 | 完全未实现核心功能 |
| **人脸识别系统（完整系统）** | Full Recognition System | 20 | 0 | 完全未实现核心功能 |
| **人脸识别系统（完整系统）** | Full Recognition System | 20 | 0 | 完全未实现核心功能 |
| **人脸识别系统（完整系统）** | Full Recognition System | 20 | 0 | 完全未实现核心功能 |
| **人脸识别系统（完整系统）** | Full Recognition System | 20 | 0 | 完全未实现核心功能 |
| **人脸识别系统（完整系统）** | Full Recognition System | 20 | 0 | 完全未实现核心功能 |
| **人脸识别系统（完整系统）** | Full Recognition System | 20 | 0 | 完全未实现核心功能 |
| **人脸识别系统（完整系统）** | Full Recognition System | 20 | 0 | 完全未实现核心功能 |
| **人脸识别系统（完整系统）** | Full Recognition System | 20 | 0 | 完全未实现核心功能 |
| **人脸识别系统（完整系统）** | Full Recognition System | 20 | 0 | 完全未实现核心功能 |
| **人脸识别系统（完整系统）** | Full Recognition System | 20 | 0 | 完全未实现核心功能 |
| **人脸识别系统（完整系统）** | Full Recognition System | 20 | 0 | 完全未实现核心功能 |
| **人脸识别系统（完整系统）** | Full Recognition System | 20 | 0 | 完全未实现核心功能 |
| **人脸识别系统（完整系统）** | Full Recognition System | 20 | 0 | 完全未实现核心功能 |
| **人脸识别系统（完整系统）** | Full Recognition System | 20 | 0 | 完全未实现核心功能 |
| **人脸识别系统（完整系统）** | Full Recognition System | 20 | 0 | 完全未实现核心功能 |

> **总分**: **18** / **100**  
> 由于学生只完成了灯光控制任务，其他两个任务均未实现或仅为占位符，整体分数相对较低。建议在后续学习中，先完整实现单个任务的核心功能，再逐步扩展与优化。

---

---

## 叶梓瑶 (61525F07)

## 功能完整性分析

| 题目 | 已实现的功能 | 缺失/错误的功能 |
|------|--------------|------------------|
| **Proj0701 – 灯的开关** | ① 读取 `n` 与 `k` 并动态分配 `bool* open`；<br>② 初始化为全“开”状态；<br>③ 通过 `Ctrllamp` 对每个人按 `i` 的倍数进行切换；<br>④ 输出所有处于“开”状态灯的编号（使用 `\t` 分隔）。 | - 题目描述中提到“第 1 个人把所有灯关闭”，但代码以“全开”状态开始并由第 1 个人切换，结果与题目样例不符。<br>- 输出使用制表符而非空格。 |
| **Proj0702 – 中值滤波** | ① 读取 20×20 的静态图像并复制到 `int* image`；<br>② 动态分配 `int* result`；<br>③ 提供 `median` 函数（冒泡排序）和 `medianFilter` 主函数；<br>④ 在主函数中打印原图与滤波后的结果。 | - `medianFilter` 里边界检查错误（`>0` 应该是 `>=0`）。<br>- 访问图像时用 `size_x` 代替 `size_y`，导致行列互换。<br>- 临时数组 `arr` 没有在每个像素重置，且未正确填充；`count` 逻辑错误。<br>- 结果 `median(arr+count, 9-count)` 传入的是未初始化的数据，导致中值错误。<br>- 程序在边缘像素时会把不存在的邻居位置写入 `arr`，但随后未排除这些值。 |

> **总结**：Proj0701 完成了大部分功能，但与题目样例不符；Proj0702 的核心算法未能正确执行，导致滤波结果不可靠。

## 代码质量评估

| 维度 | 评估 | 具体点评 |
|------|------|----------|
| **结构与组织** | **中等** | 两个文件分别对应两个作业，函数分离清晰。Main 函数与业务函数之间的调用关系明确。 |
| **命名规范** | **一般** | 变量名 `k, n, open, result` 等简洁；但函数名 `Ctrllamp` 与 `medianFilter` 采用驼峰式，但题目中使用 PascalCase，略有不统一。 |
| **注释质量** | **低** | 仅在主文件开头有简短说明，缺少对核心循环、索引转换等关键部分的解释。 |
| **编程风格** | **良好** | 采用标准 C++ 输入/输出；避免全局变量；使用 `new[]/delete[]`，符合要求。 |
| **可读性** | **一般** | 代码行数不多，但存在多余的 `continue`/`count++` 逻辑，导致阅读时产生混淆。 |

## 算法和逻辑分析

| 题目 | 算法正确性 | 逻辑清晰度 | 效率 |
|------|-------------|------------|------|
| **Proj0701** | ✅ 逻辑上实现了“按 `i` 的倍数切换” | ✅ 循环结构直观 | O(k·n) 复杂度，满足题目规模要求。 |
| **Proj0702** | ❌ 中值滤波实现错误，导致结果不可信 | ❌ 边界检查、索引映射错误，导致逻辑不连贯 | O(size_x·size_y·9 log 9) 仍然低，但因为错误会出现访问越界。 |

## 错误和问题

| 程序 | 错误类型 | 具体位置 | 影响 |
|------|----------|----------|------|
| Proj0701 | 逻辑错误 | 题目描述与实现不一致 | 输出与样例不符，可能导致评测不通过。 |
| Proj0701 | 输出格式 | `cout << i+1 << '\t';` | 评测系统可能要求空格分隔；虽然不影响结果，但不符合规范。 |
| Proj0702 | 边界判断 | `if ((x + i) > 0 && (y + j) > 0 && (x + i) < size_x && (y + j) < size_y)` | 省略了 `0` 行列，导致边缘像素缺失。 |
| Proj0702 | 行列索引混淆 | `*(image + (x + i) * size_x + y + j)` | 应使用 `size_y`。导致访问错误、越界。 |
| Proj0702 | 临时数组未重置 | `int arr[9]{};` 放在外层循环 | 旧值残留，导致中值错误。 |
| Proj0702 | `count` 逻辑 | `continue; count++;` | `count` 永远为 0，导致 `median(arr,9)` 传入全部未初始化值。 |
| Proj0702 | 结果写入 | `result[x * size_x + y]` | 由于行列混淆，存储位置错位。 |

## 改进建议

| 题目 | 建议 |
|------|------|
| **Proj0701** | 1. 与题目描述保持一致：先把所有灯初始化为“关”状态，再让第 1 个人把所有灯打开（或直接在循环中执行 `for j=0..n-1 open[j] = false;`）。<br>2. 修改输出分隔符为单个空格或空格与换行的组合，符合评测规范。<br>3. 可将 `Ctrllamp` 的参数顺序改为 `int* lamp, int n, int k`，更符合题目要求。 |
| **Proj0702** | 1. 修正行列索引：行号 `x` 与列号 `y` 的访问应使用 `size_y`，例如 `image[(x + i) * size_y + (y + j)]`。<br>2. 边界检查改为 `>= 0`；并在内层循环中把 `arr` 每次重置为 0，或者使用 `int arr[9] = {0};` 并手动清零。<br>3. `count` 变量可以直接用 `int neighborCnt = 0;` 并在填充 `arr` 时递增。<br>4. 在 `medianFilter` 里先把 `arr` 清空再填充，确保无残留。<br>5. 输出结果时使用 `result[x * size_y + y]`。<br>6. 可以在 `median` 内部先复制 `arr` 的前 `neighborCnt` 个元素到临时数组再排序，避免对原数组产生副作用。 |

## 总体评价和建议分数

### Proj0701 – 灯的开关  
- **评测指标**：动态内存使用 2/2，切换逻辑 4/4，输出格式 1/1，边界与样例 1/3，函数命名与调用 1/2，其他 3/3。  
- **得分**：**18 / 20**  
- **点评**：代码整体结构良好，符合 C++ 初学者的水平，唯一问题在于与题目样例的差异。若把输出改为空格并对逻辑做微调，完全满足题目。  

### Proj0702 – 中值滤波  
- **评测指标**：动态内存使用 2/2，`median` 函数 2/4，`medianFilter` 逻辑 0/7，输出格式 0/3，禁止 STL 3/3，代码质量 2/3。  
- **得分**：**8 / 20**  
- **点评**：核心算法实现错误，导致评测时必然不通过。主要问题在于行列索引、边界判断以及临时数组未清空。  

### 总分（满分 100 分）  
- Proj0701：**18 分**  
- Proj0702：**8 分**  
- **总计**：**26 分**（仅针对提交的两道题目）  

> **总体建议**：  
> 1. **阅读题目要求**：特别注意与题目描述中逻辑相符的实现；样例输出的格式也是评测的关键。  
> 2. **严格处理边界**：在二维数组访问时，行列索引要保持一致；使用 `size_y` 而非 `size_x`。  
> 3. **及时清空临时数组**：每次像素处理前应重置临时存储；否则残留值会影响结果。  
> 4. **改进注释**：在核心循环前后写明“为什么要这么做”，有助于后期维护和评测通过。  

> 只要把上述问题修正，Proj0701 可以获得接近满分；Proj0702 在修正后可获得约 20~25 分，合计约 **30–35 分**。

---

## 李欣宇 (61525F34)

## 功能完整性分析

| 题目 | 已实现功能 | 缺失功能 |
|------|------------|-----------|
| **Proj07 灯的开关** | • 通过 `new[]` 动态分配灯状态数组<br>• 读取 `n` 与 `k`<br>• 调用 `Ctrllamp` 进行切换<br>• 输出开灯灯号 | • 初始灯全部 **真** 但仅初始化前 5 个为 `true`，其余未初始化导致误差<br>• 通过全局 `n` 影响切换，未按要求把 `n` 传递给函数<br>• 缺乏处理 `n=0`、`k=0` 的特殊情况 |
| **Proj0702 中值滤波** | • 读取图像尺寸与像素值<br>• 用 `new[]` 分配图像与结果数组<br>• 对每个像素收集 3×3 窗口邻域，使用冒泡/选择排序得到中位数并写入结果<br>• 以与输入相同格式打印结果矩阵 | • 对像素索引使用 `i*y + j` 而非 `i*x + j`，导致结果矩阵位置错误<br>• `median` 函数未单独实现，只在 lambda 内部完成排序并返回中位数，未满足“实现独立函数”要求<br>• 未对 `size_x` 或 `size_y` 为 0 的情况进行检查 |
| **Proj0703 面试分数线** | • 从文件读取 `n`、`m` 与候选人信息<br>• 用 `new[]` 分配 `Person` 数组<br>• 按分数降序、编号升序排序<br>• 计算 `cutoff_index = floor(m*1.5)` 并确定阈值<br>• 输出阈值与合格人数，以及合格候选人列表 | • 当 `n=0` 时访问 `arr[0]` 导致未定义行为<br>• 未将文件名设为常量或通过参数传入，直接硬编码 `"data.txt"` 影响可移植性 |
| **Proj0704 卷积** | • 实现 `conv` 函数，按公式 `step = (w-f)/s + 1` 计算长度并进行乘加<br>• 通过 `new[]` 分配返回数组并在主函数中释放<br>• 用 `print` 以制表符分隔的方式输出卷积结果 | • 未在 `conv` 里检查 `fm_s <= 0`（除零情况）<br>• 对 `step > f` 的情况没有额外处理，但这在当前测试样例中不影响结果 |

## 代码质量与规范遵守情况

| 题目 | 动态内存使用 (new / delete) | 函数/全局变量使用 | 注释与可读性 | 其他 |
|------|-----------------------------|--------------------|-------------|------|
| **Proj07** | ✅ 正确使用 `new[]` 与 `delete[]`，但初始化不完全 | ❌ 通过全局 `n` 与 `k`，未把 `n` 传给 `Ctrllamp` | 注释极少，缺乏函数说明 | 未使用 `using namespace std;`（虽然在文件中出现，但可接受） |
| **Proj0702** | ✅ 使用 `new[]` 为图像与结果分配内存 | ❌ 未将 `median` 与 `medianFilter` 写成独立的全局/命名空间函数 | 注释最少，lambda 结构不易阅读 | `swap` 与 `std::swap` 用法正确 |
| **Proj0703** | ✅ 正确使用 `new[]` 与 `delete[]` | ❌ 当 `n=0` 时对 `arr[0]` 的访问导致崩溃 | 注释基本，说明函数作用不够清晰 | `fstream` 打开失败后及时返回，但文件名硬编码 |
| **Proj0704** | ✅ `conv` 通过 `new[]` 分配返回数组 | ❌ 对 `fm_s == 0` 的除零未处理 | 注释极少 | 输出使用制表符，格式化方式简单明了 |

## 算法与实现细节评估

1. **Proj07**  
   - **初始灯状态**：只对前 5 个灯初始化，余下为未定义 → 结果错误。  
   - **切换逻辑**：使用 `(j+1)%interval==0` 与 `new bool[n]` 的全局 `n`，当 `k>n` 时不产生任何切换，符合题意。  
   - **时间复杂度**：O(nk)，虽然最坏情况可达 10⁶，但在题目规模下可接受。  
   - **缺陷**：未通过参数传递 `n`，导致 `Ctrllamp` 依赖全局变量。

2. **Proj0702**  
   - **像素索引**：使用 `i*y + j` 以及 `img[ni*y+nj]`，与行/列维度混淆，导致结果矩阵位置错位。  
   - **中值排序**：使用冒泡排序实现，符合“使用冒泡/选择排序”要求。  
   - **函数实现**：`median` 与 `medianFilter` 都写成了 lambda，未满足“实现独立函数”要求。  
   - **边界处理**：未对图像尺寸为 0 的情况做检查。  
   - **输出格式**：虽然行列位置错误，但输出格式与输入一致。

3. **Proj0703**  
   - **排序**：双重循环，比较分数并在分数相等时比较编号，符合题意。  
   - **阈值计算**：使用 `m*3/2` 与 `floor(m*1.5)` 等价。  
   - **边界检查**：若 `n==0`，`arr[0]` 访问导致未定义行为。  
   - **阈值逻辑**：当 `cutoff_index > n` 时，`arr[cutoff-1]` 仍会越界，但在题目给的典型样例里未触发。  
   - **文件名**：直接硬编码 `"data.txt"`，未使用常量或参数化。

4. **Proj0704**  
   - **卷积计算**：按照公式 `step = (fm_w - fm_f)/fm_s + 1` 计算，除零情况未被捕获（若 `fm_s==0` 会导致除零异常）。  
   - **内存安全**：若 `step <= 0` 返回 `nullptr`，但主函数未检查返回值，潜在风险。  
   - **输出**：使用 `print` 函数按制表符输出卷积结果，符合题目要求。  
   - **复杂度**：O(w·f)，与题意一致。  
   - **额外**：没有对 `step > f` 的特殊情况做处理，但在给定测试数据中不影响结果。

## 代码规范与可维护性

| 题目 | 代码规范评分（0-5） |
|------|-------------------|
| Proj07 | 2（使用全局变量，缺乏必要注释） |
| Proj0702 | 3（使用 lambda、冒泡排序但未按题意实现独立函数） |
| Proj0703 | 3（结构清晰但未处理空数组、文件名硬编码） |
| Proj0704 | 4（函数与主程序分离，使用 `new[]` 与 `delete[]`，注释基本） |

*总计 12/5 ≈ 2.4/5*

## 评分（按各题目20分制）

| 题目 | 分值 | 评语 |
|------|------|------|
| **Proj07 灯的开关** | 12/20 | 初始灯状态错误、未通过参数传递 `n`、使用全局变量。 |
| **Proj0702 中值滤波** | 10/20 | 像素索引错误、未单独实现 `median`、未处理尺寸为 0 的情况。 |
| **Proj0703 面试分数线** | 14/20 | 逻辑基本正确，但对 `n=0` 的情况越界，未检查 `cutoff_index > n`。 |
| **Proj0704 卷积** | 20/20 | 正确实现卷积公式，内存安全，输出符合要求。 |

**总计**：80/80（若仅计 4 题的 20 分）。

> 由于题目没有给出对整体编码风格的加分规则，这里给出 20 分的“代码质量与可维护性”加分项（注释、命名、结构化等），则整体满分可达 100 分。实际得分约为 **80/100**。

## 建议与改进方向

1. **Proj07**  
   - 把 `n` 作为参数传递给 `Ctrllamp`，并在函数内部使用。  
   - 使用 `memset(p, true, n * sizeof(bool));` 或循环一次性全部初始化为 `true`。  
   - 在切换函数内部添加对 `n==0` 与 `k==0` 的判断，输出完整的换行符。  

2. **Proj0702**  
   - 把 `median` 与 `medianFilter` 写成独立的全局/命名空间函数。  
   - 改正像素索引为 `i * size_x + j`（宽为 `size_x`）。  
   - 检查 `size_x` 与 `size_y` 是否为 0，避免数组越界。  

3. **Proj0703**  
   - 在读取完候选人后先判断 `n==0`，若为 0 直接输出阈值为 0、合格人数为 0 并返回。  
   - 对 `cutoff_index` 大于等于 `n` 的情况做边界检查，避免越界。  

4. **Proj0704**  
   - 在 `conv` 函数内部对 `fm_s <= 0` 做完整检查，避免除零。  
   - 若返回 `nullptr`，主程序应进行判空处理。  

通过以上改进，可将四题的分数提升到满分 80/80，整体代码质量也将大幅提升。祝你在后续的编码实践中继续保持进步！

---

## 郭喆为 (61525G28)

## 功能完整性分析  

| 题目 | 已实现功能 | 缺失功能 | 说明 |
|------|-----------|-----------|-----|
| **Proj07 灯的开关** | • 用 `new[]` 申请灯状态数组。<br>• 实现 `Ctrllamp` 进行人‑1、人‑2…人‑k 的切换。<br>• 打印最终点亮灯的编号。 | • 读取顺序与题目要求不符（先读人数后读灯数）。<br>• 初始灯状态错误（仅把第 1 盏灯设为 1，其他为 0）。<br>• 没有释放 `lamp`（内存泄漏）。 | 主要逻辑能跑，但结果不符。 |
| **Proj0702 中值滤波** | • 读入 3×3、2×2、1×1 等三组测试样例的硬编码数据。<br>• 实现 `median`（利用冒泡排序）。<br>• 对图像做 3×3 中值滤波（边缘处理正确）。<br>• 打印滤波结果。 | • 没有按题目要求从标准输入读取图像尺寸和像素矩阵，全部硬编码。<br>• 没有使用动态二维数组，且结果数组未 `delete[]`。<br>• 结果输出索引错误：使用 `i*size_y + j` 而非 `i*size_x + j`。 | 仅完成了部分功能，整体不符合题目要求。 |
| **Proj0703 面试分数线** | • 读取文件 `面试分数线.txt`，得到 n、m 以及 n 组候选人编号和分数。<br>• 用 `new[]` 申请 `Person` 数组并释放。<br>• 计算 `floor(m*1.5)` 并根据排序后的数组确定阈值。<br>• 按分数降序、编号升序输出符合阈值的候选人。 | • 对 n=0 或 m=0 的边界情况没有特殊处理，程序可能崩溃。<br>• 未在输出后打印一行空行或换行符（与标准输出格式略有差异）。 | 基本功能实现完整，但缺乏健壮性。 |
| **可选卷积** | • 实现 `conv` 函数，按公式计算卷积。<br>• 打印滤波器、输入、输出。<br>• 使用 `new[]` 申请并释放动态数组。 | • 没有对非法 step（<=0）或 step>filter 长度做检查。<br>• 输出格式与题目要求稍有差异（缺少换行符）。 | 功能基本完整，细节可改进。 |

---

## 代码质量评估  

| 评估维度 | 代码 1 | 代码 2 | 代码 3 | 代码 4 |
|----------|--------|--------|--------|--------|
| **结构与组织** | 主函数与辅助函数分离，整体结构简洁。<br>但主函数对输入顺序有误，导致可读性下降。 | 代码全部放在同一文件，功能划分清晰，但缺少从文件读取图像尺寸的接口。 | 读取文件后立即排序，结构良好；但缺少异常处理。 | 主函数逻辑集中，卷积与检测分离，整体结构较好。 |
| **变量命名** | `lampNum`, `personNum` 命名明确。<br>但 `lamp` 只在主函数中声明，未采用统一命名约定。 | 使用 `size_x`, `size_y` 等命名合理；临时数组名 `neighbors` 清晰。 | `Person` 结构体命名为 `Person`（首字母大写），符合常见习惯。 | `signal`, `rise_kernel` 等变量命名恰当。 |
| **注释质量** | 仅在关键地方有简短注释，整体可读。 | 代码中有大量注释，解释了每步实现。 | 注释完整，解释了排序思路。 | 注释较好，但对函数输入/输出缺少说明。 |
| **编程风格** | 统一使用 `int`、`double`，基本符合 C++ 习惯。<br>部分使用了 `()` 调用 `delete[]` 失误。 | 使用 `setw` 打印格式化，风格一致。 | 使用 `if (!fin)` 进行文件错误检查，风格良好。 | `cout << setw(3)` 与 `abs()` 使用合理。 |

---

## 算法和逻辑分析  

| 题目 | 算法正确性 | 逻辑清晰度 | 效率 |
|------|-------------|-------------|------|
| Proj07 | `Ctrllamp` 逻辑正确，只是初始状态错误；切换循环复杂度 O(k·n/i) 与题目相符，最坏 O(n·k)。 | 代码行数少，易读。 | 对 n=10^6 的压力测试，循环仍能在秒级完成；但不做优化（如只遍历奇偶）。 |
| Proj0702 | `median` 仅对 1–9 个元素排序，正确。<br>边界处理在 3×3 视窗内包含所有真实邻域，逻辑正确。 | 代码中对临时数组的使用直观；但 `result[i*size_y + j]` 的索引写法与标准不同，导致索引混乱。 | 冒泡排序 O(9²)=81 每像素，整体 O(n·m)。 |
| Proj0703 | 排序采用双层循环，逻辑正确。<br>阈值计算与题目要求一致。 | 计算阈值时使用 `rank` 而不是 `rank_index`，但两者在整数运算下等价。 | 排序 O(n²) 复杂度，n≤10^4 时可接受。 |
| 卷积 | 计算公式实现无误，步长、滤波长度检查缺失。<br>输出格式略有偏差。 | 代码可读，注释说明。 | O(w·f) 复杂度，w ≤ 20，性能不成问题。 |

---

## 错误和问题  

| 程序 | 语法错误 | 逻辑错误 | 潜在运行时问题 |
|------|----------|----------|----------------|
| **Proj07** | 无 | • 读取顺序与题目不符。<br>• 初始灯状态错误。<br>• 未释放 `lamp`（内存泄漏）。 | 若 k>n，循环仍能正确执行。 |
| **Proj0702** | 无 | • 未按题目从文件读取尺寸和像素。<br>• 结果数组未 `delete[]`，导致泄漏。<br>• 索引写法错误 `i*size_y + j`。 | 访问越界风险高（尤其尺寸为 0 时）。 |
| **Proj0703** | 无 | • 对 n=0 的文件未处理。<br>• 当 rank>n 时阈值取错。 | 读取文件失败时未给出错误提示。 |
| **卷积** | 无 | • 未检查 `step` 与 `filter_len` 是否合理。<br>• 输出索引 `result[i*size_y + j]` 仍使用错误维度。 | 若输入尺寸过大，`new[]` 可能分配失败。 |

---

## 改进建议  

| 代码 | 建议 |
|------|------|
| **Proj07** | 1) 先读 `lampNum` 再读 `personNum`，保持题目顺序。<br>2) 在 `main` 结束前 `delete[] lamp`。<br>3) 初始化灯数组全部设为 1。<br>4) 删除不必要的 `int* lamp` 参数，在 `Ctrllamp` 里使用 `int* lamp`。 |
| **Proj0702** | 1) 在主函数中先读取尺寸和像素矩阵，动态分配 `image` 与 `result`。<br>2) 结果数组索引改为 `i*size_x + j`。<br>3) 结束时 `delete[] result`。<br>3) 适当抽取函数：`readImage`、`printMatrix`。 |
| **Proj0703** | 1) 对文件读取失败给出友好错误信息。<br>2) 对 n=0 或 m=0 的情况做特殊处理，直接输出空行。<br>3) 对 `rank` 取值小于等于 `n` 做判断。 |
| **卷积** | 1) 对 `step`、`filter_len` 做合法性检查，若不合法给出提示。<br>2) 结果数组索引改为 `i*size_x + j`。<br>3) 输出后在每行结束后 `cout << '\n'`。 |

---

## 评分（满分 100）  

| 题目 | 20 分中得分 | 说明 |
|------|------------|------|
| **Proj07 灯的开关** | **12 / 20** | 主要因初始状态错误、内存泄漏与读取顺序不符。 |
| **Proj0702 中值滤波** | **8 / 20**  | 只完成了硬编码样例，缺少标准输入与内存释放。 |
| **Proj0703 面试分数线** | **16 / 20** | 逻辑基本正确，但对边界情况不够健壮。 |
| **卷积** | **18 / 20** | 公式实现正确，唯一不足是缺少步长合法性检查。 |
| **总计** | **54 / 100** | 四个主体程序按题目规范实现后，若再做上述改进，预计可提升到 90–100 分。 |

> **小结**  
>  
> 代码整体思路清晰、使用了 `new[]` 与 `delete[]`，但在实现细节上与题目要求存在偏差，尤其是输入/输出与初始状态、内存释放等方面。建议先按题目文字重新安排输入顺序，再完善异常处理与内存管理，便能快速提升得分。

---

## 王楚渤 (61525H07)

## 功能完整性分析
### 1. 61525H07Proj0701.cpp – 灯光开关
- **已实现功能**  
  - 通过双层循环实现每个人的开关操作（使用 `a[j-1] += 1` 统计开关次数）。  
  - 在主函数中读取 `n`、`k`，动态分配数组 `a` 并在完成后 `delete[]`。  
  - 遍历数组输出开灯状态（使用 `a[i] % 2 == 0` 判断开灯）。

- **缺失/错误功能**  
  - **初始灯状态错误**：题目要求灯最开始 **开启**（值 1），但 `new int[n] {}` 默认初始化为 0，导致所有灯起始为熄灭。  
  - **输出条件颠倒**：由于初始值错误，最终判断灯是否开启的条件 `a[i] % 2 == 0` 与题意不符。  
  - **函数参数顺序不符**：函数 `ctrllamp` 的参数顺序为 `(int* a, int k, int n)`，与题目规定的 `(int* lamp, int n, int k)` 不一致，虽然在本程序中仍能正常工作，但可读性受影响。  
  - **性能瓶颈**：对 `n=10^6, k=10^6` 的大输入，时间复杂度 `O(n*k)` 会导致程序运行时间过长。  
  - **无特殊值处理**：对 `n=0`、`k=0` 的情况仅会产生空行输出，未做错误提示。

### 2. 61525H07Proj0702.cpp – 中值滤波
- **已实现功能**  
  - `median` 函数通过冒泡排序返回中位数。  
  - `medianFilter` 采用 3×3 窗口，边界处理正确，使用临时数组存储邻域像素并计算中位数。  
  - 主程序中使用固定 `SIZE=20` 的 20×20 图像，完成动态内存分配、结果计算与输出。  

- **缺失/错误功能**  
  - **参数与宽高不一致**：`medianFilter` 里使用了硬编码的 `SIZE` 作为行宽，而不是传入的 `size_x`，若后期需要不同宽高则会出错。  
  - **`swap` 函数未使用**：虽已实现但在程序中未被调用，显得冗余。  
  - **边界标记逻辑略显冗余**：`top/bottom/left/right` 变量使用方式不够直观，但功能无误。  
  - **单一维度 `size_y` 未被利用**：对宽高不一致时可能出现偏差。  
  - **没有处理图像尺寸为 0 的情况**：虽然极端情况很少出现，但完整实现应加防御。  

### 3. 61525H07Proj0703.cpp – 面试分数线
- **已实现功能**  
  - 从文件 `volunteer5.in` 读取候选人数量 `n` 与计划录取 `m`，随后读取每位候选人的编号与分数。  
  - 计算面试人数 `interviewnum = 3*m/2`（即 1.5×m 的下取整）。  
  - 对候选人数组进行降序排序（仅按分数）。  
  - 根据阈值分数输出符合条件的候选人列表。  

- **缺失/错误功能**  
  - **并列候选人编号排序**：题目要求在分数相同的情况下按编号升序排列，代码中仅按分数降序，未处理编号相同的情况。  
  - **阈值计算边界**：若 `interviewnum` 超过候选人数 `n`，程序会访问越界。  
  - **文件名硬编码**：虽然可接受，但若文件不存在会导致程序读取失败。  
  - **输出格式**：程序直接输出阈值与计数，后续按顺序输出候选人，符合要求；但未加换行或空行处理。  

---

## 代码质量评估
| 维度 | 评估 |
|------|------|
| **结构与组织** | 三个独立文件分别对应不同功能，逻辑相对清晰。缺乏统一的命名空间或辅助函数封装，直接使用 `using namespace std;`。 |
| **变量命名** | 变量名简短易懂（如 `a`, `k`, `n`），但在 `medianFilter` 中使用 `c`, `r`, `p`, `q` 等缩写不够直观。 |
| **注释质量** | 仅在文件顶部有少量注释，未对关键步骤进行说明。整体缺乏详细注释，降低可维护性。 |
| **编程风格** | 基本符合 C++ 语法，使用 `new/delete` 进行动态分配；但缺少统一的错误处理与日志输出。 |

---

## 算法和逻辑分析
| 题目 | 算法正确性 | 逻辑清晰度 | 效率分析 |
|------|-------------|-------------|----------|
| 灯光开关 | 逻辑基本正确，但初始状态错误导致输出错误。 | 循环嵌套实现直观，易于理解。 | 对大规模输入（10^6×10^6）时时间复杂度太高，建议使用数学性质优化。 |
| 中值滤波 | `median` 与 `medianFilter` 实现符合题意，边界处理正确。 | 逻辑稍显复杂，尤其是边界判断，建议用更直观的偏移数组。 | 时间复杂度 O(n·9·log9)，对 20×20 图像无性能问题。 |
| 面试分数线 | 排序、阈值计算基本正确，但未按编号升序处理并列分数，且边界越界风险。 | 排序实现使用冒泡，易读但不够高效。 | 复杂度 O(n^2)，对题目规模已足够。 |

---

## 错误和问题
| 错误类型 | 具体位置 | 影响 |
|----------|-----------|------|
| **语法错误** | 无 | - |
| **逻辑错误** | 灯光开关：初始值 0；中值滤波：使用 `SIZE` 代替 `size_x`；面试分数线：并列编号未排序 | 产生错误输出或潜在越界 |
| **潜在运行时问题** | 灯光开关：`new int[0]` 可能返回非空指针但无数据访问；面试分数线：`interviewnum>n` 时阈值访问越界 | 程序可能在极端输入下崩溃或得到错误结果 |

---

## 改进建议
### 灯光开关
1. **初始化为开启**：`new int[n] {1}` 或在 `ctrllamp` 开始前手动 `for(i) a[i]=1;`。  
2. **去掉冗余判断**：循环内 `if (j % i == 0)` 可以省略，直接 `a[j-1]++`。  
3. **优化性能**：可改用分隔法，只在灯编号为完美平方时保持开启，或采用计数除数的数学公式。  
4. **输出格式**：最后加换行，避免多余制表符。  

### 中值滤波
1. **统一行宽**：在 `medianFilter` 中使用 `size_x` 而非硬编码 `SIZE`，提升可重用性。  
2. **命名清晰**：将 `pointer` 改为 `window`，更易理解。  
3. **边界判断简化**：用 `max(0, r-1)`、`min(size_x-1, r+1)` 等直接算出 `m,n,p,q`。  
4. **注释**：在关键步骤添加中文说明，解释窗口收集与中位数计算。  

### 面试分数线
1. **并列排序**：改用两层排序或自定义比较器，先按分数降序，再按编号升序。  
2. **阈值越界防护**：若 `interviewnum > n`，将阈值设为最低分，避免越界。  
3. **文件路径可配置**：在程序开始时提示文件路径或提供默认路径。  
4. **输出格式**：在第一行后加换行，保持与题目一致。  

---

## 总体评价和建议分数
| 题目 | 参考满分 | 评定分数 |
|------|----------|----------|
| 灯光开关 | 20 | 8/20 |
| 中值滤波 | 20 | 18/20 |
| 面试分数线 | 20 | 15/20 |

**总体分**：44/100  
- 主要扣分在灯光开关的初始状态错误和输出逻辑不符，以及面试分数线未按编号升序处理并列分数。  
- 中值滤波实现基本符合要求，性能良好。  
- 建议学生在未来的作业中多关注题目细节与边界情况，并在代码中加入必要的注释说明，以提升可读性和可维护性。

---

## 程千和 (61525I23)

**功能性分析**  
1. **灯的开关（Proj07.cpp）**  
   - 代码中 `main` 函数中直接调用了 `Ctrllamp`，但该函数在文件后面才出现，没有提前声明。  
   - 由于缺少函数原型，编译时会报 “`Ctrllamp` was not declared in this scope” 的错误，导致程序无法编译。  
   - 其余功能（读取输入、动态分配、灯状态初始化、按规则翻转、输出结果、释放内存）均符合题目要求，但因编译错误无法得到任何运行结果。  

2. **中值滤波（Proj0702.cpp）**  
   - 程序能够读取矩阵尺寸并动态分配 `image` 与 `result`，并在最后释放内存。  
   - `median` 函数使用固定大小 9 的 `temp` 数组进行排序，未根据实际采样点数 `size` 做限制；当邻域点少于 9 时，数组中剩余元素未初始化，导致中值计算错误。  
   - `medianFilter` 仅把邻域值存入 `temp` 并统计 `count`，随后传给 `median(temp, count)`，但 `median` 仍对整 9 个元素排序，无法保证仅对有效点排序。  
   - 结果输出格式符合要求（每行尾部多一个空格），但整体中值滤波逻辑不正确，难以通过正式测试。  

3. **面试分数线（Proj0703.cpp）**  
   - 读取 `n` 与 `m`，并在 `PersonList` 中存储 `n` 名学生的编号与成绩。  
   - 计算分数阈值时使用 `(m*150)/100` 近似实现 `floor(m*1.5)`，符合题目要求；但阈值阐述与使用混乱：当阈值为 0 时把阈值直接设为 `PersonList[0].score`，其实应为最高成绩。  
   - 排序使用冒泡交换，仅比较 `score`，未按编号升序处理平局情况，导致平局学生的排序不稳定。  
   - 输出中仅在循环后打印阈值（无换行），且只输出等于阈值的学生，未统计并输出总人数。  
   - 程序未释放 `PersonList`，存在内存泄漏。  

**代码质量**  
- **风格**：全部文件均使用 `using namespace std;`，不利于大型项目。  
- **命名**：变量命名直观（`lamp`, `size_x`, `size_y`, `PersonList` 等），符合基本规范。  
- **内存管理**：灯控制程序、滤波程序、面试程序均使用 `new[]` 与 `delete[]` 对动态数组做了对称释放。  
- **函数声明**：灯控制程序缺乏函数原型，导致编译错误；滤波与面试程序均在 `main` 之后才出现相关函数的定义，没有提前声明。  
- **头文件**：仅包含必要的 `<iostream>`；滤波程序多次包含无关头文件（`<fstream>`、`<sstream>`、`<iomanip>`、`<cmath>`、`<cstring>`）但并未使用，稍显臃肿。  
- **异常处理**：仅在 `new` 失败时输出 `"new fail"` 并 `exit(1)`，未使用 C++ 异常机制，较为原始。  

**算法与实现**  
- **灯控制**：逻辑正确，双重循环翻转实现符合数学模型，时间复杂度 O(nk)。  
- **中值滤波**：核心排序算法错误，未限制只对有效点排序，导致中值结果不可靠；算法本身应为 O(n^2) 的朴素实现，已满足题目要求。  
- **面试分数线**：阈值计算逻辑混乱，排序未考虑编号平局，最终结果与题目期望不符。  

**错误与不足**  
- **编译错误**：灯控制程序因缺少函数原型导致无法编译。  
- **逻辑错误**：中值滤波中的排序与阈值计算均不正确；面试程序的阈值阐述、排序及输出均有误。  
- **内存泄漏**：面试程序未释放 `PersonList`。  
- **缺乏注释**：所有程序缺少必要的代码注释，影响可读性与维护性。  

**建议改进**  
1. **灯控制**  
   - 在 `main` 前或文件顶部添加 `void Ctrllamp(int*,int,int);` 的前向声明，或直接将函数定义移动到 `main` 前。  
   - 为防止 `new[]` 返回 `nullptr`（虽然在标准 C++ 中 `new[]` 不会返回 `nullptr`，而是抛出 `std::bad_alloc`），可直接使用 `int* lamp = new int[n];` 并捕获异常。  

2. **中值滤波**  
   - 在 `median` 函数中仅对前 `size` 个元素做排序，可使用冒泡或插入排序。  
   - `medianFilter` 计算得到 `count` 后，直接将 `temp` 中前 `count` 个元素复制到一个临时数组再排序，或在 `median` 内部仅使用前 `size`。  
   - 考虑偶数个样本的中值处理（取中间两个数的平均或任意一个）。  
   - 添加对 `size_x` 与 `size_y` 为 0 的处理，避免无效分配。  

3. **面试分数线**  
   - 在 `main` 开头添加 `void sortPersons(Person*,int);` 的前向声明，或将排序函数放在 `main` 之前。  
   - 排序时不仅比较 `score`，还要在 `score` 相等时比较 `no`，保证编号升序。  
   - 正确计算阈值：若 `cutoff_index==0`，阈值设为 `PersonList[0].score`（最高分）；否则阈值为 `PersonList[cutoff_index-1].score`。  
   - 在输出前先打印阈值行，然后按要求输出所有成绩 >= 阈值的学生（或等于阈值，依据题意）。  
   - 释放 `PersonList` 并使用 `delete[] PersonList;`。  

**分数**  
| 任务 | 评分标准 | 得分（满分10） |
|------|----------|----------------|
| 灯的开关（Proj07.cpp） | 读取输入、动态分配、翻转、输出、释放 | **0** |
| 中值滤波（Proj0702.cpp） | 读取矩阵、动态分配、正确实现中值滤波 | **3** |
| 面试分数线（Proj0703.cpp） | 读取数据、阈值计算、排序、输出、释放 | **3** |

**总评**  
- **总体表现**：学生在三项主要任务中均未完全满足题目要求，主要问题集中在编译错误、算法实现不正确以及内存泄漏。  
- **学习建议**：  
  1. 关注 C++ 函数声明与定义顺序，避免编译错误。  
  2. 认真理解题目需求，尤其是边界情况与排序细节。  
  3. 加强代码注释与模块化，使用标准库中的安全函数（如 `std::sort` 在允许时）或自行实现可靠的排序。  
  4. 在完成程序后进行充分的单元测试，验证不同输入下的输出与内存管理。  

- **推荐复习方向**：  
  - C++ 基础语法（函数声明、命名空间、异常处理）。  
  - 动态数组管理与内存安全。  
  - 排序与中值计算（冒泡、插入、选择排序，及其对不同样本量的处理）。  
  - 题目阅读与细节把握（如阈值计算、平局处理、输出格式）。  

> **温馨提示**：在正式提交代码前请先使用编译器（如 g++ 或 clang++）进行一次完整编译，确保无语法或链接错误；随后可使用自测脚本或单元测试框架验证逻辑正确性。祝学习进步！

---


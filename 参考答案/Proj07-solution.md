# Proj07 参考答案

## 题目 1

### 题目描述

有 n 盏灯，编号为 1～n。
第 1 个人将所有灯关闭；
第 2 个人按下所有编号为 2 的倍数的灯的开关；
第 3 个人按下所有编号为 3 的倍数的灯的开关；
……
依此类推，共有 k 个人参与操作。

若灯原来是关的，被按后会打开；原来是开的，被按后会关闭。
要求：

1. 使用**动态数组**存储灯的状态；
2. 设计自定义函数 `Ctrllamp`，仅完成灯状态的控制，不负责输出；
3. 在 `main` 函数中输入 n 和 k，调用 `Ctrllamp` 后输出最终处于打开状态的灯编号。

### 解题思路

1. **数据结构设计**

   * 使用 `new` 申请一个长度为 `n` 的动态数组，数组下标 `0 ~ n-1` 分别表示编号 `1 ~ n` 的灯；
   * 数组元素可用 `bool` 或 `int` 表示灯的状态（如 `0` 表示关，`1` 表示开）。

2. **初始化**

   * 第 1 个人把所有灯关闭，因此数组初始状态全部置为 `0`。

3. **模拟控制过程**

   * 对第 `i` 个参与者（`i = 2 ~ k`），遍历所有编号为 `i` 的倍数的灯；
   * 对应灯的状态取反（开↔关）。

4. **函数职责划分**

   * `Ctrllamp` 函数：只负责根据 `n` 和 `k` 修改动态数组中的灯状态；
   * `main` 函数：负责输入、调用函数、输出结果以及释放动态内存。

### 参考代码

```cpp
#include <iostream>
using namespace std;

void Ctrllamp(bool* lamp, int n, int k)
{
    // 第1个人：所有灯关闭
    for (int i = 0; i < n; i++) {
        lamp[i] = false;
    }

    // 第2个人到第k个人
    for (int person = 2; person <= k; person++) {
        for (int idx = person; idx <= n; idx += person) {
            lamp[idx - 1] = !lamp[idx - 1];  // 状态取反
        }
    }
}

int main()
{
    int n, k;
    cout << "请输入灯的数量n：";
    cin >> n;
    cout << "请输入操作人数k：";
    cin >> k;

    // 动态申请数组
    bool* lamp = new bool[n];

    // 调用控制函数
    Ctrllamp(lamp, n, k);

    // 输出最终开着的灯
    for (int i = 0; i < n; i++) {
        if (lamp[i]) {
            cout << (i + 1) << " ";
        }
    }
    cout << endl;

    // 释放动态内存
    delete[] lamp;
    return 0;
}
```

### 提醒与注意事项

1. **必须使用动态数组**
   本题明确要求使用 `new / delete` 进行内存管理，不能使用 `vector` 或静态数组。
2. **需要明确在何处释放内存**
   动态数组使用完毕后，必须调用 `delete[]` 释放，防止内存泄漏。
3. 这道题大家做得都比较好，大部分同学能够完成题目要求。


## 题目 2

### 题目描述

二维数字灰度图像可表示为一个二维矩阵，矩阵中每个元素的取值范围为 0～255，表示对应像素的灰度值。由于图像在采集或传输过程中容易受到噪声干扰，需要对图像进行去噪处理。

中值滤波是一种常用的非线性滤波方法。其基本思想是：
以像素点 $(i,j)$ 为中心，取其周围 $3 \times 3$ 邻域内的像素值，将这些像素值按大小排序，取排序后的中间值作为滤波后该像素点的新灰度值。

本题要求：

1. 编写函数 `median`，实现对一维数组求中位数；
2. 编写函数 `medianFilter`，实现对灰度图像的中值滤波；
3. 使用**一维动态数组**存储二维图像数据；
4. 正确处理图像边界处像素点邻域不足 9 个的情况。


### 解题思路

1. **数据存储方式**

   * 将二维图像按行优先方式存储在一维数组中；
   * 像素 $(i,j)$ 在一维数组中的下标为：
     $$
     index = i \times size_y + j
     $$

2. **中位数计算（median 函数）**

   * 对输入数组进行升序排序（可采用冒泡排序或选择排序）；
   * 若元素个数为 `size`，则中位数位于 `arr[size/2]`。

3. **中值滤波实现（medianFilter 函数）**

   * 对图像中每一个像素 $(i,j)$，遍历其 $(3 \times 3)$ 邻域；
   * 对越界位置进行判断，只收集合法像素；
   * 将收集到的像素值存入长度为 9 的临时数组；
   * 调用 `median` 函数求中值，作为滤波后的像素值。

4. **边界处理**

   * 图像边缘像素邻域内像素数量小于 9；
   * 直接对已有的像素取中位数，符合题目要求。

### 参考代码

```cpp
// 中值滤波

#include <iostream>
#include <iomanip>

const int SIZE = 20;			// 图像由 20*20 像素组成

// 自定义函数median：实现对一组长度为size的数据arr，求中位数
// Your Code
int median(int* arr, int size)
{
    // 简单冒泡排序
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
            }
        }
    }
    return arr[size / 2];
}


//中值滤波函数
/**   medianFilter
 * @brief                 中值滤波
 * @param image           存储滤波前图像
 * @param result          存储结果图像
 * @param size_x,size_y   表示二维图像的大小
**/

void medianFilter(int* image, int* result, int size_x, int size_y)
{
    int window[9];   // 存储邻域像素
    int count;

    for (int i = 0; i < size_x; i++) {
        for (int j = 0; j < size_y; j++) {

            count = 0;

            // 遍历 3×3 邻域
            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    int x = i + dx;
                    int y = j + dy;

                    // 边界检查
                    if (x >= 0 && x < size_x && y >= 0 && y < size_y) {
                        window[count++] = image[x * size_y + y];
                    }
                }
            }

            // 求中位数
            result[i * size_y + j] = median(window, count);
        }
    }
}

int main() {
	int image[SIZE][SIZE] =						// 存储原始图像
	{
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,100,0,0,
		0,0,0,100,0,0,0,0,100,0,0,0,100,0,0,0,0,0,0,0,
		0,0,0,0,0,0,100,0,0,200,200,0,0,0,0,100,100,0,0,100,
		0,0,0,0,0,0,0,0,200,200,100,200,0,0,0,0,0,100,0,0,
		0,0,0,100,0,0,0,200,200,200,200,200,200,0,100,0,0,0,0,100,
		0,100,0,0,100,0,200,200,200,200,200,200,200,100,0,0,0,0,0,0,
		0,0,0,0,0,200,200,100,200,200,200,200,200,200,200,0,0,0,0,0,
		0,0,0,0,200,200,200,200,200,200,200,200,200,200,200,200,0,0,0,0,
		100,0,0,200,200,100,200,200,200,200,200,200,200,200,200,200,200,0,0,0,
		0,0,0,200,200,200,200,200,200,200,200,200,200,100,200,200,200,0,0,0,
		0,0,0,0,200,200,200,200,200,200,200,100,200,200,200,200,0,100,0,0,
		0,0,0,0,0,200,200,200,200,200,200,200,200,200,200,0,0,0,0,100,
		0,0,0,100,100,0,100,200,200,200,100,200,200,200,0,0,0,100,0,0,
		0,0,0,0,0,0,0,200,200,200,100,200,200,0,100,0,0,100,0,0,
		0,0,0,0,0,0,0,0,200,200,200,200,0,0,0,0,0,0,0,100,
		0,100,100,0,0,0,0,0,0,100,200,0,0,0,0,0,0,0,0,0,
		0,0,0,0,0,0,0,0,100,0,100,0,0,0,100,0,100,0,0,0,
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,100,0,0,0,0,100,
		0,0,0,0,0,0,0,0,0,0,0,100,0,0,0,100,0,0,0,100,
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,100,0,
	};

	// 创建动态一维数组result，存储检测结果图像
	int* result = new int[SIZE * SIZE] {0};

	// 执行中值滤波
	medianFilter(*image, result, SIZE, SIZE);
	// 输出原始图像
	std::cout << "Image:\n";
	for (int i = 0; i < SIZE; i++) {
		for (int j = 0; j < SIZE; j++) {
			std::cout << std::setw(5) << image[i][j];
		}
		std::cout << std::endl;
	}


	// 输出处理结果
	std::cout << "\nResult:\n";
	for (int i = 0; i < SIZE; i++) {
		for (int j = 0; j < SIZE; j++) {
			std::cout << std::setw(5) << result[i * SIZE + j];
		}
		std::cout << std::endl;
	}

	// 其它必要处理
	delete[] result;

	return 0;
}

```

### 问题拓展

**若将 `medianFilter` 的参数改为二维数组形式：**

```cpp
void medianFilter(int image[][COL], int result[][COL], int size_x);
```

在 `main` 函数中可直接传入二维数组名进行调用。

**实现方案比较：**

* 一维数组实现方式更加灵活，适用于动态大小图像，便于使用 `new/delete` 管理内存；
* 利用一维数组模拟访问二维数组，代码的通用性更好，可对任意大小的图像仅需滤波处理，且矩阵内存存储的连续的，访问效率高。
* 很多同学提到“二维数组实现方式更直观”，但数组列数需在编译期确定，不利于处理规模不确定的问题。所谓“直观”可能是同学们不习惯一维数组的索引计算方式。

因此，在本题中，**使用一维动态数组更合理**。


### 提醒与注意事项

1. 对于排序函数，很多同学采用了选择排序、冒泡排序等之前学过的方式，但部分同学的算法设计仍有优化的空间，可以参考注释以及以前作业的内容。
2. 边界处理是本题的难点之一，必须确保在访问邻域像素时不越界。
3. 矩阵的输出格式要整齐，可以使用 `iomanip` 头文件中的 `setw` 函数设置输出宽度。

## 题目 3

### 题目描述

志愿者选拔分为**笔试**和**面试**两个阶段。设共有 n 名选手参加笔试，计划录取 m 名志愿者。

面试分数线的确定规则如下：

* 面试分数线取**按笔试成绩从高到低排序后，第 $m \times 1.5$ 名选手的笔试成绩**；
* 所有**笔试成绩不低于该分数线**的选手，均可进入面试（若出现同分情况，人数可能超过 $m \times 1.5$）。

要求：

1. 使用**动态结构数组**存储选手信息；
2. 自定义函数完成排序、分数线确定和输出；
3. 按要求格式输出所有选手信息和进入面试的选手名单。

### 解题思路

1. **数据结构设计**
   使用结构体 `person` 存储每位选手的报名号和笔试成绩，通过 `new` 动态申请结构体数组：

   ```cpp
   struct person {
       int no;
       int score;
   };
   ```

2. **读入与初始输出**

   * 从文件或标准输入中读入选手信息；
   * 原样输出所有选手的报名号和成绩，作为第一部分结果。

3. **排序策略**

   * 按笔试成绩**从高到低排序**；
   * 若成绩相同，按原始文件选手顺序输出；
   * 排序可采用冒泡排序，避免使用系统排序函数。

4. **确定面试分数线**

   * 计算 `lineIndex = floor(m * 1.5) - 1`；
   * 面试分数线即为排序后该位置选手的成绩。

5. **确定最终面试名单**

   * 从高分开始遍历，只要成绩 ≥ 分数线，均计入面试名单；
   * 统计实际进入面试的人数。

6. **模块化设计**

   * `print`：输出选手信息；
   * `sortPersons`：排序；
   * `sourceline`：确定分数线并输出面试名单。

### 参考代码

```cpp
// 志愿者选拔

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cmath>

struct person {
	int no;         // 报名号
	int score;      // 笔试成绩
};

/**
* @brief           从文件读取报名选手信息
*
* @param filename  文件名
* @param n         报名选手总数
* @param m         计划录取志愿者人数
* @return          报名选手信息动态数组首地址
*/
person* readfile(std::string filename, int& n, int& m)
{
	std::ifstream ifile(filename);               // 测试时修改文件名
	if (!ifile) {
		std::cout << "file open fail!\n";
		return nullptr;
	}
	// 读取报名选手总数,计划录取志愿者人数
	ifile >> n >> m;

	// 创建动态数组存储报名者信息
	person* parr = new person[n];    // parr为指向动态数组首地址的指针

	// 读取报名人信息
	for (int i = 0; i < n; i++) {
		ifile >> parr[i].no >> parr[i].score;
	}

	ifile.close();
	return parr;
}

/**
* @brief        输出选手信息
* @param parr   选手信息数组首地址
* @param len    待输出信息个数
*/
void print(person *parr, size_t len)
{
	for (size_t i = 0; i < len; ++i)
	{
		std::cout << " " << parr[i].no << std::setw(6) << parr[i].score << std::endl;
	}
}

/**
* @brief        确定面试分数线及面试人数
* @param parr   报名选手信息动态数组首地址
* @param n      报名选手总数
* @param m      计划录取志愿者人数
* @param interviewnum   面试人数
* @return       分数线
*/
int sorceline(person parr[], int n, int m, int& interviewnum)
{
	// 预面试人数
	interviewnum = std::min(n, static_cast<int>(floor(m * 1.5)));
	// 计算分数线：基于冒泡排序，从大到小，最先“冒出”最大值在0下标
	bool bflag = 1;
	for (int i = 0; bflag && i < n - 1; ++i)
	{
		// 已排序i个数据，超过预面试人数
		if ((i > interviewnum)&& (parr[i - 1].score < parr[interviewnum - 1].score))                       
			break;
		bflag = 0;
		for (int j = n - 1; j > i; --j)
		{
			//if ((parr[j].score > parr[j - 1].score)||((parr[j].score == parr[j - 1].score)&& (parr[j].no < parr[j - 1].no)))		// 成绩相同，按报名号从小到大排列
			if (parr[j].score > parr[j - 1].score)
			{
				person t = parr[j];
				parr[j] = parr[j - 1];
				parr[j - 1] = t;
				bflag = 1;
			}
		}
	}
	// 分数线
	int g = interviewnum > 0 ? parr[interviewnum - 1].score : 0;

	// 考虑interviewnum之后选手成绩达线
	while (interviewnum < n)
	{ 
		if (parr[interviewnum].score == g)
			++interviewnum;
		else
			break;
	}

	return g;
}

int main()
{
	// 读文件，创建动态数组存储报名者信息
	int n, m;	// 报名选手总数,计划录取志愿者人数
	person* parr = readfile("volunteer.in", n, m);// parr为指向动态数组首地址的指针
	
	// 输出所有选手名单
	std::cout << " 选手总数: " << n << "    计划录取志愿者人数:" << m << std::endl;
	std::cout << " Applicants:" << std::endl;
	print(parr, n);
	std::cout << " ----------------------\n";

	// 确定面试分数线
	int interviewnum = 0;
	int g = sorceline(parr, n, m, interviewnum);

	// 输出面试信息、人数、面试人员名单
	std::cout << " " << g << "     " << interviewnum << std::endl;
	print(parr, interviewnum);

	delete[]parr;           // 释放动态数组空间
	return 0;
}
```


**如何确定最终进入面试的选手？**

> 首先按笔试成绩从高到低**排序**，取第 $m \times 1.5$ 名选手的成绩作为面试分数线。随后遍历排序后的选手列表，所有成绩不低于该分数线的选手均进入面试。若分数线处存在同分情况，则所有同分选手一并进入面试，因此最终面试人数可能超过计划的 150%。

### 提醒与注意事项

1. 题目要求同分选手均进入面试，部分同学未考虑该情况，导致错误。
2. 很多同学没有看到简答题？简答题的核心在于“排序”，答出排序即可，很多同学并没有给出解答，可能是审题不仔细。
3. 这道题目同样用到了排序算法，与上题类似，很多同学的排序算法有优化的空间。

## 附加题

### 题目描述

在机器学习与信号处理领域，**卷积（Convolution）**常用于从原始信号中提取特征。其基本思想是：
使用一个卷积核（滤波器）在原始特征信号上按一定步长滑动，对覆盖范围内的信号与卷积核对应元素相乘并求和，从而生成一组新的特征。

已知：

* 原始特征信号长度为 w；
* 卷积核长度为 f；
* 滑动步长为 s；

则卷积后新特征的长度为：
$$
L = \left\lfloor \frac{w - f}{s} \right\rfloor + 1
$$

本题要求：

1. 编写卷积函数 `conv`，使用动态数组存储卷积结果；
2. 在 `main` 函数中完成给定测试案例；
3. 进一步利用卷积操作，设计卷积核与阈值，对给定信号进行异常检测。

### 解题思路

#### 1. 卷积计算思路

* 使用一维数组存储原始信号和卷积核；
* 从信号起始位置开始，每次按步长 `s` 向右滑动；
* 对每一个位置，计算：
  $$
  y_k = \sum_{i=0}^{f-1} \text{signal}\[k \cdot s + i\] \times \text{filter}[i]
  $$
* 将结果存入动态数组中。

#### 2. 动态内存管理

* 根据公式动态计算输出长度；
* 使用 `new[]` 申请结果数组；
* 使用完成后通过 `delete[]` 释放内存。

#### 3. 异常检测设计思路

* 对“突增”“突降”或“毛刺”信号，可设计**差分型卷积核**（如 `[-1, 0, 1]` 或 `[1, -2, 1]`）；
* 卷积结果绝对值超过设定阈值时，判定该位置附近存在异常；
* 结合卷积输出索引与步长，定位异常在原始信号中的位置。

### 参考代码

```cpp
#include <iostream>
#include <cmath>
#include <cstdlib>
using namespace std;

/*
 * 函数名：conv
 * 功  能：对一维信号进行卷积运算
 * 参  数：
 *   signal   - 原始信号
 *   w        - 原始信号长度
 *   filter   - 卷积核
 *   f        - 卷积核长度
 *   step     - 滑动步长
 *   outlen   - 卷积结果长度（引用返回）
 * 返回值：
 *   动态申请的卷积结果数组首地址
 */
double* conv(double* signal, int w,
             double* filter, int f,
             int step, int& outlen)
{
    outlen = (w - f) / step + 1;
    double* result = new double[outlen];

    for (int k = 0; k < outlen; k++) {
        result[k] = 0.0;
        for (int i = 0; i < f; i++) {
            result[k] += signal[k * step + i] * filter[i];
        }
    }
    return result;
}

int main()
{
    // a) 卷积核
    double filter[] = { -2.5, 0, 1, 1.5 };
    int f = 4;

    // b) 原始信号长度
    const int w = 20;

    // c) 生成原始信号
    double featuresig[w];
    srand(1);
    for (int i = 0; i < w; i++) {
        featuresig[i] = rand() % 20 + 1;
    }

    // d) 卷积
    int outlen;
    double* result = conv(featuresig, w, filter, f, 2, outlen);

    // e) 输出结果
    cout << "Filter: ";
    for (int i = 0; i < f; i++) cout << filter[i] << " ";
    cout << endl;

    cout << "Signal: ";
    for (int i = 0; i < w; i++) cout << featuresig[i] << " ";
    cout << endl;

    cout << "Convolution result: ";
    for (int i = 0; i < outlen; i++) cout << result[i] << " ";
    cout << endl;

        // 上升检测卷积核
    double riseFilter[] = { -1, 0, 1 };
    // 毛刺检测卷积核
    double spikeFilter[] = { 1, -2, 1 };

    int lenRise, lenSpike;
    double* riseResult  = conv(featuresig, w, riseFilter, 3, 1, lenRise);
    double* spikeResult = conv(featuresig, w, spikeFilter, 3, 1, lenSpike);

    // 阈值（可根据实验自行调整）
    double riseTh  = 10.0;
    double spikeTh = 15.0;

    // 异常检测与输出
    for (int i = 0; i < w; i++) {

        // 卷积中心对应的位置为 i
        int convIdx = i - 1;
        if (convIdx < 0 || convIdx >= lenRise) continue;

        if (fabs(riseResult[convIdx]) > riseTh) {
            cout << "在 " << i << " 位置，检测到【上升】信号" << endl;
        }

        if (fabs(spikeResult[convIdx]) > spikeTh) {
            cout << "在 " << i << " 位置，检测到【毛刺】信号" << endl;
        }
    }

    delete[] riseResult;
    delete[] spikeResult;

    delete[] result;
    return 0;
}
```

#### 3. 信号异常检测示例分析

给定信号：

```cpp
int sig[] = {1,1,12,14,12,10,6,20,7,5,3,2,1,1,10,14,13,12,12,12,9,7,17,1,1,1,0};
```

**设计方案示例：**

* 卷积核：`[-1, 0, 1]`（检测上升或突变）
* 阈值：如 `|conv_result| > 10` 判定为异常

当卷积输出在对应位置超过阈值时，即可判定该位置附近存在信号异常（如上升沿或毛刺）。


### 提醒与注意事项

1. **必须使用动态数组**
   卷积结果长度运行时才能确定，不能使用静态数组。

2. **输出长度公式易错**
   $$
   \left\lfloor \frac{w - f}{s} \right\rfloor + 1
   $$
   必须使用整数除法，而非浮点除法。

3. **异常检测不是唯一答案**
   卷积核的设计可以有多种方案，阈值的选择也可根据实际需求调整，也有其他的卷积核可以完成其他任务，如进行平滑处理等，同学们可以自行搜索资料




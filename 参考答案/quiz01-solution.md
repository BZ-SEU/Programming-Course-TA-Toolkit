# Quiz01 参考答案

## 题目一（Problem 1）

### 1. 变量c和x的内存表示结果（采用十六进制表示，并满足所占内存字节数）

- **变量c**：类型为`char`（c++中默认`char`为`signed char`），占1字节。`c`初始化为`129`时，由于129超出`signed char`的范围（-128到127），发生<font color='red'>溢出</font>。129的二进制为10000001，对应十六进制0x81，表示-127（二进制补码）。因此，c的内存表示为**0x81**（1字节）。

- **变量x**：类型为`int`，通常占4字节。赋值`x = c`时，c的值为-127，程序会将变量`c`强制转换为变量`x`的格式，即`int`。因此`x`的值为-127。在32位系统中，-127的二进制补码表示为11111111 11111111 11111111 10000001，对应十六进制0xFFFFFF81。因此，x的内存表示为**0xFFFFFF81**（4字节，实际字节序可能因系统而异，但十六进制值相同）。

### 2. 代码的运行结果及分析

代码运行结果：
```
c: �
c+1: -126
x: -127
```

分析：
- `std::cout << "c:" << c`：由于`c`是signed char且值为-127（内存0x81），当输出c时，`std::cout`将其解释为字符。ASCII值129（0x81）对应扩展ASCII字符，通常不可打印，因此输出可能显示乱码、特殊字符（如"�"）或无显示（取决于终端和字符集）。
- `std::cout << "\nc+1: " << c+1`：表达式`c+1`中，`c`（值为-127）首先进行整数提升为`int`类型，然后加1，结果为-126。由于`c+1`是`int`类型，`std::cout`输出数字-126。
- `std::cout << "\nx: " << x`：`x`是`int`类型，值为-127，因此直接输出数字-127。

### 3. 若第1行改为`unsigned char c = 129;`，结果如何？为什么？

结果：
```
c: �
c+1: 130
x: 129
```

原因：
- `unsigned char c = 129;`：c为无符号字符类型，范围是0到255，因此129在范围内，c的值是129（内存表示为0x81）。
- `int x = c;`：x被赋值为129（无符号字符c被隐式转换为int类型），因此x的值为129。
- 输出时：
  - `std::cout << "c:" << c`：c值为129，输出时仍解释为字符。ASCII值129对应扩展ASCII字符，通常不可打印，因此输出可能显示乱码或特殊字符（类似第一部分）。
  - `std::cout << "\nc+1: " << c+1`：c为129，整数提升后加1得到130，输出数字130。
  - `std::cout << "\nx: " << x`：x值为129，输出数字129。

改为`unsigned char`后，没有溢出问题，c和x的值均为正数129，因此算术运算结果也不同。

### 拓展内容

如果我们在计算变量的内存表示结果之后，希望与计算机实际的结果进行比较，可以编写程序让计算机自行输出当前变量表示结果。但是计算机无法直接输出变量在内存中的十六进制表示，故我们需要通过将变量地址转换为`unsigned char`指针来逐字节输出内存内容。

以第一问代码为例，同学们可以自行补充第三问的代码。

```cpp
#include <iostream>
#include <iomanip>
#include <cstring>
using namespace std;

int main() {
    char c = 129;
    int x = c;
    
    // 输出c的内存表示
    cout << "c的内存表示: ";
    unsigned char* c_bytes = reinterpret_cast<unsigned char*>(&c);
    for (size_t i = 0; i < sizeof(c); ++i) {
        cout << hex << setw(2) << setfill('0') 
             << static_cast<int>(c_bytes[i]) << " ";
    }
    cout << endl;
    
    // 输出x的内存表示
    cout << "x的内存表示: ";
    unsigned char* x_bytes = reinterpret_cast<unsigned char*>(&x);
    for (size_t i = 0; i < sizeof(x); ++i) {
        cout << hex << setw(2) << setfill('0') 
             << static_cast<int>(x_bytes[i]) << " ";
    }
    cout << dec << endl; // 恢复十进制输出
    
    // 输出运行结果
    cout << "c: " << c << endl;
    cout << "c+1: " << c+1 << endl;
    cout << "x: " << x << endl;
        
    return 0;
}
```

对于`unsigned char* c_bytes = reinterpret_cast<unsigned char*>(&c);`的解释:

`reinterpret_cast`是C++中的一种强制类型转换，用于在不同类型的指针之间进行转换。`&c`创建了一个指向变量`c`内存起始位置的指针，并将该指针类型转换为`unsigned char*`，保存到变量`c_bytes`中。

运行结果示例：

```bash
c的内存表示: 81 
x的内存表示: 81 ff ff ff
c: �
c+1: -126
x: -127
```

注意：`x的内存表示: 81 ff ff ff`而不是`x的内存表示: ff ff ff 81`是因为对于4Bytes的整数，高字节存放在内存的低地址，低字节存放在内存的高地址，因此输出是反的。

## 题目二（Problem 2）

### 单次输入单次计算

下面给出示例程序。

```cpp
#include<iostream>
#include<cmath>

int main() {
	using namespace std;
	
	//  添加代码1：定义被除数，除数
	int dividend, divisor;

	// 键盘输入被除数，除数
	cout << "Enter dividend and divisor: ";
	cin >> dividend >> divisor;

	// 添加代码2： 实现运算结果商各种形式输出
	double dres = static_cast<double>(dividend) / divisor;
	int ires;
	// 实数商Real number quotient
	cout << "Real quotient: " << dres << endl ;
	
	// 整数商：向零取整（trunc）
	cout << "Integer quotient(trunc): " << dividend / divisor << endl;

	// 整数商：向上取整（ceil）
	ires =int( dres >= 0 ? dres + 1 : dres);
	cout << "Integer quotient（ceil）: " << ires << endl;
	
	// 整数商：向下取整（floor）
	ires =int( dres >= 0 ? dres : dres - 1);
	cout << "Integer quotient（floor）: " << ires << endl;
	
	// 整数商：四舍五入（round）
	ires = static_cast<int>((dres >= 0) ? dres + 0.5 : dres - 0.5);
	cout << "Integer quotient（round）: " << ires << endl;
	
	return 0;
}
```

关于`static_cast<double>`的解释：这是一种显式类型转换操作，`static_cast`是C++中的一种显式类型转换操作符。它用于在兼容的类型之间进行安全的转换。`static_cast<double>(dividend)`将整数变量`dividend`转换为`double`类型，这种转换是安全的，因为整数可以无损地转换为浮点数。

程序输出示例：

```bash
Enter dividend and divisor: 15 9
Real quotient: 1.66667
Integer quotient(trunc): 1
Integer quotient(ceil): 2
Integer quotient(floor): 1
Integer quotient(round): 2
```

### 数组定义测试案例，循环完成测试

代码示例如下：

```cpp
#include<iostream>
#include<cmath>
using namespace std;

int main() {
	int dividend[4] = { 15, -15, -9, 9 };  // 被除数
	int divisor[4] = { 9, 9, -4, -4 };     // 除数

	for (int i = 0; i < 4; ++i) {
		cout << i + 1 << ":   dividend:" << dividend[i] << "    divisor:" << divisor[i] << '\n';

		double dres = static_cast<double>(dividend[i]) / divisor[i];
		int ires;
		// 实数商Real number quotient
		cout << "\tReal number quotient: " << dres << endl;

		// 整数商：向零取整（trunc）
		cout << "\tInteger quotient(trunc): " << dividend[i] / divisor[i] << endl;
		cout << "\ttrunc fun:" << trunc(dres) << endl;

		// 整数商：向上取整（ceil）
		ires = int(dres >= 0 ? dres + 1 : dres);
		cout << "\tInteger quotient(ceil): " << ires << endl;
		cout << "\tceiling fun:" << ceil(dres) << endl;

		// 整数商：向下取整（floor）
		ires = int(dres >= 0 ? dres : dres - 1);
		cout << "\tInteger quotient(floor): " << ires << endl;
		cout << "\tfloor fun: " << floor(dres) << endl;

		// 整数商：四舍五入（round）
		ires = static_cast<int>((dres >= 0) ? dres + 0.5 : dres - 0.5);
		cout << "\tInteger quotient(round): " << ires << endl;
		cout << "\tround fun: " << round(dres) << endl << endl;
	}

	return 0;
}
```

输出结果示例：

```bash
1:   dividend:15    divisor:9
        Real number quotient: 1.66667
        Integer quotient(trunc): 1
        trunc fun:1
        Integer quotient(ceil): 2
        ceiling fun:2
        Integer quotient(floor): 1
        floor fun: 1
        Integer quotient(round): 2
        round fun: 2

2:   dividend:-15    divisor:9
        Real number quotient: -1.66667
        Integer quotient(trunc): -1
        trunc fun:-1
        Integer quotient(ceil): -1
        ceiling fun:-1
        Integer quotient(floor): -2
        floor fun: -2
        Integer quotient(round): -2
        round fun: -2

3:   dividend:-9    divisor:-4
        Real number quotient: 2.25
        Integer quotient(trunc): 2
        trunc fun:2
        Integer quotient(ceil): 3
        ceiling fun:3
        Integer quotient(floor): 2
        floor fun: 2
        Integer quotient(round): 2
        round fun: 2

4:   dividend:9    divisor:-4
        Real number quotient: -2.25
        Integer quotient(trunc): -2
        trunc fun:-2
        Integer quotient(ceil): -2
        ceiling fun:-2
        Integer quotient(floor): -3
        floor fun: -3
        Integer quotient(round): -2
        round fun: -2
```

现在在程序中定义了除数和被除数，如何从键盘输入除数和被除数？需要使用循环吗？是定义只能输入四组，还是让用户自由选择输入几组数据？同学们可以作进一步思考。

由于这道题中有多个任务，所以代码注释和输出提示词就是必要的。设计合适的代码注释可以让你的cooperator更好地理解你的代码，而合适的输出提示词可以让你的用户更好地理解输出。代码注释和输出提示词的优化也是程序设计的重要一步！

## 题目三（Problem 3）

在C++中，同一个表达式中同时使用前置递增和后置递增操作符会导致**未定义行为**（Undefined Behavior）。这是因为表达式中变量的修改顺序没有明确定义，编译器可以选择任何计算顺序，从而产生不同的结果。本题中，表达式 `(x+1)*(++x)+(x++)`在x初值为1时，其计算结果取决于编译器的实现。

示例代码如下：

```cpp
#include <iostream>

int main() {
	int x = 1;
	int res = 0;
	// 一步完成计算
	std::cout << "一步完成计算(x + 1) * (++x) + (x++):\n";
	std::cout << "res = " << (x + 1) * (++x) + (x++) ;
	std::cout << "   x = " << x << "\n\n";

	// 两步完成计算
	x = 1;
	std::cout << "两步计算： \n";
	res = (x + 1) * (++x);
	std::cout << "a) (x + 1) * (++x)：" << res << "    x=" << x << std::endl;
	res = res + (x++);
	std::cout << "b) res = " << res << "    x = " << x << std::endl;

	return 0;
}

```

对于同学们来说，找到不同的平台测试代码似乎是非常困难的事情。同学们可以互相比较产生的结果，并分析猜测编译器是如何理解这一段代码的。

以下是老师与助教测试或查到的不同编译器的理解方式与结果，仅供参考。由于不同编译器版本问题，以同学们实际运行为准。

如果同学们有不同的编译器或运行结果，可以发给助教，一起完善这道题的结论。

| No | 结果 | 环境 |
|----|------|------|
| 1  | 一步完成计算 (x+1) * (++x) + (x++): res = 8 x = 3 <br> 两步计算 a) (x+1) * (++x): 6 x = 2 b) res = 8 x = 3 | GCC编译器(如Linux或OnlineGDB) <br> VS2022 |
| 2  | 一步完成计算 (x+1) * (++x) + (x++) : res = 6 x = 3 <br> 两步计算 a) (x+1) * (++x): 4 x = 2 b) res = 6 x = 3 | Clang MSVC <br> DevC++ (GCC 4.9.4 64bit Debug) |

这道题目给我们的启示是：由于未定义行为，表达式 (x+1)*(++x)+(x++)的计算结果<font color='red'>**不可预测**</font>。在实际编程中，应避免在同一个表达式中混合使用前置递增和后置递增操作符，以确保代码的可移植性和可读性。毕竟你并不知道你的甲方用的是什么编译器！




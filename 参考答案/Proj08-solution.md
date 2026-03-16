# Proj08 参考答案

## 题目 1

### 题目描述

采用 **C 风格字符串（字符数组）** 实现字符串排序程序。
程序从数据文件 `strdata.in` 中读取多组字符串数据，每组包含 3 个字符串。
要求按照如下规则对每组三个字符串进行**从小到大排序**：

1. **优先按字符串长度排序**：长度较短的字符串较小；
2. **长度相同时**，按照常规字符串字典序（ASCII 顺序）比较；
3. 不允许使用 `std::string`、`std::sort`、`std::swap` 等 STL 工具；
4. 必须使用 `<cstring>` 中提供的 C 字符串处理函数；
5. 将原始字符串和排序结果输出到屏幕，并将排序结果写入文件
   `StrSortRes_cstr.out`。


### 解题思路

1. **字符串存储方式**

   * 构建三个字符数组 `char str[MAXLEN]` ，分别存储三个字符串；
   * 每个字符串长度不超过 20，可适当预留空间。

2. **排序规则设计**

   * 先调用 `strlen()` 比较字符串长度；
   * 若长度不同，长度小的排在前；
   * 若长度相同，使用 `strcmp()` 进行字典序比较。

3. **排序方法**

   * 由于仅有 3 个字符串，采用**简单的两两比较 + 交换**即可；
   * 交换时借助临时字符数组，通过 `strcpy()` 实现。

4. **文件处理**

   * 先读取测试组数；
   * 每组读取 3 个字符串，排序后输出并写文件；
   * 程序应可自动处理多组测试数据。

### 参考代码

```cpp
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

const int MAXLEN = 25;

// 交换两个 C 风格字符串
void swapStr(char a[], char b[])
{
    char temp[MAXLEN];
    strcpy(temp, a);
    strcpy(a, b);
    strcpy(b, temp);
}

// 对三个字符串按规则从小到大排序
void sort(char str1[], char str2[], char str3[])
{
    // 比较 str1 和 str2
    if (strlen(str1) > strlen(str2) ||
       (strlen(str1) == strlen(str2) && strcmp(str1, str2) > 0))
    {
        swapStr(str1, str2);
    }

    // 比较 str2 和 str3
    if (strlen(str2) > strlen(str3) ||
       (strlen(str2) == strlen(str3) && strcmp(str2, str3) > 0))
    {
        swapStr(str2, str3);
    }

    // 再次比较 str1 和 str2，保证整体有序
    if (strlen(str1) > strlen(str2) ||
       (strlen(str1) == strlen(str2) && strcmp(str1, str2) > 0))
    {
        swapStr(str1, str2);
    }
}

int main()
{
    ifstream fin("strdata.in");
    ofstream fout("StrSortRes_cstr.out");

    if (!fin)
    {
        cout << "无法打开输入文件！" << endl;
        return 1;
    }

    int T;
    fin >> T;   // 测试组数

    for (int i = 0; i < T; i++)
    {
        char s1[MAXLEN], s2[MAXLEN], s3[MAXLEN];
        fin >> s1 >> s2 >> s3;

        cout << "原始字符串："
             << s1 << " " << s2 << " " << s3 << endl;

        sort(s1, s2, s3);

        cout << "排序结果："
             << s1 << " " << s2 << " " << s3 << endl << endl;

        fout << s1 << " " << s2 << " " << s3 << endl;
    }

    fin.close();
    fout.close();
    return 0;
}
```

### 输入输出示例
**输入文件 `strdata.in` 内容：**
```
4
Microsoft   VS   2026
C++   Programming    OOP
Beijin    Nanjin    Shanghai
789   123   456
```
**屏幕输出：**
```
原始字符串：Microsoft VS 2026
排序结果：VS 2026 Microsoft

原始字符串：C++ Programming OOP
排序结果：C++ OOP Programming

原始字符串：Beijin Nanjin Shanghai
排序结果：Beijin Nanjin Shanghai

原始字符串：789 123 456
排序结果：123 456 789
```

### 关键提醒与易错点说明

1. **必须使用 C 风格字符串**

   * 不允许使用 `std::string`，否则不符合实验要求；
   * 字符串操作统一使用 `strlen`、`strcmp`、`strcpy`。

2. **排序规则不要混淆**

   * 题目要求先按长度排序，再按字典序排序；
  
3. **注意读取文件的方法**

   * 应该使用 `ifstream` 和 `ofstream` 进行文件读写，有的同学读取文件的方法有误，导致输入顺序出现错误，并非每一行为一组字符串。需要注意。

## 题目 2

### 题目描述

为了保障网络信息安全，对由**大小写英文字母和数字**组成的明文字符串进行加密。
加密过程采用**两重加密机制**：

1. **第一步：凯撒密码加密（Caesar Cipher）**

   * 对明文字符逐一加密；
   * 字母在字母表中按密钥向后循环偏移；
   * 数字在 0–9 中按密钥向后循环偏移；
   * 大写字母仍为大写，小写字母仍为小写，数字仍为数字；
   * 密钥为一个整型数组，在加密过程中**循环使用**。

2. **第二步：ASCII 码转换加密**

   * 将第一步得到的中间密文字符转换为其 ASCII 码的十进制字符串；
   * 若不足三位，在高位补 `0`；
   * 所有字符的 ASCII 编码顺序拼接，形成最终密文。

要求：

* 使用**动态数组**存储最终加密结果；
* 自定义函数 `CaesarEncrypt` 和 `TransEncrypt`；
* 使用密钥数组 `{5, 9, 8, 4, 3, 2}`；
* 对明文 `"ABuio1987"` 进行加密，并输出：

  * 原始明文
  * 第一重加密结果
  * 第二重加密结果
* 在代码注释中说明：**动态数组大小如何确定**。

### 解题思路

1. **字符分类处理**

   * 大写字母：`'A' ~ 'Z'`，模 26 循环；
   * 小写字母：`'a' ~ 'z'`，模 26 循环；
   * 数字字符：`'0' ~ '9'`，模 10 循环。

2. **凯撒加密实现**

   * 对明文逐字符加密；
   * 当前字符使用 `key[i % key_len]` 作为密钥；
   * 加密结果存入中间字符数组（长度与明文一致）。

3. **ASCII 转换实现**

   * 每个字符最终转换为 **3 个十进制字符**；
   * 若明文长度为 `N`，最终密文长度为 `3N + 1`（含 `'\0'`）；
   * 因此可动态分配 `new char[3 * N + 1]`。

4. **内存管理**

   * 使用 `new[]` 分配动态数组；
   * 使用完毕后及时 `delete[]`，避免内存泄漏。

### 参考代码

```cpp
// 字符串明文两重加密及测试

#include<iostream>
#include<cstring>

using namespace std;

/**
 * @brief            实现凯撒密码加密算法
 * @param psourtext  待加密字符串
 * @param key        加密密钥
 * @param keynum     密钥个数
 * @param pdestext   密文字符串
**/
void CaesarEncrypt(char* pdestext, const char* psourtext, const int* key, int keynum)
{
	int len = strlen(psourtext);

	for (int i = 0; i < len; i++)
	{
		int k = key[i % keynum];
		char ch = psourtext[i];

		if (ch >= 'A' && ch <= 'Z')
		{
			pdestext[i] = (ch - 'A' + k) % 26 + 'A';
		}
		else if (ch >= 'a' && ch <= 'z')
		{
			pdestext[i] = (ch - 'a' + k) % 26 + 'a';
		}
		else if (ch >= '0' && ch <= '9')
		{
			pdestext[i] = (ch - '0' + k) % 10 + '0';
		}
		else
		{
			pdestext[i] = ch;
		}
	}
	pdestext[len] = '\0';
}

/**
 * @brief              实现ASCII码转换加密算法
 * @param psourtext    待加密字符串
 * @param pdestest     密文字符串
**/
void TransEncrypt(char* pdestext, const char* psourtext)
{
	int len = strlen(psourtext);
	int pos = 0;

	for (int i = 0; i < len; i++)
	{
		int ascii = (int)psourtext[i];
		pdestext[pos++] = ascii / 100 + '0';
		pdestext[pos++] = (ascii / 10) % 10 + '0';
		pdestext[pos++] = ascii % 10 + '0';
	}
	pdestext[pos] = '\0';
}

int main()
{	
	const int code[] = { 5, 9, 8, 4, 3, 2 };		// 凯撒加密密钥数组
	const char msg[] = "ABuio1987";				// 明文字符串

	// 第一重加密：凯撒密码
	char midCipher[50];
	CaesarEncrypt(midCipher, msg, code, 6);

	// 第二重加密：ASCII 转换（动态数组）
	int len = strlen(midCipher);
	char* finalCipher = new char[3 * len + 1];
	TransEncrypt(finalCipher, midCipher);

	cout << "明文字符串: " << msg << endl;
	cout << "凯撒加密结果: " << midCipher << endl;
	cout << "ASCII 加密结果: " << finalCipher << endl;

	delete[] finalCipher;
	return 0;
}

/*
简答题：两重加密的密文动态数组内存空间大小是如何确定的？
答：
中间密文字符串长度为 N，每个字符在 ASCII 转换后被替换为
3 位十进制数字字符，再加上字符串结束符 '\0'，
因此动态数组的大小应分配为 3 * N + 1。
*/
```

### 输出示例
```
明文字符串: ABuio1987
凯撒加密结果: FKcmr3475
ASCII 加密结果: 070075099109114051052055053
```

### 关键提醒与易错点

1. 本题要求使用c风格字符串，在开头必须包含 `<cstring>` 头文件。
2. 这道题有简答题，要求说明动态数组大小的确定方法，注意不要遗漏。
3. 应当避免使用字面常量97（‘a'），提高代码可读性，也可保证代码正确性。

## 题目 3

### 题目描述

钓鱼邮件是一种常见的网络安全威胁。
给定一组**关键词及其风险权重**，通过扫描电子邮件文本，统计每个关键词在邮件中出现的次数，并将其与对应权重相乘后累加，得到该邮件的**风险水平（Risk Value）**。

计算公式为：

$$
RiskValue = \sum_{i=0}^{n-1} (count_i \times weight_i)
$$

其中：

* `count_i` 为第 `i` 个关键词在邮件文本中出现的次数；
* `weight_i` 为对应关键词的风险权重。

### 解题思路

1. **关键词存储**

   * 使用结构体 `KeyWord` 存储关键词字符串及其风险权重；
   * 所有关键词信息通过数组传入函数。

2. **关键字检测方法**

   * 利用 C 标准字符串函数 `strstr()`；
   * 每次找到一个关键词后，将指针向后移动，继续查找，以实现**重复出现次数统计**。

3. **风险值计算**

   * 对每个关键词：

     * 统计出现次数；
     * 次数 × 权重，累加到总风险值。

4. **函数设计**

   * `ContentAnalysis` 负责：

     * 统计各关键词出现次数；
     * 返回邮件整体风险水平；
   * `main` 函数负责：

     * 调用分析函数；
     * 输出统计结果和风险值。

### 参考代码

```cpp
// 邮件风险水平预测

#include <iostream>
#include <cstring>
#include <iomanip>

using namespace std;

// 关键字风险
struct KeyWord
{
    char key[20];       // 关键词
    double weight;      // 风险权重     
};

/**
 * @brief          实现邮件风险水平评估算法
 * @param content  邮件文本字符串
 * @param keywords 关键字信息数组
 * @param count    邮件文本中关键字出现频次统计数组
 * @param size     关键字个数
 * @return         邮件风险水平
**/
double ContentAnalysis(const char* content, KeyWord keywords[], int* count, int size)
{
    double riskValue = 0.0;

    for (int i = 0; i < size; i++)
    {
        count[i] = 0;
        const char* p = content;

        while ((p = strstr(p, keywords[i].key)) != NULL)
        {
            count[i]++;
            p += strlen(keywords[i].key);   // 指针后移，避免重复计数
        }

        riskValue += count[i] * keywords[i].weight;
    }

    return riskValue;
}

int main() 
{
    // 关键字信息
    const int KEYWORDSNUM = 5;
    KeyWord keywords[KEYWORDSNUM] = { {"reset", 0.5},
                                      {"account", 1.5}, 
                                      {"login", 2.0}, 
                                      {"bank", 2.5}, 
                                      {"password", 3.0} };

    // 邮件信息
    const char text[] =
        "Subject: urgent! login to verify your bank account."
        "To: bob@example.com From : alice@example.com "
        "please verify your account by clicking the following link "
        "to login your bank."
        "http://phishing.com/bank/login";

    int count[KEYWORDSNUM] = { 0 };

    double risk = ContentAnalysis(text, keywords, count, KEYWORDSNUM);

    cout << "关键字统计结果：" << endl;
    for (int i = 0; i < KEYWORDSNUM; i++)
    {
        cout << setw(10) << keywords[i].key
             << " : " << count[i] << endl;
    }

    cout << fixed << setprecision(1);
    cout << "邮件风险水平 RiskValue = " << risk << endl;

    return 0;
}
```

### 输出示例

```text
关键字统计结果：
     reset : 0
   account : 2
     login : 3
      bank : 3
  password : 0
邮件风险水平 RiskValue = 16.5
```

### 关键提醒与易错点

1. 这道题和前一题都有代码的模板，应该采用模板中的函数定义和结构体定义。
2. 关键词的重复出现次数统计是本题的重点，必须使用循环查找的方法。
3. 这道题目比较简单，大部分同学都能做到。

## 简答题

### 问题 1：程序运行结果分析

```cpp
char fun(const char *s, int n)
{
    return *(s + n);
}
```

* `s` 是指向字符串首字符的指针；
* `*(s + n)` 表示访问字符串中**下标为 `n` 的字符**，即 `s[n]`。

逐次分析循环输出可得：

| i | strs[i]    | fun(strs[i], i) | 输出字符  |
| - | ---------- | --------------- | ----- |
| 0 | "Hearts"   | strs[0][0]      | `'H'` |
| 1 | "Diamonds" | strs[1][1]      | `'i'` |
| 2 | "Clubs"    | strs[2][2]      | `'u'` |
| 3 | "Spades"   | strs[3][3]      | `'d'` |

故程序最终输出结果为

```
H
i
u
d
```

### 问题 2：`strs` 定义的理解与 `const` 的作用

```cpp
const char *strs[num] = {"Hearts", "Diamonds", "Clubs", "Spades"};
```

* `strs` 是一个**指针数组**；
* 数组的每个元素类型为 `const char*`；
* 每个元素都指向一个**字符串常量**的首地址。

可以理解为：

```cpp
strs[0] --> "Hearts"
strs[1] --> "Diamonds"
strs[2] --> "Clubs"
strs[3] --> "Spades"
```

`strs` 数组元素与字符串的关系为：

* `strs[i]` 保存的是字符串第一个字符的地址；
* 并没有拷贝字符串内容；
* 多个指针可以指向不同的字符串常量；
* 访问字符时通过指针偏移完成，如 `*(strs[i] + j)`。

对于`const` 

```cpp
const char *p;
```

表示：

* **指针 `p` 指向的字符内容不可修改**；
* 但指针本身可以指向其它字符串。

例如：

```cpp
p = "Hello";   // 合法
p = "World";   // 合法
p[0] = 'h';    // 非法，编译错误
```

在本题中使用 `const` 的目的：

1. 防止对字符串常量内容进行修改；
2. 提高程序的安全性；
3. 符合字符串字面量“只读”的语义。

## 选做题

### 题目描述

在必做题第二题的基础上，使用 **`std::string`** 实现明文字符串的两重加密处理。
与必做题相比，选做题在功能和鲁棒性上提出了更高要求：

1. 明文为**多行文本**，由单词、空格、标点符号和换行符组成；
2. 凯撒密码密钥取值范围为 **\[-10, 10\]**，负数表示向前偏移；
3. **仅对英文字母和数字字符加密**，其它字符（空格、标点、换行等）：

   * 不进行加密；
   * 不消耗密钥；
4. 加密过程仍分两步：

   * 凯撒密码加密；
   * ASCII 码转换加密（补足 3 位）；
5. 原始明文从文件 `plaintext.in` 读入；
6. 加密结果写入 `ciphertext.out`，并在屏幕上显示；
7. 凯撒密钥数组为：

```cpp
const int key[] = { 5, 9, 8, -4, 3, 2 };
```

### 解题思路

1. **使用 `std::string` 管理字符串**

   * 自动扩展长度，避免手动内存管理；
   * 更安全，避免缓冲区溢出。

2. **逐字符凯撒加密**

   * 遍历字符串中的每一个字符；
   * 仅当字符是：

     * 大写字母
     * 小写字母
     * 数字
       时才执行凯撒偏移；
   * 空格、标点符号直接保留；
   * 只有发生加密时，密钥索引才递增。

3. **支持负密钥**

   * 偏移公式统一写为：

```cpp
(new_pos = (old_pos + key + range) % range)
```

* 避免负数取模错误。

4. **ASCII 转换加密**

   * 将凯撒加密后的字符逐个转换为 ASCII 十进制字符串；
   * 不足三位时在高位补 `0`；
   * 非字母数字字符同样转换为 ASCII 码。

5. **文件 I/O**

   * 使用 `getline()` 逐行读取明文；
   * 保留换行结构；
   * 加密后整体写入输出文件。

### 参考代码

```cpp
#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <iomanip>

using namespace std;

// 凯撒密码加密（std::string）
string CaesarEncrypt(const string& plain, const int key[], int keyLen)
{
    string result;
    int keyIndex = 0;

    for (char ch : plain)
    {
        if (isupper(ch))
        {
            int k = key[keyIndex % keyLen];
            char c = (ch - 'A' + k + 26) % 26 + 'A';
            result.push_back(c);
            keyIndex++;
        }
        else if (islower(ch))
        {
            int k = key[keyIndex % keyLen];
            char c = (ch - 'a' + k + 26) % 26 + 'a';
            result.push_back(c);
            keyIndex++;
        }
        else if (isdigit(ch))
        {
            int k = key[keyIndex % keyLen];
            char c = (ch - '0' + k + 10) % 10 + '0';
            result.push_back(c);
            keyIndex++;
        }
        else
        {
            // 非字母数字字符：不加密、不消耗密钥
            result.push_back(ch);
        }
    }
    return result;
}

// ASCII 转换加密
string TransEncrypt(const string& text)
{
    string result;
    for (char ch : text)
    {
        int ascii = static_cast<unsigned char>(ch);
        result += to_string(ascii / 100);
        result += to_string((ascii / 10) % 10);
        result += to_string(ascii % 10);
    }
    return result;
}

int main()
{
    const int key[] = { 5, 9, 8, -4, 3, 2 };
    const int keyLen = sizeof(key) / sizeof(key[0]);

    ifstream fin("plaintext.in");
    ofstream fout("ciphertext.out");

    if (!fin || !fout)
    {
        cout << "文件打开失败！" << endl;
        return 1;
    }

    string line, plaintext;
    while (getline(fin, line))
    {
        plaintext += line + '\n';
    }

    string midCipher = CaesarEncrypt(plaintext, key, keyLen);
    string finalCipher = TransEncrypt(midCipher);

    cout << "原始明文：" << endl << plaintext << endl;
    cout << "凯撒加密结果：" << endl << midCipher << endl;
    cout << "ASCII 加密结果：" << endl << finalCipher << endl;

    fout << finalCipher;

    fin.close();
    fout.close();
    return 0;
}
```

这道题目难度不大，但较为复杂，需要同学们认真分析题目要求，理清思路后再动手编程。这道题做的同学不多，学有余力的同学可以自行尝试一下。

# Quiz02 参考答案

## 个人所得税计算

### 题目分析

个人所得税采用累进税率制度，根据全年应纳税所得额的不同区间，适用不同的税率。题目要求实现两个功能：

​1. ​基本功能​​：根据输入的全年应纳税所得额计算应纳税额

​2. ​扩展功能​​：计算各个等级的速算扣除数

### 税率表分析
| 级数 | 全年应纳税所得额 | 税率(%) | 速算扣除数 |
|------|------------------|---------|------------|
| 1 | 不超过36,000元的部分 | 3 | 0 |
| 2 | 超过36,000元至144,000元的部分 | 10 | 2,520 |
| 3 | 超过144,000元至300,000元的部分 | 20 | 16,920 |
| 4 | 超过300,000元至420,000元的部分 | 25 | 31,920 |
| 5 | 超过420,000元至660,000元的部分 | 30 | 52,920 |
| 6 | 超过660,000元至960,000元的部分 | 35 | 85,920 |
| 7 | 超过960,000元的部分 | 45 | 181,920 |

年度工资薪金应纳税额 = 全年应纳税所得额 × 税率 - 速算扣除数

全年应纳税所得额 = 年总收入 – 60000 –其它准予扣除

### 参考代码

可以直接采用选择结构实现，下面给出if-else版本的代码，同学们可以补充switch版本。

```cpp
#include<iostream>
#include<iomanip>

int main() {
    double income;              // 年应纳税收入（元)
    std::cout << "年应纳税收入（元）:";
    std::cin >> income;

    double quickDeduction=0;    // 速算扣除数
    double rate = 0.03;         // 初始化为最低档税率
    if (income > 960000){
        quickDeduction = 181920;
        rate = 0.45;
    }
    else if (income > 660000) {
        quickDeduction = 85920;
        rate = 0.35;
    }
    else if (income > 420000) {
        quickDeduction = 52920;
        rate = 0.3;
    }
    else if (income > 300000) {
        quickDeduction = 31920;
        rate = 0.25;
    }
    else if (income > 144000) {
        quickDeduction = 16920;
        rate = 0.2;
    }
    else if (income > 36000) {
        quickDeduction = 2520;
        rate = 0.1;
    }

    double tax = income * rate - quickDeduction;

    std::cout << "年应纳税收入（元）:" << income << std::endl;
    std::cout << "税率:" << rate << std::endl;
    std::cout << "速算扣除数:" << quickDeduction << std::endl;
    std::cout << "应纳税款:" << tax << std::endl;

    return 0;
}
```


### 运行结果示例

```
年应纳税收入（元）:200000
年应纳税收入（元）:200000
税率:0.2
速算扣除数:16920
应纳税款:23080
```

### 程序改进

也可以使用数组和循环结构实现，这样代码会看起来更加简洁。

```cpp
#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    // 个人所得税税率表数据
    double income_limits[] = {0, 36000, 144000, 300000, 420000, 660000, 960000, 1e12};
    double tax_rates[] = {0.03, 0.10, 0.20, 0.25, 0.30, 0.35, 0.45};
    double quick_deductions[] = {0, 2520, 16920, 31920, 52920, 85920, 181920};
    int bracket_count = 7; // 税率档次数量
    
    double taxable_income;
    
    cout << "请输入全年应纳税所得额: ";
    cin >> taxable_income;
    
    // 计算个人所得税
    double tax_amount = 0;
    
    // 方法1: 使用速算扣除数
    int correct_bracket = -1;
    for (int i = bracket_count - 1; i >= 0; i--) {
        if (taxable_income >= income_limits[i]) {
            correct_bracket = i;
            tax_amount = taxable_income * tax_rates[i] - quick_deductions[i];
            break;
        }
    }
    
    // 方法2: 分级计算
    double tax_amount_check = 0;
    double remaining_income = taxable_income;
    
    for (int i = 0; i < bracket_count; i++) {
        if (remaining_income <= 0) break;
        
        double bracket_width = income_limits[i+1] - income_limits[i];
        double income_in_bracket;
        
        if (remaining_income > bracket_width) {
            income_in_bracket = bracket_width;
        } else {
            income_in_bracket = remaining_income;
        }
        
        tax_amount_check += income_in_bracket * tax_rates[i];
        remaining_income -= income_in_bracket;
    }

    // 输出计算结果
    cout << fixed << setprecision(2);
    cout << "\n计算结果:" << endl;
    cout << "全年应纳税所得额: " << taxable_income << " 元" << endl;
    cout << "应缴个人所得税(速算扣除法): " << tax_amount << " 元" << endl;
    cout << "应缴个人所得税(分级计算法): " << tax_amount_check << " 元" << endl;
    cout << "两种方法计算结果一致: " << (abs(tax_amount - tax_amount_check) < 0.01 ? "是" : "否") << endl;
}
```

### 选做部分

按照公式计算各个等级的速算扣除数即可。在计算完成后，可与表格中的数值进行对比，确保计算正确。

```cpp
#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    // 个人所得税税率表数据
    double income_limits[] = {0, 36000, 144000, 300000, 420000, 660000, 960000, 1e12};
    double tax_rates[] = {0.03, 0.10, 0.20, 0.25, 0.30, 0.35, 0.45};
    int bracket_count = 7; // 税率档次数量
    
    for (int i = 1; i < bracket_count; i++) {
        double full_progressive_tax = income_limits[i] * tax_rates[i];
        double excess_progressive_tax = 0;
        
        // 计算前i-1档的实际税额
        double temp_income = income_limits[i];
        for (int j = 0; j < i; j++) {
            double bracket_width = income_limits[j+1] - income_limits[j];
            double income_in_bracket;
            
            if (temp_income > bracket_width) {
                income_in_bracket = bracket_width;
            } else {
                income_in_bracket = temp_income;
            }
            
            excess_progressive_tax += income_in_bracket * tax_rates[j];
            temp_income -= income_in_bracket;
            if (temp_income <= 0) break;
        }
        
        double calculated_deduction = full_progressive_tax - excess_progressive_tax;
        cout << "第" << i+1 << "档速算扣除数 = " << income_limits[i] << " × " << tax_rates[i]*100 
             << "% - 前" << i << "档累计税额 = " << calculated_deduction << " 元" << endl;
    }
}
```

### 运行结果示例

```
第2档速算扣除数 = 36000 × 10% - 前1档累计税额 = 2520 元
第3档速算扣除数 = 144000 × 20% - 前2档累计税额 = 16920 元
第4档速算扣除数 = 300000 × 25% - 前3档累计税额 = 31920 元
第5档速算扣除数 = 420000 × 30% - 前4档累计税额 = 52920 元
第6档速算扣除数 = 660000 × 35% - 前5档累计税额 = 85920 元
第7档速算扣除数 = 960000 × 45% - 前6档累计税额 = 181920 元
```

### 选做部分程序改进

计算“速算扣除数”可以采用一个循环实现，即利用“空间换时间”。

```cpp
#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    // 个人所得税税率表数据
    double income_limits[] = {0, 36000, 144000, 300000, 420000, 660000, 960000, 1e12};
    double tax_rates[] = {0.03, 0.10, 0.20, 0.25, 0.30, 0.35, 0.45};
    int bracket_count = 7; // 税率档次数量
    double quick_deductions[7] = {0}; // 初始化所有速算扣除数为0

    for (int i = 1; i < bracket_count; i++) {
        double full_progressive_tax = income_limits[i] * tax_rates[i];
        double excess_progressive_tax = 0;
        
        // 计算前i-1档的实际税额
        double temp_income = income_limits[i];
        for (int j = 0; j < i; j++) {
            double bracket_width = income_limits[j+1] - income_limits[j];
            double income_in_bracket;
            
            if (temp_income > bracket_width) {
                income_in_bracket = bracket_width;
            } else {
                income_in_bracket = temp_income;
            }
            
            excess_progressive_tax += income_in_bracket * tax_rates[j];
            temp_income -= income_in_bracket;
            if (temp_income <= 0) break;
        }
        
        double calculated_deduction = full_progressive_tax - excess_progressive_tax;
        
        // 修改：将计算结果存储到数组中
        quick_deductions[i] = calculated_deduction;
        
        cout << "第" << i+1 << "档速算扣除数 = " << income_limits[i] << " × " << tax_rates[i]*100 
             << "% - 前" << i << "档累计税额 = " << calculated_deduction << " 元" << endl;
    }
    return 0;
}
```

这里我们使用了一个数组`quick_deductions`来存储每个档次的速算扣除数，增加了额外数组（7个double = 56字节），但避免了重复计算，提高了程序的效率。


### 总结

这道题只需要按照公式编写即可。

在程序编写的过程中，同学们可以考虑采用一些方法验证自己的计算是否正确，例如使用两种不同的方法计算个人所得税，并比较结果是否一致，或是在计算速算扣除数时与表格中的数值进行对比。

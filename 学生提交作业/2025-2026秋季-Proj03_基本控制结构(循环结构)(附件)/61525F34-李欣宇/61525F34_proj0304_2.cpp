#include <iostream>
#include <iomanip>
using namespace std;

// 其他方法的尝试：使用自定义分数类、加法运算符和左移运算符的重载实现分数的相加和输出(这里就先不分文件编写了-_-)

// 函数的声明(类中有调用)
unsigned long long getGreatestCommonFactor(unsigned long long num1, unsigned long long num2);

// 自定义分数类
class Fraction
{
	friend ostream& operator<<(ostream& cout, const Fraction& frac);
public:
	// 分数的无参构造函数
	Fraction() {
		this->numerator = 0;
		this->denominator = 1;
	}

	// 分数的有参构造函数
	Fraction(unsigned long long numerator, unsigned long long denominator)
	{
		this->numerator = numerator;
		if (denominator == 0) {
			cout << "分母定义有误" << endl;
			this->numerator = 0;
			this->denominator = 1;
		}
		else {
			this->denominator = denominator;
		}
	}

	// 成员函数实现加法运算符的重载
	Fraction operator+(const Fraction & frac)
	{
		Fraction sum;
		sum.denominator = this->denominator * frac.denominator / getGreatestCommonFactor(this->denominator, frac.denominator);
		sum.numerator = this->numerator * (sum.denominator / this->denominator) +
			frac.numerator * (sum.denominator / frac.denominator);

		return sum;
	}

	unsigned long long numerator;	// 分子
	unsigned long long denominator;	// 分母
};

// 全局函数实现插入运算符的重载
ostream& operator<<(ostream& cout, const Fraction & frac)
{
	cout << frac.numerator << "/" << frac.denominator;
	return cout;
}

// 获得两个数的最大公因数的函数
unsigned long long getGreatestCommonFactor(unsigned long long num1, unsigned long long num2) {
	while (num2 != 0) {
		unsigned long long temp = num2;
		num2 = num1 % num2;
		num1 = temp;
	}
	return num1;
}

int main()
{
	// 1. 定义循环次数为18
	const int num = 18;
	int stop_num = 0;

	// 2. 定义分数类对象相邻两项和前n项的和，用于判断是否溢出的前n-1项的和
	Fraction frac_n_1(1, 1);
	Fraction frac_n_2(0, 1);
	Fraction sum_n(0, 1);
	Fraction sum_n_1(0, 1);



	// 3. 实现项递增(相邻两项交替递增)、和递增，并输出
	for (int count = 1; count <= num; count++)
	{
		

		if (count % 2 == 1)
		{
			frac_n_2.numerator = frac_n_1.numerator + frac_n_1.denominator;
			frac_n_2.denominator = frac_n_1.numerator;
			sum_n_1.denominator = sum_n.denominator;
			sum_n_1.numerator = sum_n.numerator;
			sum_n = sum_n + frac_n_2;

			// 4.1 判断是否溢出
			if (sum_n_1.numerator > sum_n.numerator)
			{
				stop_num = count;
				break;
			}

			cout << setw(25) << sum_n;
		}
		else
		{
			frac_n_1.numerator = frac_n_2.numerator + frac_n_2.denominator;
			frac_n_1.denominator = frac_n_2.numerator;
			sum_n_1.denominator = sum_n.denominator;
			sum_n_1.numerator = sum_n.numerator;
			sum_n = sum_n + frac_n_1;

			// 4.2 判断是否溢出
			if (sum_n_1.numerator > sum_n.numerator)
			{
				stop_num = count;
				break;
			}

			cout << setw(25) << sum_n << endl;
		}

		
	}

	// 5. for循环因为溢出终止后开始输出***和开始溢出的项

	for (int count = stop_num; count <= num; count++)
	{
		cout << setw(25) << "*/*";

		if (count % 2 == 0)
		{
			cout << endl;
		}
	}

	cout << "从第" << stop_num << "项开始溢出" << endl;
}
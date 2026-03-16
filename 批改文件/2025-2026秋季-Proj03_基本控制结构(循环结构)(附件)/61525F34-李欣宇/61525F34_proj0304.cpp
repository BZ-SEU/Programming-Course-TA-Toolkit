#include <iostream>
#include <iomanip>
using namespace std;

// 获得两个数的最大公因数的函数(辗转相除法)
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
	// 1. 定义循环次数为18，定义终止次数用于记录溢出项
	const int num = 18;
	int stop_num = 0;

	// 2. 定义初始变量
	unsigned long long numerator = 2;		// 第n项分子
	unsigned long long denominator = 1;		// 第n项分母

	unsigned long long numerator_sum = 2;	// 前n项和的分子
	unsigned long long denominator_sum = 1;	// 前n项和的分母

	for (int count = 1; count <= num; count++)
	{
		// 3. 通过借助临时变量实现递推
		unsigned long long temp = numerator;
		numerator += denominator;
		denominator = temp;

		// 4. 输出当前求和结果
		//cout << setw(25) << numerator_sum << "/" << denominator_sum;
		cout << setw(25) << numerator_sum << "/" << denominator_sum << "---" << numerator_sum*1.0/ denominator_sum;

		if (count % 2 == 0)
		{
			cout << endl;
		}

		// 5. 递推求和
		// 1) 前n项和分母 = 前n-1项和分母 * 第n项分母 / (前n-1项和分母 与 第n项分母 的最大公因数)
		unsigned long long temp_sum = denominator_sum;
		denominator_sum = denominator * denominator_sum / getGreatestCommonFactor(denominator, denominator_sum);
		
		// 在分子中判断前后两项的关系，当出现后一项小于前一项时开始输出***
		// 2) 前n项和分子 = 前n-1项和分子 * (前n项和分母 / 前n-1项和分母) + 第n项分子 * (前n项和分母 / 第n项分母)
		unsigned long long temp_numerator = numerator_sum;
		numerator_sum = numerator_sum * (denominator_sum / temp_sum) + numerator * (denominator_sum / denominator);
		
		if (temp_numerator > numerator_sum)		//！ 溢出条件有误
		{
			stop_num = count + 1;
			break;
		}
	}

	// 6. for循环因为溢出终止后开始输出***和开始溢出的项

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
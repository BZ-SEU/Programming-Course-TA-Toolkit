/*1) 结果化简为最简分数；
  2) 每行输出2个结果
  3) 为避免产生计算过程中的溢出问题，应选择合适的数据类型表示整数
*/
//各项分子和分母的数符合斐波纳契数列的性质的分数数列
//对该数列：按行输出1~18项求和结果

#include<iostream>
using namespace std;
const int N = 18;

//自定义函数：求最大公因数
long long gcd(long long a, long long b)
{
	long long c = 1;
	while (c)
	{
		c = a % b;
		a = b, b = c;
	}
	return a;
}

int main()
{
	//对不起，我的变量用的乱糟糟 
	//变量说明：x2/x，用于递推表达式计算新一项，x1/x0,用于存储新一项的值，x4/x3,用于存储上一项的sum
	long long x0 = 1, x1 = 2, x2, x3, x4,x;
	cout << "数列前" << N << "项之和的计算结果为：" << endl;
	for (int i = 0; i < N; i++)
	{
		long long a, b;
		if (i == 0) {
			a = x1;
			b = x0;
		}
		//a,b,用于存储约分之前sum的分子、分母
		else {
			a = x4 * x0 + x1 * x3;
			b = x3 * x0;
		}
		//实现约分
		long long gcd0 = gcd(a, b);
		a /= gcd0;
		b /= gcd0;
		cout << a << "/" << b;
		//x4，x3,用于存储上一轮的sum的分子、分母
		x4 = a, x3 = b;

		//实现斐波那契数列递推 
		x2 = x0 + x1;
		x = x1;
		x1 = x2;
		x0 = x;
		if ((i + 1) % 2 == 0)
			cout << '\n';
		else
			cout << '\t';
	}
	cout << "注意：从第15项开始溢出"<<endl;
	return 0;
}

//各项分子和分母的数符合斐波纳契数列的性质的分数数列
//对该数列：按行输出1~18项求和结果

#include<iostream>
#include<iomanip>
using namespace std;
int main() 
{

	double x0 = 1, x1 = 1, x2, x, y, sum = 0;
	cout << "数列1~18项之和的计算结果为：" << endl;
	for (int i = 0; i < 18; i++) 
	{
		//递推求出斐波那契数列通项
		x2 = x0 + x1;
		x = x1;
		x1 = x2;
		x0 = x;
		//得到题目中的数列通项
		y = x1 / x0;
		//数列求和
		sum += y;
		cout << setw(12) << sum;
		//输出6个换行
		if ((i + 1) % 6 == 0)
			cout << '\n';
	}
	return 0;
}
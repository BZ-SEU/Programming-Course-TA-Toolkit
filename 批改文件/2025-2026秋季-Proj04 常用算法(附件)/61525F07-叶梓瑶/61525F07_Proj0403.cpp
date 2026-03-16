//解关于正整数 p q r s 的不定方程
#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
int main()
{
	double p, q, r, s;
	int count = 0;
	for (p = 2; p <= 4; p++)
		//for (q = p; q <= floor(3.0 / (1 - 1 / p)); q++)
		for (q = p; q <= 4; q++)
			//for (r = q; r <= floor(2.0 / (1 - 1 / p - 1 / q)); r++)
			for (r = q; r <= 14; r++)
			{
				double tmp = 1 - 1 / p - 1 / q - 1 / r;
				if (tmp > 1e-8) //检查分母，大于0时继续查找
				{
					s = 1 / tmp;
					if (fabs(s - round(s)) < 1e-8 && s >= r) //要满足 s为整数，且s>=r
					{
						count++;
						cout << "solution: " << "(" << p << ", " << q << ", ";
						cout << r << ", " << round(s) << ") " << endl;
					}
				}
			}
	cout << count << " integer solutions";
	return 0;
}
/*
1.枚举控制：提前计算了q，r，s的最大取值，以此放大了搜索空间；
但是我不明白为什么放大之前，即注释掉的两行代码（L11）（L13），无法得到运行结果
2.正确性：L17检查分母（分母大于0），L20检查s为>=r的整数
3.求解效率：三层循环中，查找范围尽可能缩小；以及精确（1e-8）的检查，避免了计算错误结果
*/
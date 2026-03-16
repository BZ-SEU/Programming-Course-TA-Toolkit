#include <iostream>
using namespace std;

// 递归法质因数分解的函数声明
void Primefactor(int n, int j);

int main()
{
	int arr[] = {1, 29, 78, 224, 323};
	for (int index = 0; index < sizeof(arr) / sizeof(arr[0]); index++)
	{
		cout << arr[index] << ": \t";
		Primefactor(arr[index], 2);
	}
}

// 递归法质因数分解的函数实现
void Primefactor(int n, int j)
{
	// 1) 如果 n 为 1，无法再分解，递归结束；
	if (n == 1)
	{
		cout << endl;
		return;
	}

	// 2)如果 n > 1，从整数 j 开始“试除”（j 从 2 开始）
	// a) 如果 n 能被 j 整除，就得到一个质因子 j，那么问题就转化成：对正整数 n/j，从 j 开始继续分解质因子的问题；
	if (n % j == 0)
	{
		cout << j << " ";
		Primefactor(n / j, j);
	}
	// b) 如果 n 不能被 j 整除，问题就转化成：对正整数 n，从 j + 1 开始继续质因子的问题；
	else
	{
		Primefactor(n, j + 1);
	}
}

/*
a) 不需要，因为从最小的质数2开始分解，当因子j为合数时，总有j的质因子j'在j之前经过分解，即递归后的数中不可能含有因子j

b) 
void Primefactor(int n, int j)
{
	// 1) 如果 n 为 1，无法再分解，递归结束；
	if (n == 1)
	{
		cout << endl;
		return;
	}

	// 2)如果 n > 1，从整数 j 开始“试除”（j 从 2 开始）
	// a) 如果 n 能被 j 整除，就得到一个质因子 j，那么问题就转化成：对正整数 n/j，从 j 开始继续分解质因子的问题；
	if (n % j == 0)
	{
		cout << j << " ";
--------if (n / j != 1) cout << "* ";------------新增
		Primefactor(n / j, j);
	}
	// b) 如果 n 不能被 j 整除，问题就转化成：对正整数 n，从 j + 1 开始继续质因子的问题；
	else
	{
		Primefactor(n, j + 1);
	}
}
*/
#include <iostream>
#include <fstream>
#include <cmath>
#include <iomanip>
using namespace std;

/*
1. 若一个素数的反序数仍为素数，则称它为可逆素数。要求：
1）求 1000 以内的所有可逆素数 (反序数：1234 的反序数为 4321)，并统计可逆素数的个数；
2）设计合适的格式，将处理结果输出在屏幕和文件，文件名为 res.txt 中。
*/

// 1. 构建将数逆转的函数
int reserveNum(int num)
{
	int reservenum = 0;

	// a. 计算所给数的位数
	int digits{ 1 }, temp{ num };
	while (temp / 10 != 0)
	{
		digits += 1;
		temp /= 10;
	}

	// b. 获得逆转数
	for (int count = digits - 1; count >= 0; count--)
	{
		int digit = num % 10;
		reservenum += digit * pow(10, count);
		num /= 10;
	}

	return reservenum;
}

// 2. 判断一个数是否为素数的函数
bool isPrime(int num)
{
	// a. 先判断特殊情况
	if (num == 1) {
		return false;
	}
	
	// b. 再判断一般情况
	for (int divide = 2; divide <= sqrt(num); divide++)
	{
		if (num % divide == 0)
		{
			return false;
		}
	}

	return true;
}

int main()
{
	// 3. 利用循环遍历 1 ~ 1000，将处理结果输出在屏幕和文件中

	// 初始化输出
	ofstream ofile("res.txt");
	int count = 0;	// 初始化计数
	for (int num = 1; num <= 1000; num++)
	{
		if (isPrime(num) && isPrime(reserveNum(num)))
		{
			count += 1;

			// 输出格式：每行4个
			cout << setw(10) << num;
			ofile << setw(10) << num;

			if (count != 0 && count % 4 == 0) {
				cout << endl;
				ofile << endl;
			}
		}
	}

	return 0;
}
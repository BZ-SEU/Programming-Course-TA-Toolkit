//求1000以内的所有可逆素数，并统计个数
#include<iostream>
#include<cmath>
#include<iomanip>
#include<fstream>
//自定义函数：判断是否为素数
int prime_num(double num) {
	int sqrt_num = sqrt(num);
	int flag = 1;
	for (int i = 2; i <= sqrt_num; i++)
	{
		if (num == 2 || num == 3)
			flag = 1;
		else
		{
			if ((int)num % 2 == 0 || (int)num % 3 == 0)
			{
				flag = 0;
				break;
			}
			if ((int)num % i != 0)
				continue;
			else
				flag = 0;
		}
	}
	return flag;//利用flag=1标记素数
}
//自定义函数：求反序数
int reverse_num(int num)
{
	int re = 0;
	while (num > 0)
	{
		re = re * 10 + num % 10;
		num /= 10;
	}
	return re;
}
int main()
{
	int re_j, count = 0;
	std::ofstream ofile("res.txt");
	std::cout << "1000以内的可逆素数有：" << '\n';
	ofile << "1000以内的可逆素数有：" << '\n';
	//找2~1000中的素数
	for (double j = 2; j < 1000; j++)
	{
		if (prime_num(j))
		{
			re_j = reverse_num((int)j);
			if (prime_num(re_j))
			{
				std::cout << std::setw(10) << j;
				ofile << std::setw(10) << j;
				count++;
				if (count % 5 == 0) 
				{	std::cout << '\n';
					ofile << '\n';
				}
					
			}
		}
	}
	std::cout << '\n' << "如上，1000以内有" << count << "个可逆素数";
	ofile << '\n' << "如上，1000以内有" << count << "个可逆素数";
	ofile.close();
	return 0;	
}
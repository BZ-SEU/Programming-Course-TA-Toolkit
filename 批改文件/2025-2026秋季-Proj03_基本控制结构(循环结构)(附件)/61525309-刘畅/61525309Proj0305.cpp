#include <iostream> 
int main()
{
	int n;
	std::cout << "Input n(n<50):";
	std::cin >> n;
	long long sum = 0;
	long long t = 1;
	std::cout << "sum = ";
	for (int i = 1; i <= n; ++i)
	{
		t = t * i;
		sum += t;
		if (i < n)
			std::cout << i << "!+"; // 输出格式修改了
		else
			std::cout << i << "!";
    }
	std::cout << " = " << sum << std::endl;
	return  0; // 代码正确性和效率问题没有修改，其问题正如你在word中提出的一样
}
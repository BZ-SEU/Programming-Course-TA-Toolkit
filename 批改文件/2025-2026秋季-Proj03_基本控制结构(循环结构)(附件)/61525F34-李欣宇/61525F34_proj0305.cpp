#include <iostream> 
int main()
{
	int n;
	std::cout << "Input n (0 < n < 13): ";
	std::cin >> n;

	// 修改1 判断输入数字是否合法
	if (n >= 13 || n <= 0)
	{
		std::cout << "The number you entered is out of range" << std::endl;
		return 1;
	}

	int sum = 0;
	int t = 1;

	std::cout << "sum = ";
	for (int i = 1; i <= n; ++i)
	{
		// 修改2 通过递推方法求阶乘
		t *= i;
		std::cout << i << "!";
		sum = sum + t;

		// 修改3 单独输出+避免多余输出
		if (i < n)
		{
			std::cout << " + " ;
		}
	}
	std::cout << " = " << sum << std::endl;
	return  0;
}
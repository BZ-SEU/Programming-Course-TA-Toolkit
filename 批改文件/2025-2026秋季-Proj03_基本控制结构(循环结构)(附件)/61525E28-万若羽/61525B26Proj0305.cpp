#include <iostream>
int main()
{
	int n;
	std::cout << "Input n(n<50):";
	std::cin >> n;
	unsigned long long sum = 0;
	std::cout << "sum = ";
	for (int i = 1; i <= n; ++i)
	{
		int t = 1;
		for (int j = 1; j <= i; ++j)		//!  存在效率问题
			t = t * j;
		std::cout << i << "! ";
		if (i < n)
			std::cout << "+";
		sum = sum + t;
	}
	std::cout << " = " << sum << std::endl;
	return 0;
}
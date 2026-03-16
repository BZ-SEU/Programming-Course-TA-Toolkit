#include <iostream>
int main()
{
	int n;
	std::cout << "Input n(n<50):";
	std::cin >> n;
	int sum = 0;		//!  数据类型不合适，如：n=49 ?
	int t = 1;
	std::cout << "sum = ";
	std::cout << 1 << "!";
	sum++;
	for (int i = 2; i <= n; ++i)
	{
		std::cout <<"+";
		t = t * i;
		std::cout << i << "!";

		sum = sum + t;
	}
	std::cout << " = " << sum << std::endl;
	return 0;
}
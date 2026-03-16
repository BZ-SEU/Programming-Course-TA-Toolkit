#include <iostream> 

int main()
{
	int n;
	std::cout << "Input n(n<50):";
	std::cin >> n;
	int sum = 0;		//! n<50, 注意溢出问题，设计合适的数组类型
	int t = 1;
	std::cout << "sum = ";
	for (int i = 1; i <= n; ++i)
	{
		t = t * i;
		if (i == n) {
			std::cout << i << "! ";
		}
		else {
			std::cout << i << "! + ";
		}
		sum = sum + t;
	}
	std::cout << " = " << sum << std::endl;
	return 0;
}

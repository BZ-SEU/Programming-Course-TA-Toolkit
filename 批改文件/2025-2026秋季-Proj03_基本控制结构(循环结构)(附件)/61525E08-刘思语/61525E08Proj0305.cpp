#include <iostream>

int main()
{
	int n;
	std::cout << "Input n(n<50):";
	std::cin >> n;
	int sum = 0, t = 1;		//!  数据类型不当
	std::cout << "sum = ";
	for (int i = 1; i <= n; ++i)
	{
		t *=i;
		sum+=t;
		std::cout << i << "!";
		if (i < n) {
			std::cout << "+";
		}
	}
	std::cout << " = " << sum << std::endl;
	return    0;
}
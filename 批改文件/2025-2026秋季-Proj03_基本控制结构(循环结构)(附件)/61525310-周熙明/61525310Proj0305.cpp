#include <iostream> 
int main()
{
	int n, i, k;
	std::cout << "Input n(n<50):";
	std::cin >> n;
	while (n <= 0 || n >= 50) {
		std::cout << "Error! Please input n(n<50):";
		std::cin >> n;
	}
		double sum = 0, t = 1; // 如你所说n>12就会溢出，能不能用更好的数据类型？
		std::cout << "sum = 1! ";
		for (int i = 1; i <= n - 1; ++i)
		{
			t = t * i;
			sum = sum + t;
			std::cout << "+" << i + 1 << "! ";
		}
		t = t * n;
		sum = sum + t;
		std::cout << "= " << sum << std::endl;
		return  0;
}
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
		if (i == n) {
			std::cout << i << "!";
		}
		else
			std::cout << i << "! + ";
		sum = sum + t;
	}
	std::cout << " = " << sum << std::endl;
	return  0;
}
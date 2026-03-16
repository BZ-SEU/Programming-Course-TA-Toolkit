#include <iostream> 

int main()
{
	int n;
	std::cout << "Input n(n<50):";
	std::cin >> n;
	int sum = 0;		//? 类型问题
	int t = 1;
	int i;
	std::cout << "sum = ";
	for (i = 1; i <= n; ++i)
	{
		/*t = 1;
		int j{ 1 };
		for (j = 1; j <= i; ++j)
			t = t * j;
			sum = sum + t;
			std::cout << i << "!  ";
			if (j == n+1) {
				continue;
			}
			std::cout << "+";*/

		t = t * i;
		sum += t;
		std::cout << i << "!  ";
		if (i == n ) {
			continue;
		}
		std::cout << "+";
	}
	std::cout << " = " << sum << std::endl;  
	return 0;
}
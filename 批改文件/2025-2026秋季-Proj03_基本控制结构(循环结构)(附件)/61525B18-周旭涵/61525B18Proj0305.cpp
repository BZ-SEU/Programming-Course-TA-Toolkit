#include <iostream> 
using namespace std;

int main()
{
	int n;
	std::cout << "Input n(n<50):";
	std::cin >> n;
	unsigned long long sum = 0;
	int t = 1;
	std::cout << "sum = ";
	for (int i = 1; i <= n; ++i)
	{
		t = t * i;
		sum = sum + t;
		if (i < n)
		{
			std::cout << i << "£¡+";
		}
		else
		{
			std::cout << i<<"!";
		}
	
	}
	std::cout << " = " << sum << std::endl;
	return 0;
}

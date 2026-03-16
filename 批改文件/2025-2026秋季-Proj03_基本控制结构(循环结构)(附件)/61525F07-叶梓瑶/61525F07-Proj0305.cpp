#include <iostream> 
int main()
{
	int n;
	std::cout << "Input n(n<50):";
	std::cin >> n;
	int sum = 0;		//! 数据类型
	int t = 1;
	std::cout << "sum = ";
	for (int i = 1; i <= n; ++i)
	{
		t = 1;
		for (int j = 2; j <= i; ++j)//删去运算1*1		//! 采用递推，减少循环，提高效率
			t = t * j;
		std::cout << i << "! + ";
		sum = sum + t;
	}
	std::cout << '\b'<< '\b';  //两次输出退格，删去多余的空格和+
	std::cout << " = " << sum << std::endl;
	return  0;
}
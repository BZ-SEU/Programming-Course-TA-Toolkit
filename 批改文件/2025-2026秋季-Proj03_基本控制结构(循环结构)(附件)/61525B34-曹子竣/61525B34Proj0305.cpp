#include <iostream>
int main()
{
    int n;
    std::cout << "注意，n为正整数," << "Input n(n<50) :";
    std::cin >> n;
    int sum = 0;
    int t = 1;
    std::cout << "sum = " << "1!";
    for (int i = 2; i <= n; ++i)
    {
        t = 1;
        for (int j = 1; j <= i; ++j)
            t = t * j;
        std::cout << "+" << i << "!";
        sum = sum + t;
    }
    if (n == 1) 
    std::cout << " = " << "1" << std::endl;
    else
        std::cout << " = " << sum << std::endl;
    return 0;
}
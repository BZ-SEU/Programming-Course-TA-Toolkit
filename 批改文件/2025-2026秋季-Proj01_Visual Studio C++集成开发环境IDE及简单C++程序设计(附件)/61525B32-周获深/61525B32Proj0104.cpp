#include <iostream>
using namespace std;
double r, a, v, m; // 这个定义在main()里面比较好
#define pi 3.14 // 这个写的不错
int main()
{
    int a, b;
    cout << "Input x,y:" << endl;
    cin >> a >> b;
    if (a > b)
        cout << "The second integer is smaller, with a value of " << b;
    else
        cout << "The first integer is smaller, with a value of " << a;
    return 0;
}
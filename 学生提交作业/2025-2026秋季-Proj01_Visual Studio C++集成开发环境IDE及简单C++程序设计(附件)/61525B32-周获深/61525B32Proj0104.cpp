#include <iostream>
using namespace std;
double r, a, v, m;
#define pi 3.14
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
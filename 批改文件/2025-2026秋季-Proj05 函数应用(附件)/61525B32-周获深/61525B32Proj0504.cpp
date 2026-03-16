#include <iostream>
using namespace std;
void PrimeFactor(int n, int j)
{
    if (n == 1)
        return;
    if (j * j > n)
    {
        cout << n << " ";
        return;
    }
    if (n % j == 0)
    {
        cout << j << " ";
        PrimeFactor(n / j, j);
    }
    else
    {
        PrimeFactor(n, j + 1);
    }
}

int main()
{
    int arr[] = {1, 29, 78, 224, 323};
    for (int i = 0; i < 5; i++)
    {
        cout << arr[i] << ": ";
        if (arr[i] == 1)
            cout << endl;
        else
            PrimeFactor(arr[i], 2), cout << endl;
    }
}
// 不用，除了一，没有质因子的就是素数
// 如果除完此数后的数不比这个数小，就打印出“*”号，反之就不用（或者看除完的数是不是1）

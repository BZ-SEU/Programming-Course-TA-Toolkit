#include<iostream>
using namespace std;
void Primefactor(int n, int j)
{
	if (n > 1)
	{
		if (n % j == 0)
		{
			cout << j<<"   ";
			Primefactor(n / j, j);
		}
		else
			Primefactor(n, j + 1);
	}
	if (n == 1)
		return;
}
int main()
{
	int arr[5] = { 1,29,78,224,323 };
	for(int i=0;i<=4;i++)
	{
		if (arr[i] <= 0)
			cout << "    " << endl;
		else if (arr[i] == 1)
			cout << arr[i]<<":   没有因子" << endl;
		else 
		{
			cout << arr[i] << ":   ";
			Primefactor(arr[i], 2);
			cout << endl;
		}
	}
	return 0;
}
//不需要判断是否为素数，输出的j是大于等于二且不断曾大的数，当其增加到一个因子时就会被输出，并且n就会被除以这个数，不会输出一个以之前输出数为因子的数，故输出的全是素数；
/*修改可以如下
void Primefactor(int n, int j)
{
	if (n > 1)
	{
		if (n % j == 0 && n != j)
		{
			cout << j << "*";
			Primefactor(n / j, j);
		}
		else if (n % j != 0) {
			Primefactor(n, j + 1);
		else
			cout << j;
	}
	if (n == 1)
		return;
}
*/

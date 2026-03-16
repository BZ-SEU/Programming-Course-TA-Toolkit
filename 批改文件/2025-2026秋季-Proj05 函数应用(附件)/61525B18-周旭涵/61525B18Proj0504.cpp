#include<iostream>
using namespace std;
void Primefactor(int n, int j)
{
	if (n == 1)
	{

	}
	else if (n > 1)
	{
		if (n % j == 0)
		{
			cout << j<<'\t';
			Primefactor(n / j, j);
		}
		else
		{
			if (j + 1 <= n)
			{
				Primefactor(n, j + 1);
			}
			else
			{

			}
		}
	}
}

int main()
{
	int arr[5] = { 1, 29, 78, 224, 323 };
	for (int i = 0; i < 5; i++)
	{
		cout <<arr[i] << ':' << '\t';
		Primefactor(arr[i], 2);
		cout << endl;
	}


	system("pause");
	return 0;
}

//不需要。因为从小到大寻找因子所找到的因子必定是质因子。

//在line13处增添一处判断，若j<n，则写cout<<j<<'*';。若j=n，则写cout<<j;
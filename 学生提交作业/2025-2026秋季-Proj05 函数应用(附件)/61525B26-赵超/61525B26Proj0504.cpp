#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

void Primefactor(int n, int j)
{
		if (n % j == 0 && n > 1)
		{
			cout << j << '\t';
			int _j = j;
			n = n / _j;
			Primefactor(n, j);
		}
		
		else if(n>1)
			Primefactor(n, j+1);
}

int main()
{
	int arr[] = { 1,29,78,224,323 };
	for (int num = 0; num <= 4; num++)
	{
		cout << arr[num] << ":\t";
		Primefactor(arr[num], 2);
		cout << endl;
	}
}
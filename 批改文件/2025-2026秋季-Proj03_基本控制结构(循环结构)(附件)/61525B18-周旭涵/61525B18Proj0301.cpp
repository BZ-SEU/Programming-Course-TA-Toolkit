#include<iostream>
#include<iomanip>
using namespace std;
int main()
{
	int a = 2;
	int b = 1;
	int temp=0;
	double x = 0;
	for (int i = 1; i <= 18; i++)
	{
		x = x+1.0*a / b ;
		temp = b;
		b = a;
		a = temp + a;
		cout <<setw(10)<< x<<setw(10);
		if (i % 6 == 0)
		{
			cout << '\n';
		}
	}


	system("pause");
	return 0;
}
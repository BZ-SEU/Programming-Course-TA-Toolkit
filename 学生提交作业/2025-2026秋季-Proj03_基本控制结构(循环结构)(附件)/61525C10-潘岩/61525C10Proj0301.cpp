#include<iostream>
using namespace std;
int main()
{
	double s=0;
	int a[25];
	a[1] = 1;
	a[2] = 2;
	for (int i = 1; i <= 18; i++)
	{
		s += a[i + 1] * 1.0 / a[i];
		a[i + 2] = a[i] + a[i + 1];
		cout << s << " ";
		if (i % 6 == 0) cout << endl;
	}
	return 0;
}
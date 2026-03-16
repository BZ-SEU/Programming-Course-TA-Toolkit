#include<iostream>
using namespace std;
int main()
{
	double a1=1,a2=1,b1=1,b2=2,x,y,sum=0;
	int i;
	for (i = 1;i <= 18;i++) {
		if (i % 6== 0)
			cout << '\n';
		sum += (b2 / a2);
		cout << sum << '\t';
		x = a2;
		a2 = a2 + a1;
		a1 = x;
		y = b2;
		b2 = b2 + b1;
		b1 = y;
	}
	return 0;
}
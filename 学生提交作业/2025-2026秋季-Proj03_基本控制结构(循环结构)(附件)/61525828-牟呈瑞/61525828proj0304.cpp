#include<iostream>
using namespace std;
int main()
{
	uint64_t a1 = 1, a2 = 2, b1 = 1, b2 = 1, i, x, y,asum=2,bsum=1;
	for (i = 1;i <= 18;i++)
	{
		cout << asum << "/" << bsum << " ";
		x = a2; y = b2;
		a2 = a1 + a2;
		b2 = b1 + b2;
		a1 = x; b1 = y;
		asum = asum * b2 + a2 * bsum; bsum = bsum * b2;
		if (i % 2 == 0)
			cout << '\n';
		uint64_t max, a = asum, b = bsum, c;
		for (;;)
		{
			if (a % b == 0)
			{
				max = b;break;
			}
			else {
				c = b;b = a % b;a = c;
			}
		}
		asum = asum / max; bsum = bsum / max;
	}
}
#include<iostream>
using namespace std;
int main()
{
	int p = 2, q = 0, r = 0, counter = 0;double s;
	for(;p <= 4;p++)
	{
		for (q = p;q <= 3.0 / (1 - 1.0 / p);q++)
		{
			for (r = q;r <= 2.0 / (1 - 1.0 / p - 1.0 / q);r++)
			{
				s= 1.0 / (1 - 1.0 / p - 1.0 / q - 1.0 / r);
				if (s>=r)
				{
					cout << "(" << p << "," << q << "," << r << "," << s << ")" << '\t';
					counter++;
				}
			}
		}
	}
	cout << counter;
	return 0;
}
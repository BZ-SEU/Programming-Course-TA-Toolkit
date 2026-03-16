#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
	double x0 = 0, x1 = 1, x2, y0 = 1, y1 = 1, y2, result, sum = 0;
	int i;
	for (i = 1; i <= 18; i++)
	{
		x2 = x0 + x1;
		y2 = y0 + y1;
		result = y2 / x2;
		sum = sum + result;
		cout << setw(12) << sum;
		if (i % 6 == 0)
			cout << '\n';
		x0 = x1;
		x1 = x2;
		y0 = y1;
		y1 = y2;
	}
}
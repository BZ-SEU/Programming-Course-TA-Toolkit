#include <iostream> 
using namespace std;

int main()
{
	int n;
	cout << "Input n(n<50):";
	cin >> n;
	unsigned long long sum = 0;
	int t = 1;
	cout << "sum = ";
	for (int i = 1; i <= n; ++i)
	{
		t = 1;
		for (int j = 1; j <= i; ++j)
			t = t * j;
		if (i < n) 
			cout << i << "! + ";
		else {
			if (i = n)
				cout << i << "!";
			else
				break;
		}
		sum = sum + t;
	}
	cout << " = " << sum << endl;

	return  0;
}
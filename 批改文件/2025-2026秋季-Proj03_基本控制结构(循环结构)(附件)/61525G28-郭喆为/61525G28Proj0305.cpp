#include<iostream>
using namespace std;
int main() {
	int n;
	int sum = 0;
	cout << "Input n(n<50):";
	cin >> n;
	if (n < 0) {
		cout << "负数无阶乘，结果不存在" << endl;
	}
	else
	{
		if (n == 0) { cout << "sum=0!=1" << endl; }
		else
		{
			if (n >= 50) { cout << "n不在要求范围内" << endl; }
			else
			{
				int t = 1;
				cout << "sum=";
				for (int i = 1; i <= n; ++i)
				{
					if (i != n)
					{
						t = t * i;
						cout << i << "!+";
						sum = sum + t;
					}

					else
					{
						t = t * i;
						cout << i << "!";
						sum = sum + t;
					}
				}cout << "=" << sum << endl;
			}
		}

	}


	return 0;
}
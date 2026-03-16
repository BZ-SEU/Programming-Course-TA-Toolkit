#include<iostream>
#include<iomanip>
using namespace std;
int main()
{
	cout << "请开始输入整数" << endl;
	int k = 0;
	int sum = 0;
	int small1 = 0;
	int small2 = 0;

	for (int i = 0;; i++)
	{
		cin >> k;
		cout << "Enter an integer <=0,use 1 to stop: " << k << endl;
		if (k <= 0)
		{
			sum += 1;
			if (k < small1 && i == 0)
			{
				small1 = k;
			}
			else if (k < small1)
			{
				small2 = small1;
				small1 = k;
			}
		}
		else if (k == 1)
		{
			if (sum != 0)
			{
				cout << sum << " non - positive numbers were entered" << endl;
				cout << "The smallest number is " << small1 << endl;
				if (small2 != 0)
				{
					cout << "The second smallest number is " << small2 << endl;
				}
				break;
			}
			else if(sum == 0)
			{
				cout << "No non-positive numbers were entered" << endl;
				break;
			}
		}
	}
}


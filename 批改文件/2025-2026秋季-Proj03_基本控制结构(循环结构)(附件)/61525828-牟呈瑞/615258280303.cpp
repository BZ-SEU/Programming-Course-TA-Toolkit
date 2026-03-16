#include<iostream>
using namespace std;
int main()
{
	int number, i = 0, min = 0, smin = 0;
	cout << "Enter a integer<=0,use 1 to stop:";
	while (cin >> number)
	{
		if (number == 1)
			break;
		cout << "Enter a integer<=0,use 1 to stop:";
		if (number <= 0)
			i++;
		if (number <= min)
		{
			smin = min;
			min = number;
		}
	}
	if (i == 0)
		cout << "No non-positive numbers were entered.";
	if (i == 1)
		cout << i << " non - positive numbers was entered." << '\n' << "The smallest number is " << min;
	if (i > 1)
	{
		if (i % 2 == 0)
			cout << i << " non - positive numbers were entered." << '\n' << "The smallest number is " << min <<'\n' << "The second smallest number is" << smin;
		if(i%2==1)
			cout<< i << " non - positive numbers was entered." << '\n' << "The smallest number is " << min <<'\n' << "The second smallest number is" << smin;
	}
	return 0;
}
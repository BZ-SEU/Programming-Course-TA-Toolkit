//输入正数就不会了^-^
//其实是差不多的，从已有的代码改改就行了
#include <iostream>
using namespace std;

int main()
{
	int a, fm = 2, sm = 2, i = 0;//fm:第一小，sm:第二小
	cout << "enter an integer<=0,use 1 to stop:";
	cin >> a;
	if (a == 1)
		cout << "No non-positive numbers were entered";
	else if(a<0)
	{
		i++;
		fm = a;
		do
		{
			cout << "enter an integer<=0,use 1 to stop:";
			cin >> a;
			if (a > 0&&a!=1)
				continue;
			else if (a < fm)
			{
				sm = fm;
				fm = a;
			}
			else if (a == 1)
				break;
			else if(a<sm)
				sm = a;
			i++;
		} while (a <= 0);
	}
	if (i == 1)
		cout << "1 non-positive number was entered" << endl << "the smallest number is" << fm;
	else if (i >= 2)
	{
		if (sm != fm)
			cout << i << "non - positive numbers were entered" << endl << "the smallest number is" << fm << endl << "the second smallest number is" << sm;
		else
			cout << i << "non - positive numbers were entered" << endl << "the smallest number is" << fm << endl;
	}
}
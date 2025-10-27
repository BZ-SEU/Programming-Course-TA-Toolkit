#include<iostream>
#include<cstdlib>
#include<cstring>
using namespace std;
int main()
{
	int seed,cardnum;
	cout << "Enter a random seed";
	cin >> seed;
	srand(seed);
	cardnum = rand() % 52;
	cout <<"Card"<<" "<< cardnum << endl;
	if (cardnum % 13 == 0)
	{
		cout << "Ace" << " ";
	}
	else
		if (cardnum % 13 == 10)
		{
			cout << "Jack" << " ";
		}
		else
			if (cardnum % 13 == 11)
			{
				cout << "Queen" << " ";
			}
			else
				if (cardnum % 13 == 12)
				{
					cout << "King" << " ";
				}
				else
					cout << (cardnum %13+ 1) << " ";
	cout << "of" << " ";
	if (cardnum / 13 == 0)
		cout << "Heart";
	else
		if (cardnum / 13 == 1)
			cout << "Clud";
		else
			if (cardnum / 13 == 2)
				cout << "Diamond";
			else
				cout << "Spade";
	return 0;
}
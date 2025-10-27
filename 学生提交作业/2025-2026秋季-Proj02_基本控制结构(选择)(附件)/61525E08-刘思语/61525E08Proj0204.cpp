#include<iostream>
#include<cstdlib>
using namespace std;
int main()
{
	int seed=0, cardname=0;
	cout << "Enter a random seed:";
	cin >> seed;
	srand(seed);
	cardname = rand() % 52;
	int  b = 0, c = 0, l = 0;
	cout << "Card:" << cardname<< endl;
    if (cardname>=1&&cardname <= 9)
	{
		c = cardname + 1;
		cout << c << " of " << (b == 0 ? "Heart" : b == 1 ? "Club" : b == 2 ? "Diamond" : "Spade") << endl;
	}
	else
	{
		b = cardname / 13;
		l = cardname% 13;
		switch (l) {
		case(0):cout << "Ace of " << (b==0?"Heart":b==1?"Club":b==2?"Diamond":"Spade"); break;
		case(10):cout << "Jack of " <<(b==0?"Heart":b==1?"Club":b==2?"Diamond":"Spade"); break;
		case(11):cout << "Queen of " << (b ==0?"Heart":b==1?"Club":b==2?"Diamond":"Spade"); break;
		case(12):cout << "King of " << (b==0?"Heart":b==1?"Club":b==2?"Diamond":"Spade"); break;
		}
	}
	return 0;
}
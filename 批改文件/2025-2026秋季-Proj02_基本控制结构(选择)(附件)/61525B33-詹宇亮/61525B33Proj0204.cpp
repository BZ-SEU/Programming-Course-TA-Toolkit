#include<iostream>
#include<cstdlib>
#include<string>
using namespace std;
int main()
{
	int seed, cardnum;
	//通过随机数发生器，产生cardnum
	cout << "Enter a random seed:";
	cin >> seed;
	srand(seed);
	cardnum = rand() % 52;
	//生成牌的花色
	string s;
	if (cardnum >= 0 and cardnum <= 12)
		s = "Heart";
	else if (cardnum >= 13 and cardnum <= 25)
		s = "Club";
	else if (cardnum >= 26 and cardnum <= 38)
		s = "Diamond";
	else
		s = "Spade";
	//生成牌的数字
	string r;
	int num = cardnum % 13;
	if (num >= 1 and num <= 9)
		r = to_string(num + 1);
	switch (num)
	{
	case 0:
		r = "Ace";
		break;
	case 10:
		r = "Jack";
		break;
	case 11:
		r = "Queen";
		break;
	case 12:
		r = "King";
		break;
	}
	cout << "Card:" << cardnum << endl;
	cout << r << " of " << s << endl;
	return 0;
}
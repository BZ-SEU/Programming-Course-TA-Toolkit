#include<iostream>
#include<cstdlib>
using namespace std;
int main() {
	int seed, cardnum, colournum;
	cout << "enter a random seed:";
	cin >> seed;
	srand(seed);
	cardnum = rand() % 13;
	colournum = rand() % 4;
	const string arr1[13] = { "ACE","2","3","4","5","6","7","8","9","10","JACK","QUEEN","KING" };
	const string arr2[4] = { "HERT","CLUB","DIAMOND","SPADE" };
	cout << "若随机数是" << 13 * (colournum - 1) + cardnum << "(seed为" << seed << ")" << endl;
	cout << "card:" << 13 * (colournum - 1) + cardnum << endl;
	cout << arr1[cardnum - 1] << "of" << arr2[colournum - 1];
	return 0;
}
#include<iostream> 
#include <cstdlib> 
#include<cstring>
using namespace std;
int main() {
	int seed, cardnum;
	cout << "Enter a random seed: ";
	cin >> seed;
	srand(seed);
	cardnum = rand() % 52;
	cout << "Card: " << cardnum << endl;
	string cancanneedhuase;
	if (cardnum <= 12)        cancanneedhuase = "Heart";
	else if (cardnum <= 25)   cancanneedhuase = "Club";
	else if (cardnum <= 38)   cancanneedhuase = "Diamond";
	else                      cancanneedhuase = "Spade";

	int shu = cardnum % 13;
	string dianshu;
	bool fl = true;
	if (shu == 0)       dianshu = "Ace";
	else if (shu <= 9)  fl = false;
	else if (shu == 10) dianshu = "Jack";
	else if (shu == 11)dianshu = "Queen";
	else dianshu = "King";

	if (fl)
		cout << dianshu << " of " << cancanneedhuase << endl;
	else cout << shu + 1 << " of " << cancanneedhuase << endl;

	return 0;
}

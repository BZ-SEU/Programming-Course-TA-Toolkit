#include<iostream>
#include<cstdlib>
using namespace std;
int main() {
	int seed, cardnum;
	cout << "Enter a random seed:";
	cin >> seed;
	srand(seed);
	cardnum = rand() % 52;
	cout << "Card:" << cardnum << endl;
	string color;
	if (cardnum >= 0 && cardnum < 13) {
		color = "Heart";
	}
	else if (cardnum >= 13 && cardnum < 26) {
		color = "Club";
	}
	else if (cardnum >= 26 && cardnum < 39) {
		color = "Diamond";
	}
	else {
		color = "Spade";
	}
	int ranknum = cardnum % 13;
	string rank[] = { "Ace","2","3","4","5","6","7","8","9","10","Jack","Queen","King" };
	int rank1 = cardnum % 13;
	cout << rank[rank1] << " of " << color;








}


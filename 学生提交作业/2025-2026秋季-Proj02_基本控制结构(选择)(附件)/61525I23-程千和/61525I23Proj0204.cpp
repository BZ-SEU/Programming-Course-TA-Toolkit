#include<iostream> 
#include <cstdlib> 
#include <string>
using namespace std;
int main() {
	int seed, cardnum;
	cout << "Enter a random seed: ";
	cin >> seed;
	srand(seed);
	cardnum = rand() % 52;
	int RankNum = cardnum % 13;
	string Suit;
	string Rank;
	if (cardnum <= 12) {
		Suit = "Heart";
	}
	else if (cardnum <= 25) {
		Suit = "Club";
	}
	else if (cardnum <= 38) {
		Suit = "Diamond";
	}
	else if (cardnum <= 51) {
		Suit = "Spade";
	}
	else {
		cout << "Cardnum is out of expect.";
	}
	if (RankNum == 0){
		Rank = "Ace";
	}
	else if (RankNum <=9) {
		Rank = to_string(RankNum);
	}
	else if (RankNum == 10) {
		Rank = "Jack";
	}
	else if (RankNum == 11) {
		Rank = "Queen";
	}
	else if (RankNum == 12) {
		Rank = "King";
	}
	cout << "Card:" << cardnum<<endl;
	cout << Rank << " of " << Suit;
}
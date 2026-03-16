#include<iostream>
#include<cstdlib>
#include<string>
using namespace std;

string F(int num1) {
	if (0 <= num1 && num1 <= 12) {
		return "Heart";
	}
	else if (13 <= num1 && num1 <= 25) {
		return"Club";
	}
	else if (26 <= num1 && num1 <= 38) {
		return"Diamond";
	}
	else {
		return"Spade";
	}

}
string G(int num2) {
	if (num2 % 13 == 0) {
		return"Ace";
	}
	else if (num2 == 12 || num2 == 25 || num2 == 38 || num2 == 51) {
		return"King";
	}
	else if (num2 == 11 || num2 == 24 || num2 == 37 || num2 == 50) {
		return"Queeen";
	}
	else if (num2 == 10 || num2 == 23 || num2 == 36 || num2 == 49) {
		return"Jack";
	}
	else {
		return to_string(num2 %13 + 1);
	}
}
// 这边定义了函数，非常好。但是可以尝试给函数取一些比较有意义的名字，比如getSuit和getRank，这样代码的可读性会更好一些。

int main() {
	int seed, cardnum;

	cout << "Enter a random seed:";
	cin >> seed;
	srand(seed);
	cardnum = rand() % 52;

	cout << "Card: " << cardnum << endl;
	cout << "" << G(cardnum);
	cout << " of " << F(cardnum)<<endl;

	return 0;
	
}
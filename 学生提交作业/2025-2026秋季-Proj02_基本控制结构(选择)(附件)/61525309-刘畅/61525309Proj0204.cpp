#include<iostream> 
#include <cstdlib> 
#include<string>
using namespace std;
int main() {
	int seed, cardnum;
	//通过随机数发生器，产生cardnum 
	cout << "Enter a random seed: ";
	cin >> seed;
	srand(seed);
	cardnum = rand() % 52;
	//生成牌的花色和牌的数字
	cout << "Card:" << cardnum << endl;
	switch(cardnum%13) {
	case10:cout << "Jack" ;break;
	case11:cout << "Queen" ;break;
	case12:cout << "King";break;
	default:cout << (cardnum % 13) ;break;
	}
	if (cardnum <= 12) {
		cout << " of Heart" << endl;
	}
	else if (cardnum <= 25) {
		cout << " of Club" << endl;
	}
	else if (cardnum <= 38) {
		cout << " of Diamond" << endl;
	}
	else if (cardnum <= 51) {
		cout << " of Spade" << endl;
	}
	return 0;
	
}
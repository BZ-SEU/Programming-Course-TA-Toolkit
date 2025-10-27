#include <iostream>
#include <cstdlib>
#include<string>
using namespace std;


	//生成牌的花色和牌的数字
	string getP(int a) {
		switch (a) {
		case 0:return"Heart";
		case 1:return"Club";
		case 2:return"Diamond";
		case 3:return"Spade";
		default:return"Unknown";
		}
	}
	//判断牌的点数是多少
	string getQ(int b) {
		switch (b) {
		case 0:return"Ace";
		case 1:return"2";
		case 2:return"3";
		case 3:return"4";
		case 4:return"5";
		case 5:return"6";
		case 6:return"7";
		case 7:return"8";
		case 8:return"9";
		case 9:return"10";
		case 10:return"Jack";
		case 11:return"Queen";
		case 12:return"King";

		}
	}
		int main() {
			int seed, cardnum;


			//通过随机数发生器，产生cardnum
			cout << "Enter a random seed:";
			cin >> seed;
			srand(seed);
		    cardnum = rand() % 52;
			int a = cardnum / 13;
			int b = cardnum % 13;
			string P = getP(a);
			string Q = getQ(b);


	
	cout << "Card:" << cardnum << endl;
	cout << Q << " of " << P << endl;
	return 0;

}
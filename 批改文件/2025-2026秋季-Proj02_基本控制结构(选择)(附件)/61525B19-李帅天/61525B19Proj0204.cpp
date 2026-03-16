#include<iostream>
#include<cstdlib>
#include<string>
using namespace std;

int main() {
	int seed, cardnum;
	string image[4];
	string num[4];
	int i = 0, n = 0, card;
	image[0] = "Heart";		//? 可在数组定义时直接初始化
	image[1] = "Club";
	image[2] = "Diamond";
	image[3] = "Spade";
	num[0] = "Ace";
	num[1] = "Jack";
	num[2] = "Queen";
	num[3] = "King";
	cout << "Enter a random seed: ";//通过随机数发生器，产生cardnum 
	cin >> seed;
	srand(seed);
	cardnum = rand() % 52;
	//生成牌的花色和牌的数字
	if (cardnum >= 0 && cardnum <= 12)		//? 可简化 ： i = cardnum/13
		i = 0;
	if (cardnum >= 13 && cardnum <= 25)
		i = 1;
	if (cardnum >= 26 && cardnum <= 38)
		i = 2;
	if (cardnum >= 39 && cardnum <= 51)
		i = 3;
	if (cardnum % 13 >= 1 && cardnum % 13 <= 9) {
		card = cardnum % 13 + 1;
		cout << "Card: " << cardnum << '\n' << card << " of " << image[i] << endl;
	}
	else {
		if (cardnum % 13 == 0)
			n = 0;
		if (cardnum % 13 == 10)
			n = 1;
		if (cardnum % 13 == 11)
			n = 2;
		if (cardnum % 13 == 12)
			n = 3;
		cout << "Card: " << cardnum <<'\n'<< num[n] << " of " << image[i] << endl;
	}
}
//将一个0-51间的数字转化为牌的信息
#include<iostream> 
#include <cstdlib> 
#include<string>
using namespace std;

int main() {
	int seed, cardnum, a;
	string b , suit;
	
	//通过随机数发生器，产生cardnum 
	std::cout << "Enter a random seed: ";
	cin >> seed;
	srand(seed);
	cardnum = rand() % 52;
	a = cardnum % 13;

	//生成牌的花色和牌的数字
	if (a == 0) {
		b = "Ace";
	}else if (a == 10) {
		b = "Jack";
	}else if (a == 11) {
		b = "Queen";
	}else if (a == 12) {
		b = "King";
	}else if ( a>=1 and a <= 11) {
		b = to_string(a+1);
	}
	if ( cardnum >= 0 and cardnum <= 12) {
		suit = "Heart";
	}
	else if ( cardnum >= 13 and cardnum <= 25) {
		suit = "Club";
	}
	else if ( cardnum >= 26 and cardnum <= 38) {
		suit = "Diamond";
	}
	else {
		suit = "Spade";
	}

	//输出结果
	std::cout << "Card:" << cardnum << endl;
	std::cout << b << " " << "of" << " " << suit << endl;
	return 0;
}
//抽牌
#include<iostream>
#include<cstdlib>
#include<string>
using namespace std;

int main() {
	int seed, cardnum;
	string flower, face;
	//提示输入
	cout << "又来抽卡了少年，选一个幸运数字吧" << endl;
	//初见随机数
	cin >> seed;
	srand(seed);
	cardnum = rand() % 52;
	//花色
	if (0 <= cardnum&&cardnum <= 12) {
		flower = "Heart";
	}
	else if (13 <= cardnum && cardnum <= 25) {
		flower = "Club";
	}
	else if (26 <= cardnum && cardnum <= 38) {
		flower = "Diamond";
	}
	else {
		flower = "Spade";
	}
	//牌面数字
	if (cardnum % 13 == 0) {
		face = "Ace";
	}
	else if (1 <= cardnum % 13 && cardnum % 13 <= 9) {
		face = to_string(cardnum % 13 + 1);
	}
	else if (cardnum % 13 == 10) {
		face = "Jack";
	}
	else if (cardnum % 13 == 11) {
		face = "Queen";
	}
	else {
		face = "King";
	}
	//输出结果
	cout << "Card:" << cardnum << endl;
	cout << face << " of " << flower << endl;

}
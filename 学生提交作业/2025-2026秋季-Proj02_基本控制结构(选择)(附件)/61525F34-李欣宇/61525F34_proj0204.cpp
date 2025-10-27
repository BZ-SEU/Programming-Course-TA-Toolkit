#include <iostream>
#include <cstdlib> 
#include <string>
using namespace std;

/*
编程实现将一个0～51间的随机数转换为牌的信息。其中：
牌的花色：
	0 ～ 12： Heart.
	13 ～ 25：Club.
	26 ～ 38：Diamond.
	39 ～ 51：Spade.
牌的数字：
	若随机数为0：牌为Ace
	若随机数为1～9：牌为2～10
	若随机数为10：牌为Jack
	若随机数为11：牌为Queen
	若随机数为12：牌为King
	若随机数为13：牌为Ace
	若随机数为14～22：牌为2～10
	若随机数为23：牌为Jack
	若随机数为24：牌为Queen
	若随机数为25：牌为King
	按此规律，处理26～ 38, 39 ～ 51的随机数。
输出格式案例：
	若随机数为38（seed为0），输出结果为：
	Card : 38
	King of Diamond
	若随机数为2（seed为5），输出结果为：
	Card : 2
	3 of Heart
	若随机数为39(seed为32)，输出结果为：
	Card : 39
	Ace of Spade
*/

int main() {
	int seed, cardnum;

	// 通过随机数发生器，产生cardnum 
	cout << "Enter a random seed: ";
	cin >> seed;
	srand(seed);
	cardnum = rand() % 52;

	cout << "Card: " << cardnum << endl;
	// 生成牌的花色和牌的数字 
	string num, suit;
	switch (cardnum / 13)
	{
	case 0:
		suit = "Heart";
		break;
	case 1:
		suit = "Club";
		break;
	case 2:
		suit = "Diamond";
		break;
	case 3:
		suit = "Spade";
	}

	if (cardnum % 13 == 0)
	{
		num = "Ace";
	}
	else if (cardnum % 13 > 0 && cardnum % 13 < 10)
	{
		num = std::to_string(cardnum % 13 + 1);
	}
	else if (cardnum % 13 == 10)
	{
		num = "Jack";
	}
	else if (cardnum % 13 == 11)
	{
		num = "Quenn";
	}
	else if (cardnum % 13 == 12)
	{
		num = "King";
	}

	// 输出最终结果
	cout << num << " of " << suit << endl;
}


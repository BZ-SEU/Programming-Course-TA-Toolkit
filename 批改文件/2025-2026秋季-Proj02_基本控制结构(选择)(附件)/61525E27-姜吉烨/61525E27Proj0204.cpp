//编程实现将一个 0～51 间的随机数转换为牌的信息。
#include<iostream>
#include<cstdlib>
#include<string>
using namespace std;
enum sort { Heart, Club, Diamond, Spade };
int main() {
	int seed, cardnum;
	//通过随机数发生器，产生cardnum 
	cout << "Enter a random seed: ";
	cin >> seed;
	srand(seed);
	cardnum = rand() % 52;
	//生成牌的花色和牌的的数字
	int card = cardnum % 13;
	int num1 = cardnum / 13;
	cout << "Card:" << cardnum << endl;
	string size[] = {"ACE","2","3","4","5","6","7","8","9","10","Jack","Queen","King"};
	cout << size[card] << "" << "of"<<"";
	switch (num1) {
	case Heart:
		cout << "Heart";
		break;
	case Club:
		cout << "Club";
		break;
	case Diamond:
		cout << "Diamond";
		break;
	case Spade:
		cout << "Spade";
		break;
	}
	return 0;
}
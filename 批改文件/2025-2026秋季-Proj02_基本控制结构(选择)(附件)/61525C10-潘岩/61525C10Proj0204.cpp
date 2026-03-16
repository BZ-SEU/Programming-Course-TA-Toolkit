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
	string s[15],m[5];
	s[0] = "ace";
	s[10] = "Jack";
	s[11] = "Queen";
	s[12] = "King";
	m[0] = "Heart";
	m[1] = "Club";
	m[2] = "Diamond";
	m[3] = "Spade";
	int flag = cardnum % 13,colour=cardnum/13;
	if (flag >= 1 && flag <= 9) cout << flag + 1 ;
	else cout << s[flag] ;
	cout << " " << "of" << " " << m[colour] << endl;
	return 0;
}
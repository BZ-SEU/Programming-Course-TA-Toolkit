#include <iostream>
#include <string>//小样,给他整个活！
#include <cstdlib>

using namespace std;

int main() {
	int seed, cardnum;
	//通过随机数发生器，产生cardnum 
	cout << "Enter a random seed: ";
	cin >> seed;
	srand(seed);
	cardnum = rand() % 52;
	//数组储存花色和牌的数字
	string HuaSe[] = { "Heart" ,"Club", "Diamond", "Spade" };
	string ShuZi[] = { "Ace", "2", "3" ,"4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King" };//数组太好用了有木有
	//生成花色
	int i{};//这里的i是用于HuaSe[i]读取
	i = cardnum / 13;
	//生成牌的数字大小
	int daxiao_num, j{};//想了想还是加个j防爆仓
	daxiao_num = cardnum;
	while (daxiao_num > 12 && j < 13) {		//? 可采用%运算，简化代码设计
		daxiao_num -= 13;
		j++;
	}
	//输出
	cout << "若随机数为" << cardnum << "(seed为" << seed << ")，输出结果为: " << endl;
	cout << "Card: " << cardnum << endl;
	cout << ShuZi[daxiao_num] << " of " << HuaSe[i] << endl;
	return 0;
}
//0~51之间的随机数转换成牌
#include <iostream>
#include <cstdlib>
using namespace std;

int main() 
{
	int seed, cardnum;
	cout << "enter a random seed:";
	cin >> seed;
	srand(seed);
	cardnum = rand() % 52;
	int suit = cardnum / 13;
	int point = cardnum % 13;
	const char* suits[] = { "heart","club","diomond","spade"};
	const char* points[] = { "ace","2","3","4","5","6","7","8","9","10","jack","queen","king" };
	cout << "card:" << cardnum << endl << points[point] << " of " << suits[suit] << endl;
}
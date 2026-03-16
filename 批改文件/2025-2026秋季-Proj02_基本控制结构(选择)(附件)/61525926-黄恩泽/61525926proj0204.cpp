#include <iostream>
#include <cstdlib>
#include <string>
using namespace std;

int main() {
	int seed, cardnum, i, t;
	string m, n;
	//产生cardnum
	cout << "Enter a random seed:";
	cin >> seed;
	srand(seed);
	cardnum = rand() % 52;
	//生成花色
	if (cardnum >= 0 and cardnum <= 12)
		m = "Heart";
	else {
		if (cardnum >= 13 and cardnum <= 25)
			m = "Club";
		else {
			if (cardnum >= 26 and cardnum <= 38)
				m = "Diamond";
			else
				m = "Spade";
		}
	}
	//产生数字
	i = cardnum % 13;
	t = i + 1;
	string s = to_string(t);
	switch (i) {
	case(0):n = "ACE"; break;
	case(10):n = "Jack"; break;
	case(11):n = "Queen"; break;
	case(12):n = "King"; break;
	default:n = "s";			//?  n=s;
	}
	cout << "若随机数为" << cardnum;
	cout << "(seed为" << seed;
	cout << "),输出结果为：" << endl;
	cout << "Card:" << cardnum << "\n" << n << " of " << m << endl;
	return 0;
}
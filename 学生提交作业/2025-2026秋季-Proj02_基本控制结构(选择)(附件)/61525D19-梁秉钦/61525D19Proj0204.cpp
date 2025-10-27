#include<iostream>
#include<cstdlib>
#include<string>
using namespace std;

int main() {
	int seed, cardnum;
	string str1[14] = { "Ace","2","3","4","5","6","7","8","9","10","Jack","Queen","King" };
	string str2[5] = { "Heart","Club","Diamond","Spade" };
	cout << "请输入随机种子:";
	cin >> seed;
	srand(seed);
	cardnum = rand() % 52;
	int i=13,j=4;
	while (cardnum % 13 < i){
		--i;
	}
	while (cardnum / 13 < j) {
		--j;
	}
	cout << "Card:" << cardnum << endl << str1[i] << " " << "of" <<" " << str2[j] << endl;
	return 0;
}
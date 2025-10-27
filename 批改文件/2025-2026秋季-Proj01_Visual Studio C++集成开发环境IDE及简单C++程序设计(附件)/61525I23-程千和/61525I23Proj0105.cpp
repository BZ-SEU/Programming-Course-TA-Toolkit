#include <iostream>
using namespace std;
int main() {
	int ClassScore1, ClassScore2, ClassScore3, ClassScore4, ClassScore5;
	cout << "Input scores of 5 classes:";
	cin >> ClassScore1 >> ClassScore2 >> ClassScore3 >> ClassScore4 >> ClassScore5;
	float Sum,Average;
	Sum= ClassScore1 + ClassScore2 + ClassScore3 + ClassScore4 + ClassScore5;
	Average = Sum / 5;
	cout <<"The Average is" << Average;
	return 0;
}
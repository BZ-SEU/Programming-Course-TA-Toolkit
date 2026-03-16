#include <iostream>
using namespace std;
int main() {
	int Numbers = 0,InputNum,SmallestNum,SecondSmallestNum;
	while(Numbers == 0) {
		cout << "Please input a interger(input '1'to stop)";
		cin >> InputNum;
		if (InputNum <= 0) {
			SmallestNum = InputNum;
			Numbers++;
		}
		if (InputNum == 1) {
			cout << "No non-positive numbers were entered.";
			return 0;
		}
	}
	while (Numbers == 1) {
		cout << "Please input a interger(input '1'to stop)";
		cin >> InputNum;
		if (InputNum <= 0) {
			Numbers++;
			if (InputNum < SmallestNum) {
				SecondSmallestNum = SmallestNum;
				SmallestNum = InputNum;
			}
			else {
				SecondSmallestNum = InputNum;
			}
		}
		if (InputNum == 1) {
			cout << "1 non-positive number was entered." << endl;
			cout << "The smallest number is " << SmallestNum<<endl;			return 0;
		}
	}
	while (1) {
		cout << "Please input a interger(input '1'to stop)";
		cin >> InputNum;
		if (InputNum <= 0) {
			Numbers++;
			if (InputNum < SmallestNum) {
				SecondSmallestNum = SmallestNum;
				SmallestNum = InputNum;
			}
			else if(InputNum<SecondSmallestNum){
				SecondSmallestNum = InputNum;
			}
		}
		if (InputNum == 1) {
			cout <<Numbers<< " non-positive number was entered." << endl;
			cout << "The smallest number is " << SmallestNum << endl;
			cout << "The second smallest number is " << SecondSmallestNum << endl;
			return 0;
		}
	}
}
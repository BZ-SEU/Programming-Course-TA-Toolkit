#include <iostream>
#include <fstream>
using namespace std;
int ReverseNumber(int Number) {
	int ReversedNumber = 0;
	// Reverse the digits of the number
	while (Number > 0) {
		ReversedNumber = ReversedNumber * 10 + Number % 10;
		Number /= 10;
	}
	return ReversedNumber;
}
int main() {
	//open a file to write the output
	ofstream OutputFile("res.txt");
	int Numbers[1001] = { 0 };
	
	for (int CurrentNumber = 2; CurrentNumber <= 1000; CurrentNumber++) {
		if (Numbers[CurrentNumber] == 0) {
			for (int Multiple = CurrentNumber * 2; Multiple <= 1000; Multiple += CurrentNumber) {
				Numbers[Multiple] = 1;
			}
		}
	}
	for (int CurrentNumber = 2; CurrentNumber <= 1000; CurrentNumber++) {
		if (Numbers[CurrentNumber] == 0 && ReverseNumber(CurrentNumber) == CurrentNumber && Numbers[ReverseNumber(CurrentNumber)]==0) {
			OutputFile << CurrentNumber << endl;
			cout << CurrentNumber << endl;
			
			
		}
	}
	OutputFile.close();
	return 0;
}
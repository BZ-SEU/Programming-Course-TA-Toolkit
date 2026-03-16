#include <iostream>
using namespace std;
int main() {
	char TerminalCharacter ;
	cout << "Please input TerminalCharacter:";
	cin >> TerminalCharacter;
	if (TerminalCharacter >= 65 && TerminalCharacter <= 90) {}
	else if (TerminalCharacter >= 97 && TerminalCharacter <= 122) {
		TerminalCharacter -= 32;
	}//Converting character to the capital one by ASCII calculating.
	else {
		cout << "Your input is out of expectation.";
		return 0;
	}
	for (char row = 'A'; row <= TerminalCharacter; row++) {//Character plus one by one in rows.
		for (int column = 0; column < (TerminalCharacter -row  ); column++) {
			cout << "\t";
		}
		for (int column = 0; column < 2*(row-'A')+1; column++) {
			cout << row << "\t";
		}
		cout << endl;
	}
	for (char row = TerminalCharacter-1; row >= 'A'; row--) {//Character substract one by one in rows.
		for (int column = 0; column < (TerminalCharacter - row); column++) {
			cout << "\t";
		}
		for (int column = 0; column < 2 * (row - 'A') + 1; column++) {
			cout << row << "\t";
		}
		cout << endl;
	}
}
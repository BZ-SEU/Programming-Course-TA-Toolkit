#include<iostream>
#include<cctype>
using namespace std;
int main() {
	char input;
	cout << "ÇëÊäÈëÒ»¸ö×ÖÄ¸£º";
	cin >> input;
	char letter = toupper(input);
	int num = letter - 'A' + 1;
	for (int i = 0; i < num; i++) {
		char currentletter = 'A' + i;
		for (int j = 0; j < num - i - 1; j++) {
			cout << " ";
		}
		for (int k = 0; k < i + 1; k++) {
			cout << currentletter << " ";
		}
		cout << endl;
	}
	for (int i = num - 2; i >= 0; i--) {
		char newletter = 'A' + i;
		for (int j = 0; j <num -i- 1; j++) {
			cout << " ";
		}
		for (int k = 0; k < i + 1; k++) {
			cout << newletter << " ";
		}
		cout << endl;
	}
	return 0;
}
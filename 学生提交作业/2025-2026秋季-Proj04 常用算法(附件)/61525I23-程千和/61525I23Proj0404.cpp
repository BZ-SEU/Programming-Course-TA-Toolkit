#include <iostream>
#include <fstream>
using namespace std;
int n, a, k;
int Array[10] = { 0 };
int OutputArray[1000] = { 0 };
int OutputCounter = 0;
class ChangeKey{
	
public:
	int ChangingArray[10];
	int ChangedArray[10];
	int LastChangeDigit;
	int ChanceLeft;
	void ChangeDigit(const ChangeKey& LastChangedKey) {
		for (int Index = 0; Index < n; Index++) {
			ChangingArray[Index] = LastChangedKey.ChangedArray[Index];
		}
		LastChangeDigit = LastChangedKey.LastChangeDigit;
		ChanceLeft = LastChangedKey.ChanceLeft;
		if (ChanceLeft == 0) {
			int OutputKey=0;
			for(int Index = 0; Index < n; Index++) {
				OutputKey = OutputKey * 10 + ChangingArray[n-Index-1];
			}
			OutputArray[OutputCounter] = OutputKey;
			OutputCounter++;
			return;
		}
		ChanceLeft--;
		
		for (int Digit = LastChangeDigit + 1; Digit < n - ChanceLeft; Digit++) {
			LastChangeDigit = Digit;
			for (int Index = 0; Index < n; Index++) {
				ChangedArray[Index] = ChangingArray[Index];
			}//Refresh
			if (ChangedArray[Digit] == 0) {
				ChangedArray[Digit] = 9;
			}
			else ChangedArray[Digit]--;
			ChangeKey NewChangedKey1;
			NewChangedKey1.ChangeDigit(*this);
			for (int Index = 0; Index < n; Index++) {
				ChangedArray[Index] = ChangingArray[Index];
			}//Refresh
			if (ChangedArray[Digit] == 9) {
				ChangedArray[Digit] = 0;
			}
			else ChangedArray[Digit]++;
			ChangeKey NewChangedKey2;
			NewChangedKey2.ChangeDigit(*this);
			for (int Index = 0; Index < n; Index++) {
				ChangedArray[Index] = ChangingArray[Index];
			}//Refresh
			
			ChangeKey NewChangedKey3;
			NewChangedKey3.ChangeDigit(*this);
		}


	}
	void SartUp() {
		ChanceLeft = k;
		for (int Index = 0; Index < n; Index++) {
			ChangedArray[Index] = Array[Index];
		}
		LastChangeDigit = -1;
		ChangeKey InitialChangedKey;
		InitialChangedKey.ChangeDigit(*this);
	}
};


int main() {
	//open a file in read mode
	ifstream InputFile;
	InputFile.open("data.txt");
	if (!InputFile) {
		cout << "Unable to open file data.txt";
		return 1; // call system to stop
	}
	InputFile >> n>>a>>k;
	
	for (int Index = 0; Index < n; Index++) {
		Array[Index] = a % 10;
		a = a / 10;
	}
	ChangeKey InitialKey;
	InitialKey.SartUp();
	//make OutputArray in order
	for (int i = 0; i < OutputCounter - 1; i++) {
		for (int j = i + 1; j < OutputCounter; j++) {
			if (OutputArray[i] > OutputArray[j]) {
				int temp = OutputArray[i];
				OutputArray[i] = OutputArray[j];
				OutputArray[j] = temp;
			}
		}
	}
	//output the result
	ofstream OutputFile;
	OutputFile.open("password.txt");
	if (!OutputFile) {
		cout << "Unable to open file password.txt";
		return 1; // call system to stop
	}
	for (int Index = 0; Index < OutputCounter; Index++) {
		if (Index == 0 || OutputArray[Index] != OutputArray[Index - 1]) {
			OutputFile << OutputArray[Index] << endl;
			cout << OutputArray[Index] << endl;
		}
	}
	return 0;
}
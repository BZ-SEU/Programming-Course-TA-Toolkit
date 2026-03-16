#include<iostream>
using namespace std;

enum ORDERTYPE{ASC,DES,UNORDER,EQUAL};
ORDERTYPE order(int arr[], int size) {
	bool eq = true;
	for (int i = 1; i < size; i++) {
		if (arr[i] != arr[0]) {
			eq = false;
			break;
		}
	}
	if (eq) {
		return EQUAL;
	}
	bool asc = true;
	bool des = true;
	for (int j = 1; j < size; j++) {
		if (arr[j] < arr[j-1]) {
			asc = false;
			break;
		}
	}
	if (asc) {
		return ASC;
	}for (int k = 1; k < size; k++) {
		if (arr[k] > arr[k-1]) {
			des = false;
			break;
		}
	}
	if (des) {
		return EQUAL;
	}
	return UNORDER;

}
int main() {
	int arr[5];
	for (int i = 0; i < 5; i++) {
		cin >> arr[i];
	}
	for (int i = 0; i < 5; i++) {
		cout << arr[i]<<"\t";
	}
	cout << ": ";
	ORDERTYPE re = order(arr, 5);
	if (re == ASC) {
		cout << "ÉýÐò" << endl;
	}
	else if (re == DES) {
		cout << "½µÐò" << endl;
	}
	else if (re == EQUAL) {
		cout << "ÏàµÈ" << endl;
	}
	else {
		cout << "ÎÞÐò" << endl;
	}
}
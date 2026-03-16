#include <iostream>
using namespace std;
enum ORDERTYPE { ASC, DES, UNORDER, EQUAL };
ORDERTYPE order(int arr[], int size) {
	bool IsAsc = true;
	bool IsDes = true;
	bool IsEqual = true;
	for (int i = 0; i < size - 1; i++) {
		if (arr[i] < arr[i + 1]) {
			IsDes = false;
			IsEqual = false;
		}
		else if (arr[i] > arr[i + 1]) {
			IsAsc = false;
			IsEqual = false;
		}
	}
	if (IsEqual) return EQUAL;
	if (IsAsc) return ASC;
	if (IsDes) return DES;
	return UNORDER;
}
int main() {
	int arr1[5];
	for (int i = 0; i < 5; i++) {
		cin >> arr1[i];
	}
	cout << endl;
	for (int i = 0; i < 5; i++) {
		cout << arr1[i]<<"\t";
	}
	cout << ":";
	ORDERTYPE result = order(arr1, 5);
	switch (result) {
	case ASC:
		cout << "升序" << endl;
		break;
	case DES:
		cout << "降序" << endl;
		break;
	case EQUAL:
		cout << "相等" << endl;
		break;
	case UNORDER:
		cout << "无序" << endl;
		break;
	}
}
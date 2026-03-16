#include<iostream>
#include<iomanip>
using namespace std;

enum ORDERTYPE { ASC, DES, UNORDER, EQUAL};
ORDERTYPE order(int arr[], int size) {
	int order = 0, i = 1, eq = 0;
	while (i < size) {
		if (arr[i - 1] > arr[i])
			order--;
		if (arr[i - 1] < arr[i])
			order++;
		if (arr[i - 1] == arr[i])
			eq++;
		i++;
	}
	if (eq == 4)
		return EQUAL;
	if (order+eq == 4)
		return ASC;
	if (order-eq == -4)
		return DES;
	return UNORDER;
}

int main() {
	int arr[5];
	cout << "5 natural numbers:" << endl;
	for (int i = 0; i < 5; i++)
		cin >> arr[i];
	for (int i = 0; i < 5; i++)
		cout << setw(5) << arr[i];
	cout << setw(5) <<":  ";
	int result = order(arr, 5);
	switch (result) {
	case ASC: cout << "ASC"; break;
	case DES: cout << "DES"; break;
	case UNORDER: cout << "UNORDER"; break;
	case EQUAL: cout << "EQUAL"; break;
	}
}
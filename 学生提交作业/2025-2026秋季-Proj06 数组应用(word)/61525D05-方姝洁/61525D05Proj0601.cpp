#include<iostream>
#include<iomanip>
using namespace std;

enum ORDERTYPE { ASC, DES, UNORDER, EQUAL }; 
ORDERTYPE order(int arr[], int size) {
	bool asc = true;
	bool des = true;
	bool equal = true;
	for (int i = 0; i < size-1; ++i) {
		if (arr[i] != arr[i + 1]) {
			equal = false;//有两项不相等就不是全相等
		}
		if (arr[i] > arr[i + 1]) {
			asc = false;
		}
		if (arr[i] < arr[i + 1]) {
			des = false;
		}
	}
	if (equal) return ORDERTYPE::EQUAL;
	if (asc) return ORDERTYPE::ASC;
	if (des) return ORDERTYPE::DES;
	return ORDERTYPE::UNORDER;
}

int main() {
	int arr[5];
	cout << "请输入5个数：" << endl;
	for (int j = 0; j < 5; ++j) {
		cin >> arr[j];
		cout << setw(4) << arr[j];
	}
	
	ORDERTYPE result = order(arr, 5);
	switch (result) {
		case EQUAL:cout << setw(8) << ":相等" << endl; break;
		case ASC:cout << setw(8) << ":升序" << endl; break;
		case DES:cout << setw(8) << ":降序" << endl; break;
		case UNORDER:cout << setw(8) << ":无序" << endl; break;
	}
}

//有个问题就是两个相邻数相等也是无序
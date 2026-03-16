//判断一组的有序性并且输出判断结果
#include<iostream>
#include<cmath>
using namespace std;
enum ORDERTYPE { ASC, DES, UNORDER, EQUAL };
ORDERTYPE order(int arr[], int size);
int main() {
	int arr[5];
	cout << "请输入5个整数:";
	for (int i = 0; i <= 4; i++) {
		cin >> arr[i];
	}
	ORDERTYPE result = order(arr,5);
	for (int i = 0; i < 5; i++) {
		cout << arr[i]<<" ";
	}
	cout << ":";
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

	return 0;
}
ORDERTYPE order(int arr[], int size) {
	bool isequal = true;
	for (int j = 1; j <  size; j++) {
		if (arr[0] != arr[j]) {
			isequal = false;
		}
	}
	if (isequal == true)
		return ORDERTYPE::EQUAL;
	bool isAsc = true;
	for (int j = 0; j < size - 1; j++) {
		for (int k = j + 1; k < size; +k++) {
			if (arr[k] < arr[j]) {
				isAsc = false;
				break;
			}
		}
	}
	if (isAsc == true)
		return ORDERTYPE::ASC;
	bool isDes = true;
	for (int j = 0; j < size - 1; j++) {
		for (int k = j + 1; k < size; +k++) {
			if (arr[k] > arr[j]) {
				isDes = false;
				break;
			}
		}
	}
	if (isDes == true)
		return ORDERTYPE::DES;
	else return ORDERTYPE::UNORDER;
}
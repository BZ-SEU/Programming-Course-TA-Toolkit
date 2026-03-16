#include<iostream>
using namespace std;

enum Ordertype{ASC,DES,UNORDER,EQUAL};
Ordertype order(int arr[], int size) {
	//判断相等
	bool equal = true;
	for (int i = 1; i < size; i++) {
		if (arr[i] != arr[0]) {
		equal = false;
		}
	}
	if (equal) {
		return Ordertype::EQUAL;
	}
	//判断降序
	int a = 0;
	for (int i = 0; i < size - 1 ; i++) {
		if (arr[i] >= arr[i + 1]) {
			a++;
		}
	}
	if (a == size - 1) {
		return Ordertype::DES;
	}
	//判断升序
	int b = 0;
	for (int i = 0; i < size - 1; i++) {
		if (arr[i] <= arr[i + 1]) {
			b++;
		}
	}
	if (b == size - 1) {
		return Ordertype::ASC;
	}
	//无序
	return Ordertype::UNORDER;
}
int main() {
	cout << "请输入五个整数:" << endl;
	int arr[5];
	int size = 5;
	for (int i = 0; i < size; i++) {
		cin >> arr[i];
	}
	for (int i = 0; i < size; i++) {
		cout << arr[i] << ' ';
	}
	Ordertype result=order(arr, size);
	switch (result) {
	case(ASC):cout << ":升序";
		break;
	case(DES):cout << ":降序";
		break;
	case(EQUAL):cout << ":相等";
		break;
	case(UNORDER):cout << ":无序";
		break;
	}

	return 0;
}
#include<iostream>
#include<iomanip>
using namespace std;

enum  class ORDER_TYPE {
	ASC,DES,UNORDER,EQUAL
};
ORDER_TYPE order(int arr[], int size) {
	if (size <= 1) {
		return ORDER_TYPE::EQUAL;
	}
	bool isasc = true;
	bool isdes = true;
	bool isequ = true;

	for (int i = 1; i < size; i++) {
		if (arr[i] > arr[i - 1]) {
			isdes = false;
			isequ = false;
		}
		else if (arr[i] < arr[i - 1]) {
			isasc = false;
			isequ = false;
		}
	}
	if (isequ) {
		return ORDER_TYPE::EQUAL;
	}
	else if (isdes && !isasc) {
		return ORDER_TYPE::DES;
	}
	else if (isasc && !isdes) {
		return ORDER_TYPE::ASC;
	}
	else {
		return ORDER_TYPE::UNORDER;
	}
}
int main() {
	const int SIZE = 5;
	int arr[SIZE];

	cout << "请输入" << SIZE << "个整数:";
	for (int i = 0; i < SIZE; i++) {
		cin >> arr[i];
	}
	for (int i = 0; i < SIZE; i++) {
		cout<< arr[i]<<" ";
	}
	cout << ":";
	ORDER_TYPE result = order(arr, SIZE);
	switch (result) {
		case ORDER_TYPE::ASC:cout << "升序"; break;
		case ORDER_TYPE::DES:cout << "降序"; break;
		case ORDER_TYPE::EQUAL:cout << "相等"; break;
		case ORDER_TYPE::UNORDER:cout << "无序"; break;
	}
	cout << endl;
	return 0;
}
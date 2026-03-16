#include<iostream>
using namespace std;
enum class ORDERTYPE {
	ASC,
	DES,
	UNORDER,
	EQUAL
};
ORDERTYPE order(int arr[], int size) {
	if (size <= 1) {
		return ORDERTYPE::EQUAL;
	}
	bool asc_ = true;
	bool des_ = true;
	bool equ_ = true;
	for (int i = 0; i < size - 1; i++) {
		if (arr[i] > arr[i + 1]) {
			asc_ = false;
			equ_ = false;
		}
		if (arr[i] < arr[i + 1]) {
			des_ = false;
			equ_ = false;
		}
		if (!asc_ && !des_) {
			break;
		}
	}
	if (asc_) {
		return ORDERTYPE::ASC;
	}
	else if (des_) {
		return ORDERTYPE::DES;
	}
	else if (equ_) {
		return ORDERTYPE::EQUAL;
	}
	else {
		return ORDERTYPE::UNORDER;
	}
}
int main() {
	int arr[5];
	cout << "请输入5个数组元素:";
	for (int i = 0; i <= 4; i++) {
		int a;
		cin >>a ;
		arr[i] = a;
	}
	cout << arr[0];
	for (int i = 1; i <= 4; i++) {
		cout <<"  "<< arr[i];
	}
	cout << "  :  ";
	ORDERTYPE res= order(arr, 5);
	switch (res) {
	case ORDERTYPE::ASC: cout << "升序" << endl; break;
	case ORDERTYPE::DES: cout << "降序" << endl; break;
	case ORDERTYPE::UNORDER: cout << "无序" << endl; break;
	case ORDERTYPE::EQUAL: cout << "相等" << endl; break;
	}
	return 0;
}
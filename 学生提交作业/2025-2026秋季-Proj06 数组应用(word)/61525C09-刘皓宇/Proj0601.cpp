#include<iostream>
using namespace std;
enum class ORDER_TYPE {
	ASC,
	DESC,
	UNORDERED,
	EQUAL
};
ORDER_TYPE order(int arr[], int size) {
	if (size <= 1) {
		return ORDER_TYPE::EQUAL;
	}
	bool isASC = true;
	bool isDES = true;
	bool isEQUAL = true;
	for (int i = 0; i < size - 1; i++) {
		if (arr[i] < arr[i + 1]) {
			isDES = false;
			isEQUAL = false;
		}
		else if (arr[i] > arr[i + 1]) {
			isASC = false;
			isEQUAL = false;
		}
		else {
			isASC = false;
			isDES = false;
		}
	}
	if (isEQUAL) {
		return ORDER_TYPE::EQUAL;
	}
	else if (isASC) {
		return ORDER_TYPE::ASC;
	}
	else if (isDES) {
		return ORDER_TYPE::DESC;
	}
	else {
		return ORDER_TYPE::UNORDERED;
	}
}
string ordertype_to_string(ORDER_TYPE type) {
	switch (type) {
	case ORDER_TYPE::ASC:return"升序";
	case ORDER_TYPE::DESC:return"降序";
	case ORDER_TYPE::UNORDERED:return"无序";
	case ORDER_TYPE::EQUAL:return"相等";
	default:return"未知";
	}
}
int main() {
	const int SIZE = 5;
	int arr[SIZE];
	cout << "请输入5个整数";
	for (int i = 0; i < SIZE; i++) {
		cin >> arr[i];
	}
	cout << "数据序列：";
	for (int i = 0; i < SIZE; i++) {
		cout << arr[i];
		if (i < SIZE - 1) {
			cout << "  ";
		}
	}
	ORDER_TYPE result = order(arr, SIZE);
	cout << ":" << ordertype_to_string(result) << endl;
	return 0;
}
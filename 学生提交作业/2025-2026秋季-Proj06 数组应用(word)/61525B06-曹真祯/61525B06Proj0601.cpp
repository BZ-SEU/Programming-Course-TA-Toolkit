#include <iostream>
#include<iomanip>
using namespace std;

enum class ORDER_TYPE { ASC, DESC, UNORDERED, EQUAL };
ORDER_TYPE order(int arr[], int size) {
	bool increase = false;
	bool decrease = false;
	for (int i = 1; i < size; i++) {
		if (arr[i] > arr[i - 1]) {
			increase = true;
		}
		if (arr[i] < arr[i - 1]) {
			decrease = true;
		}
	}
	if (increase && !decrease) {
		return ORDER_TYPE::ASC;
	}
	else if (!increase && decrease) {
		return ORDER_TYPE::DESC;
	}
	else if (increase && decrease) {
		return ORDER_TYPE::UNORDERED;
	}
	else {
		return ORDER_TYPE::EQUAL;
	}
}

int main() {
	const int size = 5;
	int arr[size];

	cout << "请输入5个整数：";
	for (int i = 0; i < size; i++) {
		cin >> arr[i];
	}
	cout << endl;

	for (int num : arr) {
		cout << left << setw(4) << num;
	}
	cout << ": ";

	ORDER_TYPE result = order(arr, size);

	switch (result) {
		case ORDER_TYPE::ASC:
			cout << "升序" << endl;
			break;
		case ORDER_TYPE::DESC:
			cout << "降序" << endl;
			break;
		case ORDER_TYPE::UNORDERED:
			cout << "无序" << endl;
			break;
		default:
			cout << "相等" << endl;
	}
	return 0;
}

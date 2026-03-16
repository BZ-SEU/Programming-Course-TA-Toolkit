#include <iostream>
using namespace std;

enum class ORDER_TYPE { ASC, DES, UNORDERED, EQUAL };

ORDER_TYPE order(int arr[], int size) {
	//定义状态量
	bool isAsc = true;
	bool isDes = true;
	bool isEqual = true;

	for (int i = 0; i < size - 1; ++i) {
		if (arr[i] != arr[i + 1]) isEqual = false;
		if (arr[i] > arr[i + 1]) isAsc = false;
		if (arr[i] < arr[i + 1]) isDes = false;
	}

	if (isEqual) return ORDER_TYPE::EQUAL;
	else if (isAsc) return ORDER_TYPE::ASC;
	else if (isDes) return ORDER_TYPE::DES;
	else return ORDER_TYPE::UNORDERED;
}

int main() {
	const int size = 5;
	int arr[size];

	//从键盘输入整数
	cout << "请输入"<<size<<"个整数: ";
	for (int i = 0; i < size; ++i) {
		cin >> arr[i];
	}
	cout << endl;

	//调用order函数判断有序性
	ORDER_TYPE res = order(arr, size);

	//输出结果
	for (int i = 0; i < size; ++i) {
		cout << arr[i] << " ";
	}
	cout << ": ";

	switch (res) {
	case ORDER_TYPE::ASC:
		cout << "升序";
		break;
	case ORDER_TYPE::DES:
		cout << "降序";
		break;
	case ORDER_TYPE::UNORDERED:
		cout << "无序";
		break;
	case ORDER_TYPE::EQUAL:
		cout << "相等";
		break;
	}
	cout << endl;

	return 0;
}
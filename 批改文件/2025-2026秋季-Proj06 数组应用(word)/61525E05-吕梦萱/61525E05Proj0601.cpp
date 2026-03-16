//判断数据有序性
#include <iostream>
using namespace std;

enum ordertype { ASC, DES, UNORDER, EQUAL };
ordertype order(int arr[], int size) {
	int n = 0, n2 = 0;
	for (int i = 0; i <= size - 2; i++) {
		if (arr[i] <= arr[i + 1]) {
			n++;
		}
	}
	if (n == 0) {
		return DES;
	}
	else if (n == size - 1) {
		for (int i = 0; i <= size - 1; i++) {
			if (arr[i] == arr[i + 1]) {
				n2++;
			}
		}
		if (n2 == size - 1) {
			return EQUAL;
		}
		else {
			return ASC;
		}
	}
	else {
		return UNORDER;
	}
}

int main() {
	int arr[5];
	std::cout << "请输入五个整数：" << std::endl;
	for (int i = 0; i <= 4; i++) {
		std::cin >> arr[i];
	}
	for (int i = 0; i <= 4; i++) {
		std::cout << arr[i] << " ";
	}
	ordertype result = order(arr, 5);
	switch (result) {
	case ASC:cout << "：升序"; break;
	case DES:cout << "：降序"; break;
	case EQUAL:cout << "：相等"; break;
	case UNORDER:cout << "：无序"; break;
	}
	return 0;
}
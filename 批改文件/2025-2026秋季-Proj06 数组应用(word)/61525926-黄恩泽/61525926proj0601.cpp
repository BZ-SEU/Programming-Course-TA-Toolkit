#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
enum class ORDERTYPE { ASC, DES, UNORDER, EQUAL };
ORDERTYPE order(int arr[], int size);

int main() {
	int arr[5];
	cout << "请输入5个整数：";
	for (int i = 0; i <= 4; i++)
		cin >> arr[i];
	for (int i = 0; i <= 4; i++)
		cout << arr[i] << setw(2);
	cout << ":";
	ORDERTYPE t = order(arr, 5);
	switch (t) {
	case ORDERTYPE::ASC:
		cout << "升序" << endl;
		break;
	case ORDERTYPE::DES:
		cout << "降序" << endl;
		break;
	case ORDERTYPE::UNORDER:
		cout << "无序" << endl;
		break;
	case ORDERTYPE::EQUAL:
		cout << "相等" << endl;
		break;
	}

	return 0;
}

ORDERTYPE order(int arr[], int size) {
	int judg[4] = { 0,0,0,0 };
	for (int i = 0; i <= size - 2; i++) {
		if (arr[i] < arr[i + 1])
			judg[i] = 1;
		else {
			if (arr[i] == arr[i + 1])
				judg[i] = 0;
			else {
					judg[i] = -1;
			}
		}
	}
	ORDERTYPE t;
	if (judg[0] == 0 and judg[1] == 0 and judg[2] == 0 and judg[3] == 0)
		t = ORDERTYPE::EQUAL;
	else {
		if (judg[0] >= 0 and judg[1] >= 0 and judg[2] >= 0 and judg[3] >= 0)
			t = ORDERTYPE::ASC;
		else {
			if (judg[0] <= 0 and judg[1] <= 0 and judg[2] <= 0 and judg[3] <= 0)
				t = ORDERTYPE::DES;
			else
				t = ORDERTYPE::UNORDER;
		}
	}
	return t;
}
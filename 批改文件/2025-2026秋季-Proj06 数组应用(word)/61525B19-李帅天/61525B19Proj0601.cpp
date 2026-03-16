//判断一组数据的有序性
#include<iostream>
#include<iomanip>

enum ORDERTYPE {//枚举
	ASC, DES, UNORDER, EQUAL
};
ORDERTYPE order(int arr[], int size);//函数原型

int main() {
	using namespace std;
	int arr[5];
	cout << "Enter 5 integers:" << endl;
	for (int i = 0; i < 5; i++) {//输入数组里的元素
		cin >> arr[i];
	}
	int size = sizeof(arr) / sizeof(int);//数组大小
	for (int i = 0; i < 5; i++) {
		cout << setw(4) << arr[i];
	}
	switch (order(arr, size)) {//对各情况的输出
	case(ASC):
		cout << " :" << "升序";
		break;
	case(DES):
		cout << " :" << "降序";
		break;
	case(UNORDER):
		cout << " :" << "无序";
		break;
	case(EQUAL):
		cout << " :" << "相等";
		break;
	}
	
}
ORDERTYPE order(int arr[], int size) {//函数判断有序性
	int asc{ 0 }, des{ 0 }, equal{ 0 };
	for (int n = 0; n < size-1; n++) {
		if (arr[n] < arr[n + 1])
			asc++;
		else if (arr[n] > arr[n + 1])
			des++;
		else
			asc++,des++,equal++;
	}
	if (equal == size-1)
		return EQUAL;
	else if (asc==size-1)
		return ASC;
	else if (des==size-1)
		return DES;
	else return UNORDER;
}
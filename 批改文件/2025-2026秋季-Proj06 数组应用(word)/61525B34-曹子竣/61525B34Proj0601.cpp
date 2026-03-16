#include<iostream>
using namespace std;
//俺来实验一手
enum class ORDERTYPE{AES,DECS,UNORDERED,EQUAL};
//这里的size跟在arr[]后面，自动表示传入数组的大小
ORDERTYPE order(int arr[], int size) {
	for(int i=0;i<size-1;i++){
		if(arr[i]<arr[i+1]){
			//这里用bool标志真的是好用哇
			bool asc=true;
			for(int j=i+1;j<size-1;j++){
				if(arr[j]>arr[j+1]){
					asc=false;
					break;
				}
			}
			if(asc)return ORDERTYPE::AES;
			else return ORDERTYPE::UNORDERED;
		}
		//照葫芦画瓢这一块儿
		else if(arr[i]>arr[i+1]){
			bool desc=true;
			for(int j=i+1;j<size-1;j++){
				if(arr[j]<arr[j+1]){
					desc=false;
					break;
				}
			}
			if(desc)return ORDERTYPE::DECS;
			else return ORDERTYPE::UNORDERED;
		}
		if (arr[i] == arr[i + 1]) {
			bool equal = true;
			for (int j = i + 1; j < size - 1; j++) {
				if (arr[j] != arr[j + 1]) {
					equal = false;
					break;
				}
			}
			if (equal)return ORDERTYPE::EQUAL;
			else return ORDERTYPE::UNORDERED;
		}
	
	}
}
//切到主战场
	int main() {
	cout << "你想要这个数组有多大嘞： ";
	int size;
	cin >> size;
	//这里是真不会了，所以动用指针（AI神力），这玩意儿好像叫什么动态数组
	int* arr = new int[size];
	cout << "Enter elements of array: ";
	for (int i = 0; i < size; i++) {
		cin >> arr[i];
	}
	ORDERTYPE result = order(arr, size);
	for (int m = 0; m < size; m++) {
		cout << arr[m] << " ";
	}
	//这就是大名鼎鼎的switch莫
	switch (result) {
	case ORDERTYPE::AES:
		cout << ":" <<"升序" <<endl;
		break;
	case ORDERTYPE::DECS:
		cout << ":" << "降序" << endl;
		break;
	case ORDERTYPE::UNORDERED:
		cout << ":" << "无序" << endl;
		break;
	case ORDERTYPE::EQUAL:
		cout << ":" << "相等" << endl;
		break;
	}
	
}

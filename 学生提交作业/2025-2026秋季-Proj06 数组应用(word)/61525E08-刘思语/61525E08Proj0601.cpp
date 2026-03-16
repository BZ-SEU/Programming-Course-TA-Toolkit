#include<iostream>
using namespace std;
enum ORDERTYPE { ASC, DES, UNORDER, EQUAL };
ORDERTYPE order(int arr[], int size) {
	bool asc = true, des = true;
	for (int i = 0; i < size-1; ++i) {
			if (arr[i] < arr[i+1]) {
				des = false; 
			}
			else if (arr[i] >arr[i+1]) {
				asc = false; 
			}
	}
	return (asc ? ASC : des ? DES : asc&&des ? EQUAL : UNORDER);
}
int main() {
	int  size = 5, arr[5]{}, n{ 0 };
	ORDERTYPE result;
	cout << "请输入5个数：" ;
	for (n; n < size; ++n) {
		cin >> arr[n];
		cout <<arr[n]<<'\t';
	}cout << ":";
	result= order(arr, size);
	switch (result)
	{
	case ASC:cout << "\t升序"; break;
	case DES:cout << "\t降序"; break;
	case EQUAL:cout << "\t相等"; break;
	case UNORDER:cout << "\t  无序"; break;
	}
	return 0;
}
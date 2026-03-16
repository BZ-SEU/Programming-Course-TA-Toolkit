#include<iostream>
#include<iomanip>
#include<cmath>
using namespace std;
enum ORDERTYPE { ASC, DES, UNORDER, EQUAL };
ORDERTYPE order(int arr[], int size) {
	int x = 0, y = 0 ;//用来反映数列前后数字的大小关系
	for (int i = 1;i <= size-1;i++) {
		if (arr[i] > arr[i - 1]) x++;
		else if (arr[i] < arr[i - 1]) y++;
	}
	if (x>0&&y==0) return ASC;
	if (y>0&&x==0) return DES;
	if (x==0&&y==0)  return EQUAL;
	return UNORDER;
}
int main() {
	int arr[5];
	for (int i = 0;i <= 4;i++) {
		cin >> arr[i];
	}
	for (int i = 0;i <= 4;i++) {
		cout << setw(3) << arr[i];
	}
	int w = order(arr, 5);
	switch (w) {
	case ASC:cout << setw(6) << ":升序"; break;
	case DES:cout << setw(6) << ":降序"; break;
	case EQUAL:cout << setw(6) << ":相等"; break;
	case UNORDER:cout << setw(6) << ":无序"; break;
	default:break;
	}
}
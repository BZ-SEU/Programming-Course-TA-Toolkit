//#include<iostream>
//using namespace std;
//int main() {
//	unsigned int arr[100];
//	int a;
//	int i = 0;
//	int max = 0;
//	for (i;i < 100;i++) {
//		cout << "enter an integer<=0,use 1 to stop:";
//		cin >> a;
//		if (a == 1) break;
//		else arr[i] = -a;	;
//	}
//	for (int j = 0;j < i-1;j++) {
//		max = arr[j] >= arr[j + 1] ? arr[j] : arr[j + 1];
//		arr[j + 1] = max;
//	}
//	cout << i << " non-positive numbers were entered"<<endl;
//	cout << "the smallest number is" << -max << endl;
//
//}
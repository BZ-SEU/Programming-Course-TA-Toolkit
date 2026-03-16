//#include<iostream>
//#include<iomanip>
//using namespace std;
//int main() {
//	char input;
//	int number;
//	cout << "请输入中间的字母" << endl;
//	cin >> input;
//	char arr1[]{ 'a','b','c','d','e'};
//	char arr2[]{ 'A','B','C','D','E'};//用两个数组，将字母对应成数字，实现大小写转化
//	for (int i = 0;i <= 4;i++) {    //字母递增
//		if (arr1[i] == input || arr2[i] == input) number = i + 1;
//	}
//	for (int x = 1;x <= number;x++) {
//		for (int y = 0;y <= number;y++) {
//			if (y > number-x ) cout << setw(4) << arr2[x - 1];
//			else cout << ' '<<' ';
//		}
//		cout << endl;
//	}
//	for (int a = number - 1;a > 0;a--) {    //字母递减
//		for (int b = 0;b <= number;b++) {
//			if (b > number - a) cout << setw(4) << arr2[a - 1];
//			else cout << ' '<<' ';
//		}
//		cout << endl;
//	}
//}
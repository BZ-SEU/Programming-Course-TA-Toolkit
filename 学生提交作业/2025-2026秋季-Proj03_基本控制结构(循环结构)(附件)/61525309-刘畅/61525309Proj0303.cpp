#include<iostream>
#include<vector>
using namespace std;
int main() {
	vector<int>arr;
	int num = 0, count = -1;
	cout << "请输入一组非正整数：" << endl;
	while (true) {
		if (num <= 0) {
			cin >> num;
		}
		else if (num == 1) {
			break;
		}
		else {
			cout << "输入错误" << endl;
			break;
		}
		count += 1;
		arr.push_back(num);
	}
	cout << "非正整数的个数为：" << count << endl;
	int i = 0;
	int min1, min2;//定义最小值min1，次小值min2
	if (arr[0] <= arr[1])
		min1 = arr[0], min2 = arr[1];
	else
		min1 = arr[1], min2 = arr[0];
	for (i = 2;i < arr.size() ;i++) {
		if (arr[i] <= min1) {
			min2 = min1;
			min1 = arr[i];
		}
		else if (arr[i] <= min2)
			min2 = arr[i];
		else
			continue;
    }
	cout << "最小的数为：" << min1 << min2 << endl;
    return 0;
}
#include<iostream>
#include<iomanip>
#include<cmath>
using namespace std;

void split(int num, int freq[]) {
	int arr[10] = { 0 };
	int count = 0;
	int b = num;
	while (b > 0) {
		int a = b % 10;
		arr[a] += 1;
		b /= 10;
	}
	for (int i = 0; i < 10; i++) {
		freq[i] = arr[i];
	}
}
int main() {
	//检查输入的数据合法性
	cout << "请输入一个正整数：";
	int a;
	int count = 0;
	int freq[10] = { 0 };
	bool judge = true;
	while (judge) {
		cin >> a;
		if (a >= 0 && a % 1 < 1e-10 && a != 0) {
			judge = false;
		}
		else {
			cout << "请重新输入,而非零或负数：";
		}
	}
	split(a, freq);
	cout << "频度统计结果：" << endl;
	for (int i = 0; i < 10; i++) {
		if (freq[i] != 0) {
			cout << right << setw(4) << i << right << setw(4) << freq[i] << endl;
			count++;
		}
		else {
			continue;
		}
	}
	//获得最大组合
	int max = 0;
	for (int i = 9; i >= 0; i--) {
		if (freq[i] != 0) {
			max += pow(10, count - 1) * i;
			count--;
		}
	}
	cout << "最大组合为：" << right << setw(4) << max;

	return 0;
}
//思路:(1)获得各位数字出现频率(不断除以10取10的余)
//     (2)检查数据合法性，采用while循环＋一个bool
//     (3)记录组合的位数，从9开始递减，不断相乘再相加
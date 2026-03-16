#include<iostream>
using namespace std;
void split(int num, int freq[]);
int main() {
	int num = 0;
	cout << "请输入一个正整数,位数不限："<<endl;
	cin >> num;
	if (num <= 0) {
		cout << "请输入正整数，而非0或者负数" << endl;
	}
	int freg[10] = { };
	split(num, freg);
	cout << num << endl;
	cout << "频度统计结果:" << endl;
	for (int i = 0; i <= 9; i++) {
		if (freg[i] > 0) {
			cout << i << "          " << freg[i] << endl;
		}
	}
	// 组合最大无重复数字的设计思路：
    // 1. 从9到0逆序遍历（优先选择更大的数字，保证结果最大）
    // 2. 只要数字出现次数>0（freq[i]>0），就将其拼接到结果中
    // 3. 每个数字仅拼接一次（因题干要求“没有重复数字”，存在即选一次
	int Max = 0;
	for (int i = 9; i >= 0; i--) {
		if (freg[i] > 0) {
			Max = Max * 10+i;
		}
	}
	cout << Max << endl;
	return 0;
}
void split(int num, int freq[]) {
	while (num) {
		int digit = num % 10;
		freq[digit]++;
		num /= 10;
	}
}
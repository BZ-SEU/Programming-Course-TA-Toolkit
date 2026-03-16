#include<iostream>
#include<cmath>
using namespace std;
void split(int num, int freq[]) {
	for (int i = 0; i < 10; i++) {
		freq[i] = 0;
	}
	if (num == 0) {
		freq[0] = 1;
		return;
	}
	while (num > 0) {
		int digit = num % 10;
		freq[digit]++;
		num /= 10;
	}
}
int combineMaxnumber(int freq[]) {
	int result = 0;
	for (int digit = 9; digit >= 0; digit--) {
		if (freq[digit] > 0) {
			result = result * 10 + digit;    //最大：从9开始依次检查 没有重复：只考察是否出现即是否大于0，不考虑出现次数
		}
	}
	return result;
}
int main() {
	int num;
	cout << "请输入一个大于0的整数，位数不限： " << endl;
	while (true) {
		cin >> num;
		if (num <= 0) {
			cout << "请输入正数，而非0或负数：" << endl;
		}
		else {
			break;
		}
	}
	int freq[10];
	split(num, freq);

	cout << "频数统计结果：" << endl;
	for (int i = 0; i < 10; i++) {
		if (freq[i] > 0) {
			cout << i << " " << freq[i] << endl;
		}
	}

	int maxNumber = combineMaxnumber(freq);
	cout << "组合后的最大数为：" << maxNumber << endl;
	return 0;
}
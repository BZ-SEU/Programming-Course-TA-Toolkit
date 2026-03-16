//频数统计&&最大组合
#include<iostream>

using namespace std;

void split(int num, int freq[10]) {//定义函数统计各数字出现的次数，存储在数组 freq 中
	int n{ 0 };
	int spnum{ 0 };
	while (num > 0) {
		spnum = num % 10;
		freq[spnum]++;
		num /= 10;
	}

}
int main() {
	int integer, max{ 0 };
	int freq[10] = { 0 };
	cout << "请输入一个大于0的整数，位数不限：" << endl;
	cin >> integer;
	while (integer <= 0) {
		cout << "请输入正数，而非0或负数：" << endl;
		cin >> integer;
	}
	cout << "频度统计结果：" << endl;
	split(integer, freq);
	for (int i = 0; i < 10; i++) {//输出各数字频数，频数为0不输出
		if (freq[i] > 0) {
			cout << i << "     " << freq[i] << endl;
		}
	}
	for (int i = 9; i > -1; i--) {//组合并输出最大数
		if (freq[i] > 0) {
			max = max * 10 + i;
		}
	}
	cout << "组合的最大数为：" << max << endl;
}
//思路：从9开始递减遍历0-9的频数，频数＞0则先放在第一位，然后继续递减遍历，每次加入数字前都先将原数字*10以升高位数，最后得到最大数
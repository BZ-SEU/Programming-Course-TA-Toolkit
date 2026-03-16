#include<iostream>
#include<iomanip>
using namespace std;

void split(int num, int freq[]) {
	//初始化
	for (int i = 0; i < 10; ++i) {
		freq[i] = 0;
	}

	//进行拆分并统计出现次数
	while (num > 0) {
		int digit = num % 10;
		freq[digit]++;
		num /= 10;
	}
}

int main() {
	int num = 1;
	int freq[10] = {};
	cout << "请输入一个大于0的整数, 位数不限: ";
	cin >> num;
	while (true) {
		if (num > 0) break;
		else { cout << "请输入正数, 而非0或负数: " << endl; }
	}

	//调用split函数统计频率
	split(num, freq);

	//输出频率统计结果
	cout << "频率统计结果: " << endl;
	for (int i = 0; i < 10; ++i) {
		if (freq[i])
			cout << i << setw(8) << freq[i] << endl;
	}

	// 组合生成最大无重复数字
   /* 设计思路：
	  1. 要生成“最大”的数，需优先选择大的数字；
	  2. 要“无重复”，每个数字仅取一次（只要出现过至少1次）；
	  3. 因此从9到0遍历频率数组，若当前数字出现次数≥1，则将其加入结果。
	  4. 在输出时不加空格即可完成组合
   */
	cout << "组合后的最大数为：";
	for (int i = 9; i >= 0; --i) {
		if (freq[i]) {
			cout << i;
		}
	}
	cout << endl;

	return 0;
}
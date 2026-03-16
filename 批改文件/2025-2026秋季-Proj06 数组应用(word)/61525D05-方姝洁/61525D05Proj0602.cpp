#include<iostream>
#include<iomanip>
using namespace std;

void split(long num, int freq[]) {
	int n;
	
	for (int i = 0; i < 10; i++) {
		freq[i] = 0;
	}
	while (num > 0) {
		n = num % 10;
		freq[n] += 1;//列表第n项代表数字n频数
		num /= 10;
	}
}

int main() {
	long num{-1};
	cout << "请输入一个大于0的整数，位数不限：" << endl;
	cin >> num;
	while (num <= 0) {
		cout << "请输入正数，而非0或负数：" << endl;
		cin >> num;
	}
	int freq[10];
	split(num, freq);
	cout << "频度统计结果：" << endl;
	for (int j = 0; j < 10; j++) {
		if (freq[j] > 0){
			cout << j << setw(6) << freq[j] << endl;
		}
	}
	cout << "组合后的最大数为：";
	for (int j = 9; j >=0; j--) {
		if (freq[j] > 0) {
			cout << j;
		}
	}
}
//最大没有重复的数字是由所有出现的数字无重复降序排列形成的，所以只要将列表中频数大于0的倒序输出即可。
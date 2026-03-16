#include<iostream>
#include<iomanip>
#include<cmath>
using namespace std;
void split(int num, int freq[]) {
	while (num) {
		int a = num % 10;
		switch (a) {
		case 0:freq[0]++;break;
		case 1:freq[1]++;break;
		case 2:freq[2]++;break;
		case 3:freq[3]++;break;
		case 4:freq[4]++;break;
		case 5:freq[5]++;break;
		case 6:freq[6]++;break;
		case 7:freq[7]++;break;
		case 8:freq[8]++;break;
		case 9:freq[9]++;break;
		default:break;
		}
		num /= 10;
	}
}
int main() {
	double num;
	cout << "请输入一个大于0的整数，位数不限：";
	cin >> num;
	if (num <= 0 || num != 1.0 * (int)num) {
		cout << "请输入正整数，而非0或负数：";
		return 0;
	}
	int freq[100000] = {0};
	split((int)num, freq);
	cout << "频度统计结果：" << endl;
	int maxnum=0;
	int j = 0;
	for (int i = 0;i <= 9;i++) {
		if (freq[i]) {
			maxnum += i*pow(10, j);//在频率数组中，越靠后的数越大，只需将没有重复的数字颠倒排序即可
			cout << i << setw(6) << freq[i] << endl;
			j++;
		}
	}
	cout << "组合后的最大数为：" << maxnum;
}

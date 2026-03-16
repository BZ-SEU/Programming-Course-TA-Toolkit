#include<iostream>
using namespace std;
void split(int num, int freq[]) {
	int i;
	while(num>0) {
		int c = num % 10;
		num = num / 10;
		freq[c] += 1;
	}
	for (i = 0; i <= 9; i++) {
		if (freq[i] != 0) {
			cout << i << "   " << freq[i] << endl;
		}
	}
}
int main() {
	int num;
	cout << "请输入一个大于0的整数:";
	cin >> num;
	while (num <= 0) {
		cout << "请重新输入大于0的整数！";
		cin >> num;
	}
	int freq[10] = { 0 };
	split(num, freq);
	return 0;
}//输入整数不能超过int的最大值
//方案：i从9开始递减遍历freq数组，当freq[i]不等于0时，将freq[i]插入一个新数组第一位，然后freq[i]-1;
//直到freq[i]=0, i减1；
//最后一位一位输出新生产的数组 
// 怎么没有最大的整数？

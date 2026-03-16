#include<Iostream>
using namespace std;
void split(int num, int freg[]) {
	for (int i = 0; i < 10; i++) {
		freg[i] = 0;
	}
	while (num > 0) {
		int digit = num % 10;
		freg[digit]++;
		num = num / 10;
	}
}
int main() {
	int num;
	int freg[10] = { 0 };
	cout << "请输入一个大于0的整数，位数不限：";
		while(true){
		cin >> num;
		if (num > 0) break;
		else {
			cout << "请输入正数，而非0或负数！" << endl;
		}
	}
	split(num, freg);
	cout << "频度统计结果：" << endl;
	for (int i = 0; i < 10; i++) {
		if (freg[i] > 0) {
			cout << i << ":" << freg[i] << endl;
		}
	}
	int arr[] = { 0 };
	cout << "组合后的最大数为:";
	for (int i = 9; i >= 0; i--) {
		if (freg[i] > 0) {
			cout << i;
		}
	}
	cout << endl;
	return 0;
	//设计思路：从高到低遍历9到0的所有数字，每个数字只要出现过一次及以上，就取一次输出，最终就可以得到最大的数字
}
//另一个思路：可以把出现过的数字先进行去重，再把这些数存储到一个新的数组当中
//对数组进行排序，这里可以采用降序。利用表达式（即10的几次方乘上对应数），即可求得所求数的最大值
//对一个输入的正整数，统计拆分后各数字的出现频度
// 重新拼接为没有重复数字的最大数
#include<iostream>
using namespace std;
#include<iomanip>

void split(int& num, int freq[]) {

	//统计输入数字的位数
	int n = 0, i = num;
	int chushu = 10, num0;
	while (i != 0) {
		i = i / 10;
		n++;
	}

	//计算每个数字出现的频度
	for (int j = n - 1; j >= 0; j--) {
		num0 = (num % chushu) / (chushu / 10);
		int basic[10] = { 0,1,2,3,4,5,6,7,8,9 };
		for (int k = 0; k <= 9; k++) {
			if (num0 == k) {
				freq[k]++;
				break;
			}
		}
		chushu = chushu * 10;
	}
}

//进行输入输出
int main() {

	//输入数据并确保输入正数
	cout << "请输入一个大于0的整数，位数不限：" << endl;
	int num, input = 0;
	while (input <= 100) {
		cin >> num;
		if (num <= 0) {
			cout << "请输入正数，而非0或负数：" << endl;
		}
		else break;
		input++;
	}

	//计算并输出频度
	int freq[10] = { 0,0,0,0,0,0,0,0,0,0 }, max = 0, cheng = 1;
	split(num, freq);
	cout << "频度统计结果：" << endl;

	//合成最大没有重复的数字并输出
	for (int i = 0; i <= 9; i++) {
		if (freq[i] != 0) {
			cout << i << setw(5) << freq[i] << endl;
			max = max + cheng * i;
			cheng = cheng * 10;
		}
	}
	cout << "组合后的最大数为：" << max;
}

//设计思路：根据频度是否为0来确认有哪些数字，根据从小到大排序。
// 将每个存在的数乘10的i次方，i的值取决于该数在所有存在的数中排第几。
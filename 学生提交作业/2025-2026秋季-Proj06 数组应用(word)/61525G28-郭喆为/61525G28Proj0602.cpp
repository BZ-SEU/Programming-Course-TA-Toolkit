#include<iostream>
using namespace std;
void split(int num, int feq[]) {
	while (num > 0) {
		int a = num % 10;
		//存储数据
		switch (a) {
		case 0:feq[a] +=1; break;
		case 1:feq[a] +=1; break;
		case 2:feq[a] +=1; break;
		case 3:feq[a] +=1; break;
		case 4:feq[a] +=1; break;
		case 5:feq[a] +=1; break;
		case 6:feq[a] +=1; break;
		case 7:feq[a] +=1; break;
		case 8:feq[a] +=1; break;
		case 9:feq[a] +=1; break;
		}
		num /= 10;
	}
}
	int main() {
		int num;
		int feq[10] = { 0,0,0,0,0,0,0,0,0,0 };//初始化数组
		cout << "请输入一个大于0的整数，位数不限：" << endl;
		do {
			cin >> num;
			if (num <= 0) {
				cout << "请输入正数，而非0或负数：" << endl;
				continue;
			}
			else break;
		} while (1);
			split(num, feq);
			cout << "频度统计结果" << endl;
		for (int i = 0; i <= 9; i++) {
			if (feq[i] != 0) {
				cout <<i<<"    "<< feq[i] << endl;
			}
		}
		//组合最大数，由9到0依次组合所得的数即为最大数
		int sum = 0;
		for (int j = 9; j >= 0; j--) {
			if (feq[j] > 0) {
				sum = sum * 10 + j;
			}
		}cout << "组合后的最大数为：" << sum << endl;
	}
	

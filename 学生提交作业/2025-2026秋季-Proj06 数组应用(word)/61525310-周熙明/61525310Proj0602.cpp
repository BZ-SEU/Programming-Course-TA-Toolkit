#include<iostream>
using namespace std;
void split(unsigned long long num, int freq[],int& t) {
	t = 0;
	while( num!=0) {
		freq[t] = num % 10;
		num = num / 10;
		t++;
	}
}//大于1.8e20时溢出，因此最多处理十九位任意整数

int main() {
	unsigned long long num;
	cout << "请输入一个大于0的整数，位数不限:" << endl;
	while (true) {
		cin >> num;
		if (num > 0)
			break;
		else {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout<<"请输入正数，而非0或负数:" << endl;
		}
	}
	int freq[19], t;
	split(num, freq, t);
	cout << "频度统计结果:" << endl;
	int times[10]{0,0,0,0,0,0,0,0,0,0};
	for (int i = 0; i < t; i++) {
		switch (freq[i]) {
		case 0:times[0]++; break; case 1:times[1]++; break; case 2:times[2]++; break; case 3:times[3]++; break; case 4:times[4]++; break;
		case 5:times[5]++; break; case 6:times[6]++; break; case 7:times[7]++;  break; case 8:times[8]++; break; case 9:times[9]++; break;
		}
	}
	for (int i = 0; i < 10; i++) {
		if (times[i] == 0)
			continue;
		cout << i << "        " << times[i]<<endl;
	}
	cout << "组合后的最大数为：";
	for (int i = 9; i >= 0; i--) {
		if (times[i] == 0)
			continue;
		cout << i;
	}//由大到小检测数字出现频率，为零不输出，不为零输出，最后拼成最大无重复数字
}
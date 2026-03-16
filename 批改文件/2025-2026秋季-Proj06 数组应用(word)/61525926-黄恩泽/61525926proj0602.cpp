#include <iostream>
#include <iomanip>
using namespace std;
void split(int num, int freq[]);

int main() {
	int num = 0;
	
	do {
		cout << "请输入正整数num:";
		cin >> num;
		continue;
	} while (num <= 0);
	
	int freq[10] = { 0,0,0,0,0,0,0,0,0,0 };
	split(num, freq);
	cout << "频度统计结果：" << endl;
	for (int i = 0; i <= 9; i++) {
		if (freq[i] == 0)
			continue;
		else {
			cout << i << setw(5) << freq[i] << endl;
		}
	}
	cout << "组合后的最大数为：";
	for (int i = 9; i >= 0; i--) {
		if (freq[i] == 0)
			continue;
		else
			cout << i;
	}

	return 0;
}

void split(int num, int freq[]) {
	int t = num;
	for (int i = 0; t >= 1; i++) {
		freq[t % 10]++;
		t = t / 10;
	}
}
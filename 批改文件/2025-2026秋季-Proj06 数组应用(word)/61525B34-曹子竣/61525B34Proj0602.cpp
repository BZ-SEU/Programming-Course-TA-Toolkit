#include <iostream>
#include<cmath>
using namespace std;

void split(int num, int freq[]) {
	int max = 0, count = 0;
		while(num>0){
		int digit = num % 10;
		freq[digit]++;
		num /= 10;
		}
		for(int i=0;i<10;i++){
			if(freq[i]>0){
				cout<<i<<"    "<<freq[i]<<endl;
				count++;
			}
		}
		//在设计没有重复数字时，我选择直接用j从9到0遍历，条件判断为“>0”，这样就与该数字出现次数无关而仅与是否出现有关了
		for (int j = 9; j >= 0; j--) {
			if (freq[j] > 0) {
				max += j * pow(10, count-1);
				count -= 1;
			}
		}
		cout << "组合后的最大数为：" << max << endl;
}
int main() {
	int num;
	cout << "请输入一个大于0的整数：";
	int freq[10] = { 0 };
	while (1) {
		cin >> num;
		if (num <= 0) {
			cout << "请输入正数，而非0或负数：" << endl;
			continue;
		}
		if (num > 0) {
			cout << "频度统计结果：" << endl;
			split(num, freq);
			break;
		}
	}
	return 0;
}
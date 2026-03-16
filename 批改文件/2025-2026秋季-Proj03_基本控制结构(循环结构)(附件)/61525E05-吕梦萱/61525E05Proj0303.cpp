//从键盘键入一组非正整数（≤0 的整数），统计非正整数的个数、最小的两个数。
//当键入1 时结束输入，输出统计结果。
#include<iostream>
#include<vector>
using namespace std;

int main() {
	//输入未知个数的一组非正整数
	vector<int>nums;
	int num;
	
	while (1) {
		cout << "请输入一个非正整数（输入1结束）：";
		cin >> num;
		if (num == 1) {
			break;
		}
		nums.push_back(num);		//! 非正整数无需存储
	}
	//统计输入非正整数个数
	int n = 0, i = 0;
	for (i; i < nums.size(); i++) {
		if (nums[i] <= 0) {
			++n;
		}
	}
	if (n != 0) {
		cout << "输入了" << n << "个非正整数" << endl;
	}

	//求输入整数中最小的两个数
	int min1 = 1, min2 = 1;
	int a = 0;
	for (i = 0; i < nums.size(); i++) {
		if (nums[i] < min1) {
			min1 = nums[i];
			a = i;
		}
	}
	for (i = 0; i < nums.size() && i != a; i++) {
		if (nums[i] < min2) {
			min2 = nums[i];
		}
	}

	//输出统计结果
	if (min1 == 1) {
		cout << "没有输入非正整数" << endl;
	}
	else if (min2 == 1) {
		cout << "最小的数是" << min1 << endl;
	}
	else if (min1 == min2) {
		cout << "最小的数是" << min1 << endl;
	}
	else {
		cout << "最小的数是" << min1 << endl;
		cout << "第二小的数是" << min2 << endl;
	}
}
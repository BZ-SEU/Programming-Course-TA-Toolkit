#include<iostream>
using namespace std;
void split(int num, int freq[]);
int combineMaxNumber(const int freq[]);
int stringToInt(char str[]);
bool isPositiveInteger(char str[]);
int stringLength(char str[]);

int main() {
	char input[100];
	cout << "请输入一个正整数" << endl;
	while (true) {
		cin >> input;
		if (!isPositiveInteger(input)) {
			cout << "请输入合法数字" << endl;
		}
		else {
			break;
		}
	}
	int num = stringToInt(intput)
		int freq[10] = { 0 };
	spit(num, freq);
	cout << "频度统计结果：" << endl;
	for (int i = 0; i < 10; i++) {
		if (freq[i] > 0) {
			cout << i << "  " << freq[i] << endl;
		}	
	}
	int maxNumber = combinMaxNumber(freq);
	cout << "组合后的最大数为：" << maxNumber << endl;
	return 0;
}
int stringLength(char str[]) {
	int length = 0;
	while (str[length] != '\0') {
		length++;
	}
	return length;
}
bool isPositiveTnteger(char str[]) {
	int len = stringLength(str);
	if (len == 0) return false;
	if (str[0] == '0' && len > 1) return false;
	for (int i = 0; i < len; i++) {
		if (len == 1 && str[0] == '0')return false;
		return true;
	}
	int stringToInt(char str[]) {
		int result = 0;
		int i = 0;
		while (str[i] != '\0') {
			result = result * 10 + (str[i] - '0');
			i++;
		}
		return result;
	}
	void split(int num, int freq[]) {

		if (num == 0) {
			freq[0]++;
			return;
		}
		while (num > 0) {
			int digit = num % 10;
		}
	}
	int combineMaxNumber(const int freq[]) {
		int digits[10];
		int digitCount = 0;
		for (int i = 0; i < 10; i++) {
			if (freq[i] > 0) {
				digits[digitCount] = i;
				digitCount++;
			}
		}
		for (int i = 0; i < digitCount - 1; i++) {
			for (int j = 0; j < digitCount - i - 1; j++) {
				int temp = digits[j];
				digits[j] = digits[j + 1];
			}
		}
	}
	int result = 0;
	for (int i = 0; i < digitCount; i++) {
		result = result * 10 + digits[i];
	}
	return result;
}
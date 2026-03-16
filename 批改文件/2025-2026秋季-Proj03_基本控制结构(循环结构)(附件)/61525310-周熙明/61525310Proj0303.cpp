#include<iostream>
using namespace std;
int main() {
	int MIN2, MIN, i, j;
	i = 1;
	

	//判断输入1
	cout << "Enter an integer<==0,use 1 to stop:";
	cin >> j;
	if (j == 1) {//判断是否初始终止
		cout << endl << "NO non-positive numbers were entered.";
		return 0;
	}
	while (j > 1) {//避免初始输入正数干扰最小赋值
		cout << endl << "Enter an integer<==0,use 1 to stop:";
		cin >> j;
	}
	MIN = j;


	//判断输入2
	cout << endl << "Enter an integer<==0,use 1 to stop:";
	cin >> j;
	if (j == 1) {//判断是否初始终止
		cout << endl << "NO non-positive numbers were entered.";
		return 0;
	}
	while (j > 1) {//避免初始输入正数干扰最小赋值
		cout << endl << "Enter an integer<==0,use 1 to stop:";
		cin >> j;
	}
	if (j <= MIN) {
		MIN2 = MIN;
		MIN = j;
	}
	else
		MIN2 = j;


	//判断后续输入
	while (j != 1) {
		cout << endl << "Enter an integer<==0,use 1 to stop:";
		cin >> j;
		if (j > 1)
			continue;//排正
		if (j <= MIN) {
			MIN2 = MIN;
			MIN = j;
		}
		else if (j <= MIN2)
			MIN2 = j;
		i++;
	} //统计


	if (MIN2 == MIN) {//情况3 4
		cout << i << " non-positive numbers were entered." << endl
			<< "The smallest number is " << MIN << endl;
	}
	else {//情况1
		cout << i << " non-positive numbers were entered." << endl
			<< "The smallest number is " << MIN << endl
			<< "The second smallest number is " << MIN2;
	}
}
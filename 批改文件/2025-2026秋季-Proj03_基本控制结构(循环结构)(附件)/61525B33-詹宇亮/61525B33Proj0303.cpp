//统计非正整数个数并求出最小的两个数
#include<iostream>
#include<limits>
using namespace std;

int main() {
	//初始化
	int i = 0, min1 = 1, min2 = 2, num = 0;

	//利用循环实现重复
	while (1) {
		cout << "Enter an integer<=0,use 1 to stop: ";
		cin >> num;

		// 输入检查：若输入非整数，处理错误(查资料解决的)
		if (cin.fail()) {
			cout <<'\n'<< "Invalid input! Please enter an integer." << endl;
			cin.clear();  // 清除错误标志
			// 忽略缓冲区中所有剩余字符，直到换行
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			return 1;
			continue;  // 重新循环，提示输入
		}

		if (num == 1)
			break;//利用break跳出循环
		if (num <= 0) {
			i++;
			if (num < min1) {
				//反复利用赋值求出最小的两个数
				min2 = min1;
				min1 = num;
			}
			else if (num < min2 && num != min1) {
				min2 = num;
			}
		}
	}

	//输出结果
	if (i == 0)
		cout << "No non-positive numbers were entered." << endl;
	else {
		//追加判断条件确保输出语句的语法正确
		cout << i << " " << "non-positive number" << (i > 1 ? "s " : " ") << "were entered." << endl;
		cout << "The smallest number is " << min1 << endl;
		if (i >= 2 && min2 != min1 && min2 <= 0) {
			//追加判断条件确保逻辑正确
			cout << "The second smallest number is " << min2 << endl;
		}
	}
	return 0;
}
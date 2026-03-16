#include <iostream>
using namespace std;

/*
1.	输入三个数，比较这三个整数的相等情况，输出比较结果。
*/
int main() {
	// 定义三个整数，并输入	
	int num1, num2, num3;
	cout << "Please enter three integers: ";
	cin >> num1 >> num2 >> num3;

	// 依次比较各个情况并作输出
	if (num1 == num2 && num1 == num3)
	{
		cout << "The three numbers you entered are equal." << endl;
	}
	else if (num1 == num2)
	{
		cout << "The first and second number you entered are equal." << endl;
	}
	else if (num1 == num3)
	{
		cout << "The first and third number you entered are equal." << endl;
	}
	else if (num2 == num3)
	{
		cout << "The second and third number you entered are equal." << endl;
	}
	else
	{
		cout << "The three numbers you entered are different." << endl;
	}

	return 0;
}
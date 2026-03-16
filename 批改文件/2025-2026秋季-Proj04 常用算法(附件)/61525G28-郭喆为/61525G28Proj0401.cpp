#include<fstream>
#include<iostream>
#include<iomanip>
#include<string>

using namespace std;
int main() {
	int count=0;
	ofstream ofile("res.txt");
	//判断num是否为素数
	for (int num = 2; num < 1000; num++) {
		bool a = true;
		for (int i = 2; i * i <= num; i++) {
			if (num % i == 0) { a = false; break; }
		}if (!a)continue;
		//用数组储存数据
		int num1 = 0;//计算反序数
		int c = num;
		while (c > 0) {
			num1 = num1 * 10 + c % 10;
			c = c / 10;
		}

		//判断反序数是否为素数
		bool a1 = true;
		for (int j = 2; j * j <= num1; j++) {
			if (num1 % j == 0) { a1 = false; break; }
		}if (!a1)continue;
		cout << num << " ";
		ofile << num << "  ";
		count++;


	}cout << endl << "1000以内可逆素数个数为" << count;
	ofile << endl << "1000以内可逆素数个数为" << count;
	ofile.close();




}
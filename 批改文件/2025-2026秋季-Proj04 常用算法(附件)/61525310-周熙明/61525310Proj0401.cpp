#include<iostream>
#include <fstream>
#include<iomanip>
int PN[12] = { 2,3,5,7,11,13,17,19,23,29,31,37 };		//? 不应给出素数，程序判断，不应定义全局量
int PN0[13] = { 2,3,5,7,11,13,17,31,37,71,73,79,97 };
int check(int n) {
	int i = 0;
	while (i <= 11) {
		if (n % PN[i] == 0)
			return 0;
		i++;
	}
	return 1;
}
int main() {
	using namespace std;
	ofstream ofile("res.txt");
	int j = 0;
	while (j<13) {
		ofile << setw(5) << PN0[j];
		cout << setw(5) << PN0[j];
		j++;
	}
	int i = 101,h;
	while (i <= 997) {
		h = (i % 10) * 100 + (i / 10 % 10) * 10 + i / 100;
		if (check(i) == 1 && check(h) == 1) {
			ofile << setw(5) << i;
			cout << setw(5) << i;
			j++;
		}
		i=i+2;
	}
	ofile << "一共有" << j << "个符合条件的质数" << endl;
	cout << "一共有" << j << "个符合条件的质数" << endl;

}
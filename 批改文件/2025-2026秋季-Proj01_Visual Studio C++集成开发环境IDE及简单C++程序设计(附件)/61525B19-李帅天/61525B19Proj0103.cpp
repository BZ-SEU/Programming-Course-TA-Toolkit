#include<iostream>
using namespace std;

int main()
{
	double r, area, volumn, mass;
	cout << "Enter r:"; // 你用英文输出了提示词，非常好。但是输入一般用input更合适。
	cin >> r;
	area = 4 * 3.14159 * r * r;
	volumn = 3.14159 * r * r * r * 4 / 3; // 这里重复用到了3.14159*r*r，可以考虑存到一个变量里
	mass = volumn * 7.8;
	cout << "Radius r:" << r << "  ;Ball surface area:" << area << "  ;Ball volumn:" << volumn << "  ;Ball mass:" << mass << endl; //这里多加几个空格或换行符，输出会更美观
	return 0;
}
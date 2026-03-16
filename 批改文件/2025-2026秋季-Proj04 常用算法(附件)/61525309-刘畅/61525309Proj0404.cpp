//宇宙密码
#include<iostream>
#include<fstream>
#include<vector>//运用动态数组
#include<cmath>
#include<ctime>//用于产生随机数
using namespace std;
int main() {
	int arr[6]{};
	int n, a, k;
	ifstream infile("data.txt");
	if (!infile.is_open()) {
		cerr << "无法打开文件data.txt进行读入！" << endl;
		infile.close();
		return 1;
	}
	ofstream outfile("password.txt");
	if (!outfile.is_open()) {
		cerr << "无法打开文件password.txt进行输出！" << endl;
		outfile.close();
		return 1;
	}
	infile >> n >> a >> k;
	if (n > 6)
		outfile << "输入的密码位数错误！" << endl;			//? 应退出代码执行
	//判断输入的a是否有前导0
	int count = 1;
	while (a / 10 != 0) {
		count++;
		a /= 10;
	}
	for (int i = 0;i <= count;i++)		//？ i<count
	{
		arr[6 - i] = a % 10;
		a /= 10;
	}
	for (int i = 0;i < 6 - count;i++)
		arr[i] = 0;
	for (int i = 0;i <= 5;i++) {
		if (arr[i] == 0)
			arr[i] = 10;
	}
	srand((unsigned int)time(NULL));
	bool modified[6] = { false };
	int yixiugai = 0;
	for (int t = 0;t <= 6;t++) {
		while (yixiugai < t) {
			int idx = rand() % 6;		//？随机枚举？ 
			if (!modified[idx]) {
				arr[idx] = arr[idx] + pow(-1, rand() % 2);
				yixiugai += 1;
			}
		}
		for (int i = 0;i < 6;i++) {
			if (arr[i] == 11)
				arr[i] = 1;
			if (arr[i] == 10)
				arr[i] = 0;
		}//修改
		for (int i = 0;i < 6;i++) {
			if (arr[i] == 11)
				arr[i] = 1;
			if (arr[i] == 10)
				arr[i] = 0;
		}
		int count1 = 0;
		for (int i = 0;i < 6;i++) {
			if (arr[i] = 0)
				count1++;
			if (arr[i] != 0)
				break;
		}
		for (int i = count1;i <= 5;i++) {
			outfile << arr[i];
			if (i == 5)
				outfile << endl;
		}
	}
	outfile.close();
	return 0;
}//目前想不出来如何输出所有可能的情况，老师帮忙看看
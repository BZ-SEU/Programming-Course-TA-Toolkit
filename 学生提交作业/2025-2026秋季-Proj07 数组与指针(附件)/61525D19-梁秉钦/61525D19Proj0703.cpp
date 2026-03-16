#include<iostream>
#include<fstream>
using namespace std;
struct person 
{
	int num;//报名号
	int score;//笔试分数
};

void print(person* parr, int n){
	cout << "Applicants:" << endl;
	for (int i = 0; i < n; i++) {
		cout << (parr + i)->num << " " << (parr + i)->score << endl;
	}
	cout << "----------------------";
	cout << endl;
}


int scoreline(person* parr, int n, int m)
{
	int pass = int(double(m) * 1.5);
	if (pass > n) 
	{
		return -1;
	}
	//冒泡排序
	for (int i = 0; i < n; i ++) {
		for (int j = 0; j < n - i - 1; j ++) {
			if ((parr + j)->score < (parr + j + 1)->score) {
				int a= (parr + j)->score;
				(parr + j)->score = (parr + j + 1)->score;
				(parr + j + 1)->score = a;
				int b = (parr + j)->num;
				(parr + j)->num = (parr + j + 1)->num;
				(parr + j + 1)->num = b;
			}
		}
	}
	return (parr + pass - 1)->score;
}


int main() 
{

	ifstream fin("D:\\C++作业\\Project07\\volunteer-testcases\\volunteer1.in");
	if (!fin.is_open()) {
		cout << "错误：无法打开文件！请检查路径是否正确。" << endl;
		return 1;
	}

	int n, m;
	fin >> n >> m;
	person* parr = new person[n];
	for (int i = 0; i < n; i++) {
		fin >> (parr + i)->num >> (parr + i)->score;
	}
	fin.close();

	
	/*int n, m;
	cin >> n >> m;
	person* parr = new person[n];
	for (int i = 0; i < n; i++) {
		cin >> (parr + i)->num >> (parr + i)->score;
	}*/
	print(parr, n);
	int score = scoreline(parr, n, m);
	int pass = int(double(m) * 1.5);
	while ((parr + pass)->score >= score) {
		pass++;
	}
	
	cout << score << " " << pass << endl;
	for (int i = 0; i < pass; i++) {
		cout << (parr + i)->num << " " << (parr + i)->score << endl;
	}

	delete[]parr;
	return 0;
}

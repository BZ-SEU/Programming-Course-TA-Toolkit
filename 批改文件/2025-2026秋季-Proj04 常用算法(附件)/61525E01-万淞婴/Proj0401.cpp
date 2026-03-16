#include<iostream> // 代码文件命名格式不正确！
#include<vector>
#include<cmath>
#include<fstream>
using namespace std;

int F(int i) {
	int n = 0;
	vector<int>nums;
	int sum = 0;
	while (i > 0) {
		nums.push_back(i % 10);
		i /= 10;
		n++;
	}
	for (int j = 0; j < n; j++) {
		sum += nums[j] * pow(10, n-j-1);
	}
	return sum;
}

int Prime(int j) {
	int sum = 0;
	for (int i = 2; i <= j / 2; i++) {
		if (j % i == 0) {
			sum = 1;
			break;
		}
		else {
			sum = 0;
		}
		
	}
	return sum;
}

int main() {
	int a=1;
	int count = 0;
	ofstream ofile;
	ofile.open("res.txt");
	for (a = 2; a <= 1000; a++) {
		if (Prime(a) == 0 && Prime(F(a)) == 0) {
			count += 1;
			cout << a<<"   ";
			ofile << a << "   ";
		}
	}
	cout << endl << "总共" << count << "个";
	ofile << endl << "总共" << count << "个";
	ofile.close();
	return 0;
}

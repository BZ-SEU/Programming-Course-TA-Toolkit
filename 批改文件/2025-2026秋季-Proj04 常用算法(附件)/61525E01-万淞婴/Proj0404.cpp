#include<iostream>
#include<vector>
#include<cmath>
#include<set>
#include<fstream>
using namespace std;
int F(int a) {
	int count = 0;
	while (a > 0) {
		count++;
		a /= 10;
	}
	return count;
}
int main() {
	ifstream ifile;
	ifile.open("data.txt");
	if (!ifile) {
		cout << "file open error!\n";
		return 1;
	}
	ofstream ofile;
	ofile.open("password.txt");
	int n, a, k;//原密码位数，原密码，最大变化个数
	//cin >> n >> a >> k;
	while (1) {
		ifile >> n >> a >> k;										   
		if (ifile.eof() != 0) break;
	}
	int b = a;
	int i,h,j,m;
	vector<int>nums;
	for (h = 0; h < n - F(a); h++) {
		nums.push_back(0);
	}
	if (F(b) != 1) {
		for (int x = F(a) ; x >= 1; x--) {
			m = pow(10, x - 1);
			nums.push_back(a / m);
			a = a % m;
		}
	}
	else {
		nums.push_back(a);
	}

	int total = pow(3, n);
	vector<int>result;
	for (int mask = 0; mask < total; mask++) {
		vector<int> copy(nums);
		int constmask = mask;
		int count = 0;
		int sum = 0;
		for (int i = 0; i < n; i++) {
			int change = constmask % 3;
			constmask /= 3;
			if (change != 0) count++;
			if (count > k) break;
			if (change == 1) {
				copy[i] = (copy[i] + 1) % 10;
			}
			else if (change == 2) {
				copy[i] = (copy[i] + 9) % 10;
			}
		}
		for (int d = 0; d < n; d++) {
			sum = sum + copy[d] * static_cast<int>(pow(10, n - d - 1));
		}
		result.push_back(sum);
	}
	set<int>ultimate(result.begin(), result.end());
	result.assign(ultimate.begin(),ultimate.end());
	for (int num : ultimate) {
		cout << num << endl;
		ofile << num << endl;
	}
	ofile.close();
	ifile.close();
}
// 很厉害啊很厉害
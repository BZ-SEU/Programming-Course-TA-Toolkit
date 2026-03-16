#include<iostream>
#include<vector>
#include<fstream>

using namespace std;
void Sort(vector<int> zlocation,int length) {
	bool bswap = true;
	for (int i = 1; i <= length - 1 && bswap; i++) {
		bswap = false;
		for (int j = 0; j < length - i; j++) {
			if (zlocation[j] > zlocation[j + 1]) {
				bswap = true;
				int t = zlocation[j];
				zlocation[j] = zlocation[j + 1];
				zlocation[j + 1] = t;
			}
		}
	}
}

void Result(int n, int h, int r, int x[],int y[],int z[]) {
	vector<int>zlocation;
	for (int i = 0; i < n; i++) {
		zlocation.push_back(z[i]);
	}
	Sort(zlocation, n);
	vector<int> znew(zlocation);
	if (znew[0] - r > 0|| h-znew[n - 1]-r> 0) {
		cout << "No" << endl;
	}
	else {
		bool flag = true;
		for (int i = 1; i <= n - 1; i++) {
			if ((x[i] - x[i - 1]) * (x[i] - x[i - 1]) + (y[i] - y[i - 1]) * (y[i] - y[i - 1]) + (z[i] - z[i - 1])* (z[i] - z[i - 1]) >4* r * r) {
				flag = false;
				break;
			}
		}
		if (flag) {
			cout << "Yes"<<endl;
		}
		else { cout << "No" << endl; }
	}

}
int main() {
	ifstream ifile;
	int T;
	ifile.open("Jerry.in.txt");
	if (!ifile) {
		cout << "file open error!\n";
		return 1;
	}
	ifile >> T;
	int n, h, r;
	int x[1000], y[1000], z[1000];
	while (T >0) {
		T -= 1;
		ifile >> n >> h >> r;
		for (int i = 0; i < n; i++) {
			ifile >> x[i] >> y[i] >> z[i];
		}
		Result(n, h, r, x, y, z);
	}
	ifile.close();
	return 0;
}
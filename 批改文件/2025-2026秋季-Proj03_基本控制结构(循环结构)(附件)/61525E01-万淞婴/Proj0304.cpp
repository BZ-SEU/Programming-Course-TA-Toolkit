#include<iostream>

using namespace std;

long long D(long long f, long long q) {

	long long r = f % q;
	while (f % q != 0) {
		f = q;
		q = r;
		r = f % q;
	}
	return q;
}
static long long G(long long i) {
	if (i == 1 || i == 2) return 1;
	else return G(i - 2) + G(i - 1);
}

int main() {
	int n;
	cout << "请输入一个数"; 
	cin >> n ;
	long long s = 1;
	long long z = 0;
	if (n >= 17) {
		cout << "请输入更小的数";
	}
	else{
		for (int i = 2; i < n; i++) {

			z = z * G(i) + G(i + 1) * s;		//? 可能溢出 
			s = s * G(i);
			if (i % 2 == 0) {
				cout << endl;
			}
			
			if (D(s, z) == 1) {
				cout <<  z << "/" ;
				cout << s << "   ";
			}
			else {
				long long mu = s / D(s, z);
				long long zi = z / D(s, z);
				cout << zi << "/" ;
				cout << mu << "   ";
			}
		}
	}
	
}

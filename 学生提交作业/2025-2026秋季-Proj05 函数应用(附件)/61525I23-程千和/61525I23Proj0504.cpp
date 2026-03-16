#include <iostream>
using namespace std;
void Primefactor(int n, int j) {
	if (n <= 1) {
		return;
	}
	for (int i = j; i <= n; i++) {
		if (n % i == 0) {
			cout <<"\t" << i;
			Primefactor(n / i, i);
			return;
		}
	}

}
int main() {
	int arr[5] = { 1, 29, 78, 224, 323 };
	for(int i = 0; i < 5; i++) {
		cout << arr[i] << ":";
		Primefactor(arr[i], 2);
		cout << endl;
	}
	return 0;
}
//Q&A:
//a) It's not nessesary to verify is prime or not before calling the function, because the algorithm test factor from small to large,and all of composite numbers is larger than its prime factor ,so it will be broken down when it comes to its factor.  
//b) Replace "\t" to "*".
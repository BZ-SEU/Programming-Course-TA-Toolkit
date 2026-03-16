#include<iostream>
#include<vector>
using namespace std;

int F(int x) {
	int sum = 0;
	if (x == 1) return 1;
	std::vector<int>saved(x, -1);
	if ( saved[x - 1] == -1) {  
		saved[x - 1] = F(x - 1) * x;
	}
	return saved[x - 1];
}
int main() {
	int n;
	std::cout << "input";
	std::cin >> n;
	int sum = 0;
	int t = 1;
	std::cout << "sum=";
	int x=0;
	for (int i = 1; i <= n; ++i) {
		
		
		for (int j = 1; j <= i; ++j) {
			
			
			if (j != n) {
				std::cout << j << "!+";
			}
			else {
				std::cout << j << "!";
			}
		   
		}
		sum += i * F(n +1 - i);
		
	}
	std::cout << "=" << sum<<std::endl;
}
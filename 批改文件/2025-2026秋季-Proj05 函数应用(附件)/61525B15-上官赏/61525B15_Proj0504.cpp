//质因子
#include <iostream>

void Primefactor(int n, int j);

int main() {
	int arr[5] = { 1,29,78,224,323 };
	for (int i = 0; i <= 4; i++) {//对arr内每个数进行挨个检查
		std::cout << arr[i] << ": " << '\t';
		Primefactor(arr[i], 2);
		std::cout << std::endl;
	}

	return 0;
}

void Primefactor(int n, int j) {
	if (n == 1) {//n==1时直接返回
		return;
	}
	else {//n>=2
		if (!(n % j)) {//n能够被j整除时
			std::cout << j << '\t';
			Primefactor(n / j, j);
		}
		else {//n不能被j整除
			Primefactor(n, j + 1);
		}
	}
}

/*
a)不需要添加判定素数的过程，因为：
每次分解都是从2开始，即使有非素数因子也会被拆成最简因子，即素数因子
b)
这样修改：将n能被j整除后的代码改成这样
			if (n / j == 1) {//最后一段不会加 * 
				std::cout << j;
			}
			else std::cout << j << " * ";
设计思路就是：让每次输出j后也输出一个 * ，但是在最后一次输出j的时候不输出
*/
#include<iostream>

void YHtriangle(int line_num) {
	int arr[100][100];
	for (int i = 0; i < line_num; i++) {
		for (int j = 0; j <= i; j++) {
			if (j == 0 || j == i) {
				arr[i][j] = 1;
			}
			else {
				arr[i][j] = arr[i - 1][j - 1] + arr[i - 1][j];
			}
		}
	}
	for (int i = 0; i < line_num; i++) {
		for (int j = 0; j <= i; j++) {
			std::cout << arr[i][j] << '\t';
		}
		std::cout << std::endl;
	}
}
	
int main() {
	std::cout << "请输入要输出的杨辉三角行数:";
	int num;
	std::cin >> num;
	YHtriangle(num);
	return 0;
}
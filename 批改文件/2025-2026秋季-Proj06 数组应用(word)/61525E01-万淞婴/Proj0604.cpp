#include<iostream>
using namespace std;
void printPascalTriangle(int numRows) {
	int triangle[10][10];
	for (int i = 0; i < numRows; i++) {
		for (int j = 0; j <= i; j++) {
			if (j == 0 || j==i) {
				triangle[i][j] = 1;
			}
			else {
				triangle[i][j] = triangle[i - 1][j - 1] + triangle[i - 1][j];
			}
		}
	}
	for (int i = 0; i < numRows; i++) {
		for (int j = 0; j <= i; j++) {
			cout << triangle[i][j] << " ";
		}
		cout << endl;
	}
}
int main(){
	int numRows = 5;
	printPascalTriangle(numRows);
	return 0;
}

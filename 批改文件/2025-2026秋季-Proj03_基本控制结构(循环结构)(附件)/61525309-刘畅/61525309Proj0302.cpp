#include<iostream>
using namespace std;
int main() {
	char shuru;
	cout << "请输入一个字母：";
	cin >> shuru;
	//统一为大写
	char daxie = toupper(shuru);
	int i,j,k;
	//输出上部分
	for (i = 0;i <= (daxie - 'A');i++) {
		for (j = 0;j <= (daxie - 'A')-i;j++) {
			cout << " ";
		}
		for (k = 0;k <= i;k++ ){
			cout << (char)('A'+i)<<" ";
		}
		cout << endl;
     }
	//输出下部分
	for (i = 1;i <= (daxie - 'A');i++) {//"daxie-'A'"表示第daxie-A+1个字母
		for (j = 0;j <= i ;j++) {
			cout << " ";
		}
		for (k = 0;k <= (daxie - 'A')-i;k++) {
			cout << (char)('A' + i) << " ";
		}
		cout << endl;
     }

	return 0;

}
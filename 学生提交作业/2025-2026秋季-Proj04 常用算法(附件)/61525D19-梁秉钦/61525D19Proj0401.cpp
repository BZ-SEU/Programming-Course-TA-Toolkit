#include<iostream>
#include<fstream>
using namespace std;

int main() {

	int a[1000], b[1000];
	int count = 0, sum = 0, Count = 0;
	cout << "1000以内的可逆素数有："<< endl;
	//判断素数，存入数组
	for (int j = 2; j < 1001; j++) {
		bool judge1 = true;
		for (int i = 2; i*i <=j ; i++) {
			if (j % i == 0) {
				judge1 = false;
				break;
			}
		}
		if (judge1) {
			a[count] = j;
			count++;
		}
	}
	//反转
	for (int k = 0; k < count; k++) {
		int num = a[k];
		int reserved = 0;
		while (num > 0) {
			reserved = reserved * 10 + num % 10;
			num = num / 10 ;
		}
		b[k] = reserved;
	}
	//判断反转后是否为素数,同时创建文件流
	ofstream ofile1("res.txt");
	if (!ofile1.is_open()) {
		cout << "\n错误：无法创建res.txt文件" << endl;
		return 1;
	}
	ofile1 << "1000以内的可逆素数有：" << endl;
	for (int k = 0; k < count; k++) {
		bool judge = true;
	    for (int i = 2; i*i <= b[k]; i++) {
		    if (b[k] % i == 0) {
			    judge = false;
		    }
	    }
	    if (judge) {
		    Count++;
		    std::cout << a[k] << ' ';
			ofile1 << a[k] << ' ';
	    }
    }
	std::cout <<'\n' << "共有：" << Count << endl;
	ofile1 << '\n' << "共有：" << Count << endl;
	ofile1.close();
	//检查rex.txt
	ifstream ifile2("res.txt");
	if (!ifile2.is_open()) {
		cout << "找不到res.txt" << endl;
		return 1;
	}
	cout << "检查res.txt" << endl;
	char c;
	while (ifile2.get(c)) {
		cout << c;
	}
	ifile2.close();
	return 0;
}
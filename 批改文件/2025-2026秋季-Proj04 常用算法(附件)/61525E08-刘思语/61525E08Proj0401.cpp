#include <iostream>
#include <iomanip>
#include <cmath>
#include<fstream>
using namespace std;

int revNumber(int n) {
    int rev = 0;
    while (n) {
        rev = rev * 10 + n % 10;
        n /= 10;
    }
    return rev; // 数字反转
}
int main() {
    int a[1000] = { 0 }, f = 0;       // a[] 0 表示合数，非 0 表示素数
    int i, j;
    ofstream ofile("res.txt");
    ifstream ifile;//定义输入文件
    ifile.open("res.txt");
    for (i = 0; i < 1000; ++i) {
        a[i] = i + 1;
        a[0] = 0;
    }                   // 1 不算素数
    for (i = 1; i < 1000; ++i) {
        if (a[i] == 0) continue;
        for (j = i + 1; j < 1000; ++j)
            if (a[j] % a[i] == 0)
                a[j] = 0;
    }//筛选素数
    for (i = 0; i < 1000; ++i) {
        if (a[i] == 0) continue;          // 不是素数跳过
        int rev = revNumber(a[i]);
        if (rev == a[i]) continue;
        int rev2 = rev - 1;
        if (rev2 < 1000 && a[rev2]) { // 反转后也是素数
            cout << setw(10) << a[i];
            ofile << setw(10) << a[i];
            if (++f % 5 == 0) cout << endl;
        }
    }

    cout << "\nTotal : " << f << endl;
    ofile << "\nTotal:" << f << endl;
    ifile.close();//关闭文件
    ofile.close();
    return 0;
}
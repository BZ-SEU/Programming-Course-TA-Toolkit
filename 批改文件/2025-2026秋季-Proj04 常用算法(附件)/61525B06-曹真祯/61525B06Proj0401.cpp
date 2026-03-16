#include<iostream>
#include<cmath>
#include<iomanip>
#include<fstream>
using namespace std;

int main() {
    const int LIMIT = 1000;
    int a[100]; 
    int count = 0; 

    for (int num = 2; num <= LIMIT; num++) {    //? 可去除偶数
        int k1 = (int)sqrt(num);
        int i;
        for (i = 2; i <= k1; ++i) {
            if (num % i == 0) break;
        }
        bool isNumPrime = (i >= k1 + 1);

        if (isNumPrime) {
            int temp = num;
            int reversedNum = 0;

            while (temp > 0) {
                reversedNum = reversedNum * 10 + temp % 10;
                temp /= 10;
            }

            if (reversedNum != num && reversedNum <= LIMIT) {       //? cond 错误
                int k2 = (int)sqrt(reversedNum);
                int j;
                for (j = 2; j <= k2; ++j) {
                    if (reversedNum % j == 0) break;
                }
                bool isReversedPrime = (j >= k2 + 1);

                if (isReversedPrime) {
                    a[count] = num;
                    count++;
                }
            }
        }
    }

    cout << "1000以内的可逆素数：" << endl;

    for (int i = 0; i < count; i++) {
        cout << setw(4) << a[i] << " ";
        if ((i + 1) % 8 == 0) {
            cout << endl;
        }
    }

    if (count % 8 != 0) {
        cout << endl;
    }

    cout << "可逆素数总个数: " << count << endl;

    ofstream outFile("res.txt");
    if (outFile) {
        outFile << "1000以内的可逆素数：" << endl;

        for (int i = 0; i < count; i++) {
            outFile << setw(4) << a[i] << " ";
            if ((i + 1) % 8 == 0) {
                outFile << endl;
            }
        }

        if (count % 8 != 0) {
            outFile << endl;
        }

        outFile << "可逆素数总个数: " << count << endl;
        outFile.close();
        cout << "结果已保存到res.txt文件中" << endl;
    }
    else {
        cout << "无法打开文件res.txt" << endl;
    }

    return 0;
}
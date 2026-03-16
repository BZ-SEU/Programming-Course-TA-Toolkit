#include<iostream>
#include<fstream>
#include<iomanip>
using namespace std;
int main() {
    ofstream outfile("res.txt");
    int count = 0;
    cout << "1000 以内的可逆素数有: " << endl;
    outfile << "1000 以内的可逆素数有: " << endl;

    for (int i = 2; i < 1000; ++i) {
        bool isPrime = true;
        for (int j = 2; j * j <= i; ++j) {
            if (i % j == 0) {
                isPrime = false;
                break;
            }
        }
        if (isPrime == true) {
            int num = i;
            int reserved = 0;
            while (num > 0) {
                reserved = reserved * 10 + num % 10;
                num /= 10;
            }
             bool isPrimeReserved = true;
            for (int j = 2; j * j <= reserved; ++j) {
                if (reserved % j == 0) {
                    isPrimeReserved = false;
                    break;
                }
            }
            if (isPrimeReserved && reserved != i) {
                cout << i << " ";
                outfile << i << " ";
                count++;
            }
        }
    }
    cout << "\n数量：" << count << endl;
    outfile << "\n数量：" << count << endl;
    outfile.close();
    return 0;
}

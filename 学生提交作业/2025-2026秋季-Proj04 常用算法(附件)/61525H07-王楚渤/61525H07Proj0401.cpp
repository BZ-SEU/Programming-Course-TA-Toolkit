#include<iostream>
#include<fstream>
#include<cmath>
using namespace std;
bool isPrime(int num) {
    if (num <= 1) return false;
    for (int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) return false;
    }
    return true;
}
int reverseNumber(int num) {
    int reversed = 0;
    while (num > 0) {
        reversed = reversed * 10 + num % 10;
        num /= 10;
    }
    return reversed;
}
int main() {
    ofstream ofile("myfile.txt");
    int total = 0;
    for (int i = 2; i <= 1000; i++) {
        if (isPrime(i)) {
            int reversed = reverseNumber(i);
            if (reversed != i && isPrime(reversed)) {
                ofile << i << endl;
                total++;
            }
        }
    }
    ofile << "0到1000可逆素数总数是" << total;
    ofile.close();
    return 0;
}
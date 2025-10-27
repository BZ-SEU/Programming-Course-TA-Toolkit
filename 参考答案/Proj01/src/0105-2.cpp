#include <iostream>
using namespace std;
int main() {
    const int n = 5;
    float a[n], sum = 0;
    cout << "(Here is your prompt)\n";
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        sum += a[i];
    }
    float avg = sum / n;
    cout << "Average score: " << avg << endl;
    return 0;
}
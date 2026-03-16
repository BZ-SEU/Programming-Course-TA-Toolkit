#include <iostream>
using namespace std;

int main() {
    int count = 0;
    for (int p = 2; p <= 4; p++) {
        for (int q = p; q <= 20; q++) {
            for (int r = q; r <= 50; r++) {
                for (int s = r; s <= 100; s++) {
                    if (q * r * s + p * r * s + p * q * s + p * q * r == p * q * r * s) {
                        cout << "(" << p << "," << q << "," << r << "," << s << ")" << endl;
                        count++;
                    }
                }
            }
        }
    }
    cout << "Total: " << count << " solutions" << endl;
    return 0;
}
//按p,q,r,s从小到大的顺序枚举，避免重复解；给p，q，r，s人工设置了足够大的上限。
//正确性：通过了验证
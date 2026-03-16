#include <iostream>
using namespace std;

int main() {
    int count = 0;

    for (int p = 2; p <= 4; p++) {
        int q_max = 3 * p / (p - 1) + 2;
        for (int q = p; q <= q_max; q++) {
            int denom_r = p * q - p - q;
            if (denom_r <= 0) continue;

            int r_max = 2 * p * q / denom_r + 2;
            for (int r = q; r <= r_max; r++) {
                int denom_s = p * q * r - (q * r + p * r + p * q);
                if (denom_s <= 0) continue;

                if ((p * q * r) % denom_s == 0) {
                    int s = (p * q * r) / denom_s;
                    if (s >= r) {
                        cout << "solution:(" << p << "," << q << "," << r << "," << s << ")" << endl;
                        count++;
                    }
                }
            }
        }
    }

    cout << count << " integer solutions" << endl;

    return 0;
}
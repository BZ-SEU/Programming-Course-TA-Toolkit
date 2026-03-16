#include <iostream>
using namespace std;
void CtrlLamp(bool* lamp, int n, int k) {
    // 1. 第1个人关闭所有灯
    for (int i = 0; i < n; i++) {
        lamp[i] = false;
    }

    // 2. 第2到第k个人切换对应倍数的灯
    for (int person = 2; person <= k; person++) {
        for (int light = 1; light <= n; light++) {
            if (light % person == 0) { 
                lamp[light - 1] = !lamp[light - 1];
            }
        }
    }
}

int main() {
    int n, k;
    cout << "请输入灯的总数n和参与人数k：";
    cin >> n >> k;
    bool* lampArr = new bool[n];
    CtrlLamp(lampArr, n, k);
    cout << "开着的灯编号：";
    for (int i = 0; i < n; i++) {
        if (lampArr[i] == true) {
            cout << i + 1 << " ";
        }
    }
    cout << endl;
    delete[] lampArr;
    lampArr = nullptr; 

    return 0;
}
#include <iostream>
using namespace std;
// 控制灯的函数：n是灯总数，k是人数，state数组存灯状态（0关1开）
void CtrlLamp(int n, int k, bool* state) {
    // 第1个人把所有灯关闭（初始状态设为0）
    for (int i = 0; i < n; i++) {
        state[i] = false;
    }
 // 第2到第k个人操作
    for (int person = 2; person <= k; person++) {
        for (int lamp = person; lamp <= n; lamp += person) {
            // 状态取反：关变开，开变关
            state[lamp - 1] = !state[lamp - 1];
        }
    }
}

int main() {
    int n, k;
    cout << "请输入灯总数n和人数k：";
    cin >> n >> k;
// 动态分配bool数组存灯状态
    bool* lampState = new bool[n];
// 调用函数控制灯
    CtrlLamp(n, k, lampState);
// 输出开着的灯编号（状态为true的）
    cout << "开着的灯编号：";
    for (int i = 0; i < n; i++) {
        if (lampState[i]) {
            cout << (i + 1) << " ";
        }
    }
    cout << endl;
    // 释放动态数组内存
    delete[] lampState;
    return 0;
}
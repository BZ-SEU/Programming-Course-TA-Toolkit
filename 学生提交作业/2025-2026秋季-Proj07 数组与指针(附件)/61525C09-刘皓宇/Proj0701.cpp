#include <iostream>
using namespace std;

// 灯控制函数
void Ctrlamp(bool* lights, int n, int k) {
    // 初始化所有灯为关闭状态（false表示关，true表示开）
    for (int i = 1; i <= n; i++) {
        lights[i] = false;
    }

    // 模拟k个人的操作
    for (int person = 1; person <= k; person++) {
        for (int lamp = 1; lamp <= n; lamp++) {
            if (lamp % person == 0) {
                lights[lamp] = !lights[lamp];  // 切换灯的状态
            }
        }
    }
}

int main() {
    int n, k;

    // 从键盘输入灯总数和人数
    cout << "请输入灯总数n和人数k：";
    cin >> n >> k;

    // 创建动态数组（索引从1开始）
    bool* lights = new bool[n + 1];

    // 调用控制函数
    Ctrlamp(lights, n, k);

    // 输出开着的灯编号
    cout << "开着的灯编号：";
    bool first = true;
    for (int i = 1; i <= n; i++) {
        if (lights[i]) {
            if (!first) cout << " ";
            cout << i;
            first = false;
        }
    }
    if (first) cout << "无";
    cout << endl;

    // 释放动态数组
    delete[] lights;

    return 0;
}
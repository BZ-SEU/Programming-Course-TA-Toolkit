#include <iostream>
using namespace std;

// 控制灯的状态，返回亮灯的动态数组（长度为lightCount）
bool* CtrlLamp(int n, int k, int& lightCount) {
    // 动态数组存储灯的状态，下标1~n对应灯的编号，初始全关
    bool* lights = new bool[n + 1]();
    lightCount = 0;

    // 第i个人操作i的倍数的灯
    for (int i = 1; i <= k; ++i) {
        for (int j = i; j <= n; j += i) {
            lights[j] = !lights[j]; // 切换状态
        }
    }

    // 统计亮灯数量
    for (int i = 1; i <= n; ++i) {
        if (lights[i]) lightCount++;
    }

    return lights;
}

int main() {
    int n, k;
    cout << "请输入灯的总数n和参与人数k：";
    cin >> n >> k;

    int lightCount;
    bool* result = CtrlLamp(n, k, lightCount);

    // 输出亮着的灯
    cout << "亮着的灯的编号：";
    for (int i = 1; i <= n; ++i) {
        if (result[i]) {
            cout << i << " ";
        }
    }
    cout << endl;

    // 释放动态内存
    delete[] result;
    return 0;
}

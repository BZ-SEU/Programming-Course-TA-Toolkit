#include <iostream>
#include <iomanip>
#include <cmath>

int main()
{
    using namespace std;
    double h, r, dist, bh;
    int n;
    cout << "H r n: ";
    if (!(cin >> h >> r >> n) || h <= 0 || r <= 0 || r >= 1 || n <= 0)
    {
        cerr << "输入错误" << endl;
        return 1;
    }
    cout << fixed << setprecision(1);
    dist = 0;
    bh = h;
    cout << setw(10) << "次数"
         << setw(14) << "总路程"
         << setw(15) << "反弹高度" << endl;
    for (int i = 1; i <= n; ++i)
    {
        if (i == 1)
        {
            dist = h;
        }
        else
        {
            dist += bh * 2;
        }
        bh = bh * r;
        cout << setw(6) << i
             << setw(12) << dist
             << setw(12) << bh << endl; // 输出精度太低了
    }
    return 0;
}
// 这道题递推更自然，就是模拟小球掉落的过程
// 还是递推更好,不会爆栈
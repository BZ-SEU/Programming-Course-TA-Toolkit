#include <iostream>
#include <iomanip>
#include <cmath>
// 弹一次进入下一个递归
void high(double h, double r, int n, double dist, double bh, int i)
{
    if (i > n)
        return;
    if (i == 1)
    {
        dist = h;
    }
    else
    {
        dist += bh * 2;
    }
    bh = bh * r;
    std::cout << std::setw(6) << i
              << std::setw(12) << dist
              << std::setw(12) << bh << std::endl;
    high(h, r, n, dist, bh, i + 1);
}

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
    high(h, r, n, dist, bh, 1);
    return 0;
}

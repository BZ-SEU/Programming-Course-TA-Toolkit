#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
/**
 * @brief 采用rand函数，产生[a,b]间的随机实数
 * @param a 随机数区间下限
 * @param b 随机数区间上限
* @return 生成的随机数
**/
double rnd(double a, double b) { return a + rand() * 1.0 / RAND_MAX * (b - a); }

double Mean(double x[], int N) {
    if (N <= 0) {
        cout << "大于等于一个数字才能求均值" << endl;
        return 0.0;
    }
    double sum = 0;
    for (int i = 0; i < N; i++) {
        sum = sum + x[i];
    }
    return sum / N;
}

//实现信号的生成和滤波，产生 100 个经过滤波的数字的信号序列
void CreateData(double f[]) {
    double b[4]; // 缓存最近4个未滤波信号
    // 处理n=0的情况
    double s0 = sin(0.0 / 50) + 0.1 * rnd(-1, 1);
    double a[5]; // 临时存储5个未滤波信号
    for (int i = 0; i < 5; ++i) {
        a[i] = s0;
    }
    f[0] = Mean(a, 5); // n=0的滤波结果
    // 缓存4个s0供后续使用
    for (int i = 0; i < 4; i++) {
        b[i] = a[i];
    }

    // 处理n=1~99的情况
    for (double n = 1.0; n < 100; n++) {
        double s = sin(n/ 50) + 0.1 * rnd(-1, 1);
        // 构造5个未滤波信号（缓存的4个 + 当前s）
        a[0] = b[0];
        a[1] = b[1];
        a[2] = b[2];
        a[3] = b[3];
        a[4] = s;
        f[static_cast<int>(n)] = Mean(a, 5); // 当前滤波结果
        // 更新缓存（移除最旧数据，加入当前s）
        b[0] = b[1];
        b[1] = b[2];
        b[2] = b[3];
        b[3] = s;
    }
}
//计算方差
double Variance(double x[], int N) {
    if (N <= 1) {
        std::cerr << "Variance: 数据个数需大于1以计算方差！" << std::endl;
        return 0.0;
    }
    double avg = Mean(x, N);
    double sum = 0.0;
    for (int i = 0; i < N; ++i) {
        double a = x[i] - avg;
        sum += a * a;
    }
    return sum / (N - 1);
}
//计算标准差
double StDeviation(double x[], int N) {
    return sqrt(Variance(x, N));
}

//主函数
int main() {
   // srand(static_cast<unsigned int>(time(0))); // 初始化随机数种子
    double filtered[100]; // 存储100个滤波后的信号

    CreateData(filtered); // 生成滤波信号

    // 输出滤波信号序列
    cout << "滤波后的信号序列（共100个点）：" << endl;
    for (int i = 0; i < 100; ++i) {
        cout << "f[" << i << "] = " <<fixed << setprecision(4)<< filtered[i] << endl;
    }

    // 计算并输出统计特征
    double avg = Mean(filtered, 100);
    double var = Variance(filtered, 100);
    double std = StDeviation(filtered, 100);
    cout << "\n=== 信号统计特征 ===" << endl;
    cout << "均值：" << avg << endl;
    cout << "方差：" << var << endl;
    cout << "标准差：" << std << endl;

    return 0;
}
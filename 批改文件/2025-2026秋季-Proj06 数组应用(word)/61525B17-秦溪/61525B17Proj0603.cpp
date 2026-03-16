#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

// 生成[a,b]区间的随机实数
/**
 * @brief 采用rand函数，产生[a,b]间的随机实数
 * @param a 随机数区间下限
 * @param b 随机数区间上限
 * @return 生成的随机数
 */
double rnd(double a, double b) {
    return a + rand() * 1.0 / RAND_MAX * (b - a);
}

// 求一组信号的均值
/**
 * @brief 计算一组信号的均值
 * @param data 信号数组
 * @param N 信号长度
 * @return 信号的均值
 */
double Mean(double data[], int N) {
    double sum = 0;
    for (int i = 0; i < N; i++) {
        sum += data[i];
    }
    return sum / N;
}

// 求一组信号的方差（样本方差，除以N-1）
/**
 * @brief 计算一组信号的方差
 * @param data 信号数组
 * @param N 信号长度
 * @param mean 信号的均值（提前计算好的结果）
 * @return 信号的方差
 */
double Variance(double data[], int N, double mean) {
    double sum = 0;
    for (int i = 0; i < N; i++) {
        sum += pow(data[i] - mean, 2);
    }
    return sum / (N - 1);
}

// 求一组信号的标准差
/**
 * @brief 计算一组信号的标准差
 * @param variance 信号的方差（提前计算好的结果）
 * @return 信号的标准差
 */
double StdDeviation(double variance) {
    return sqrt(variance);
}

// 生成并滤波信号序列（100个滤波后结果）
/**
 * @brief 实现信号的生成和滤波，产生100个经过滤波的信号序列
 * @param filtered 存储滤波后结果的数组（长度100）
 * @note 滤波规则：对最近5个未滤波信号取平均
 */
void CreateData(double filtered[]) {
    double raw[5]; // 存储最近5个未滤波的信号数据
    srand((unsigned int)time(NULL)); // 随机数种子初始化

    // n=0时：生成5个s(0)的信号，取均值作为n=0的滤波结果
    double s0 = sin(0.0 / 50) + 0.1 * rnd(-1, 1);
    for (int i = 0; i < 5; i++) {
        raw[i] = s0;
    }
    filtered[0] = Mean(raw, 5);

    // n≥1时：生成1个新信号，替换raw中最旧的数据，再取均值作为滤波结果
    for (int n = 1; n < 100; n++) {
        // 生成新的未滤波信号
        double s_n = sin(n * 1.0 / 50) + 0.1 * rnd(-1, 1);
        // 移动raw数组（丢弃最旧的，加入新的）
        for (int i = 0; i < 4; i++) {
            raw[i] = raw[i + 1];
        }
        raw[4] = s_n;
        // 取最近5个的均值作为当前滤波结果
        filtered[n] = Mean(raw, 5);
    }
}

// 主函数：测试功能
int main() {
    double filtered[100]; // 存储100个滤波后的信号
    CreateData(filtered);

    // 计算滤波后信号的均值、方差、标准差
    double mean = Mean(filtered, 100);
    double variance = Variance(filtered, 100, mean);
    double stdDev = StdDeviation(variance);

    // 输出结果（示例：前10个滤波值 + 统计量）
    cout << "前10个滤波后的信号值：" << endl;
    for (int i = 0; i < 10; i++) {
        cout << "filtered[" << i << "] = " << filtered[i] << endl;
    }
    cout << "\n信号统计结果：" << endl;
    cout << "均值 = " << mean << endl;
    cout << "方差 = " << variance << endl;
    cout << "标准差 = " << stdDev << endl;

    return 0;
}
#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;


double rnd(double a, double b) {
    return a + rand() * 1.0 / RAND_MAX * (b - a);
}

/**
 * @brief 计算一组信号的均值
 * @param arr 存储信号数据的数组
 * @param size 数组中有效数据的长度
 * @return 计算得到的均值
 */
double Mean(double arr[], int size) {
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum / size;
}

/**
 * @brief 计算一组信号的方差（样本方差，除以N-1）
 * @param arr 存储信号数据的数组
 * @param size 数组中有效数据的长度
 * @return 计算得到的方差
 */
double Variance(double arr[], int size) {
    double avg = Mean(arr, size); 
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += pow(arr[i] - avg, 2);
    }
    return sum / (size - 1); 
}
/**
 * @brief 计算一组信号的标准差（样本标准差，基于样本方差开方）
 * @param arr 存储信号数据的数组
 * @param size 数组中有效数据的长度
 * @return 计算得到的标准差
 */
double StdDeviation(double arr[], int size) {
    return sqrt(Variance(arr, size)); 
}
/**
 * @brief 生成并滤波信号，得到100个滤波后的信号序列
 * @param filtered 存储滤波后信号的数组（长度需≥100）
 * @note 滤波规则：对最近5个未滤波信号取平均；n=0时生成5个s(0)数据取平均，n>0时补1个新数据+前4个旧数据取平均
 */
void CreateData(double filtered[]) {
    const int WINDOW = 5; 
    double raw[WINDOW];   
    srand((unsigned int)time(NULL)); 

    double zeta0 = rnd(-1, 1);
    double s0 = sin(0.0 / 50) + 0.1 * zeta0;
    for (int i = 0; i < WINDOW; i++) {
        raw[i] = s0;
    }
    filtered[0] = Mean(raw, WINDOW); // n=0的滤波结果为5个s(0)的均值

    // 处理n=1到n=99的情况
    for (int n = 1; n < 100; n++) {
        // 原始信号数组左移一位，丢弃最旧的元素
        for (int i = 0; i < WINDOW - 1; i++) {
            raw[i] = raw[i + 1];
        }
        // 生成新的原始信号s(n)，存入数组最后一位
        double zeta = rnd(-1, 1);
        double sn = sin(n * 1.0 / 50) + 0.1 * zeta;
        raw[WINDOW - 1] = sn;
        // 计算当前n的滤波结果（最近5个原始信号的均值）
        filtered[n] = Mean(raw, WINDOW);
    }
}

int main() {
    double filtered[100]; // 存储100个滤波后的信号
    CreateData(filtered); // 生成滤波信号

    // 输出前10个滤波信号（示例）
    cout << "前10个滤波后的信号序列：" << endl;
    for (int i = 0; i < 10; i++) {
        cout << "n=" << i << ": " << filtered[i] << endl;
    }

    // 计算并输出滤波信号的均值、方差、标准差
    double avg = Mean(filtered, 100);
    double var = Variance(filtered, 100);
    double stdDev = StdDeviation(filtered, 100);
    cout << "\n100个滤波信号的统计结果：" << endl;
    cout << "均值：" << avg << endl;
    cout << "方差：" << var << endl;
    cout << "标准差：" << stdDev << endl;

    return 0;
}
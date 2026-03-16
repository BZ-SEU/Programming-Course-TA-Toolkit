#include <iostream>
#include <cmath>
#include <iomanip> 
using namespace std;
double rnd(double a, double b) {
    return a + rand() * 1.0 / RAND_MAX * (b - a);
}
double Mean(double arr[], int n) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return sum / n;
}
double Variance(double arr[], int n) {
    if (n <= 1) return 0; // 避免除零错误
    double mean = Mean(arr, n);
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += pow(arr[i] - mean, 2);
    }
    return sum / (n - 1);
}
double StdDeviation(double arr[], int n) {
    return sqrt(Variance(arr, n));
}
void CreateData(double f[], double r[]) {
    // n=0时，生成5个原始信号，滤波结果为这5个的均值
    for (int i = 0; i < 5; i++) {
        double deta = rnd(-1, 1);
        r[i] = sin(0.0 / 50) + 0.1 * deta; // n=0，sin(0/50)=0
    }
    f[0] = Mean(r, 5);
    //n>0
    for (int n = 1; n < 100; n++) {
        int r_ = 5 + (n - 1);//原始数组从第五位开始存储n>=1的信号
        double deta = rnd(-1, 1);
        r[r_] = sin((double)n / 50) + 0.1 * deta;
        //取最近5个数据
        double temp[5];
        for (int i = 0; i < 5; i++) {
            temp[i] = r[r_ - 4 + i];
        }
        f[n] = Mean(temp, 5);
    }
}

int main() {
    double f[100];   //存储100个滤波后信号
    double r[104];   //存储原始的信号

    // 生成并滤波信号
    CreateData(f, r);

    // 输出滤波后信号的前10个值
    cout << "滤波后信号前10个值：" << endl;
    cout << fixed << setprecision(4); // 保留4位小数
    for (int i = 0; i < 10; i++) {
        cout << "s(" << i << ") = " << f[i] << endl;
    }
    // 计算滤波后信号的统计特征
    double mean_f = Mean(f, 100);
    double var_f = Variance(f, 100);
    double std_f = StdDeviation(f, 100);
    cout << "滤波后信号的统计特征：" << endl;
    cout << "均值：" << mean_f<< endl;
    cout << "方差：" << var_f << endl;
    cout << "标准差：" << std_f << endl;

    return 0;
}
//微积分
//我们甚至还没学到积分... // 没事的，没学过的东西多了
#include <iostream>
#include <cmath>

const double epsilon{ 1e-3 };//把精度epsilon提出来了

double fx(double x);

int integral_trapez(double a, double b, double epsilon, double& result);

int main() {//测试积分计算是否正确
	double a = 1, result = 0;
	double b[7] = { 3,0,10.65,0.25,10000,1,-1 };
	for (int i = 0; i < 7; i++) {
		if (b[i] <= 0 || a <= 0) {//剔除无解情况
			std::cout << "[1," << '\t' << b[i] << "]" << '\t' << "积分值: " << "无解" << std::endl;
			continue;
		}//输出
		else std::cout << "[1," << '\t' << b[i] << "]" << '\t' << "积分值: " << result << '\t' << '\t' << "分割数: " << integral_trapez(a, b[i], epsilon, result) << std::endl;
	}
	return 0;
}

double fx(double x) {
	return 1 / x;
}

int integral_trapez(double a, double b, double epsilon, double& result) {
    double divid = 1;
    double prev_result = 0, curr_result = 0;

    do {
        prev_result = curr_result;
        curr_result = 0;
        double step = (b - a) / divid;

        // 计算当前分割数下的积分
        for (int i = 0; i < divid; i++) {
            double x0 = a + i * step;//左端点
            double x1 = a + (i + 1) * step;//右端点
            curr_result += step * (fx(x0) + fx(x1)) / 2.0;
        }

        // 增加分割数以提高精度
        divid *= 2;

    } while (fabs(curr_result - prev_result) >= epsilon);

    result = curr_result;
	return static_cast<int>(divid);
}
/*
a)采用引用类型可以在返回分割数同时返回result，解决了return只能返回一个值的问题，同时节约一丢丢开新变量的内存
b)我认为还可以采用以下方法：(我本题没用orz
1.计算新的梯形的时候可以用到上一次计算的右端点及函数值，这个时候可以用递推加以优化减少计算（只计算新的点）；
2.可以设置最大迭代次数，避免不收敛导致计算时间过长（本题没必要
*/